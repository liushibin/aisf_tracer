# AISF Tracer Demo - Design Document

This document provides detailed design specifications for the AISF Tracer demo system.

## Overview

The demo system demonstrates four key tracing scenarios:

1. **Same Thread Tracing** - Basic span hierarchy within a single thread
2. **Cross Thread Tracing** - Context propagation across threads
3. **Cross Process Tracing** - W3C Trace Context propagation across processes
4. **Full System** - Multi-service microservice simulation

## Architecture

### Directory Structure

```
demo/
├── README.md                      # Usage instructions
├── DESIGN.md                      # This document
├── CMakeLists.txt                 # Build configuration
├── common/
│   ├── tracer_init.h              # TracerProvider initialization helper
│   ├── tracer_init.cpp            # Implementation
│   ├── message_queue.h            # IPC message queue
│   └── message_queue.cpp          # Implementation
├── scenario1_same_thread/
│   └── same_thread_demo.cpp       # Basic tracing demo
├── scenario2_cross_thread/
│   └── cross_thread_demo.cpp      # Multi-threaded tracing
├── scenario3_cross_process/
│   ├── producer_process.cpp       # Message producer
│   ├── consumer_process.cpp       # Message consumer
│   └── run_cross_process.sh       # Run script
└── full_system/
    ├── order_service.cpp          # Order service simulation
    ├── payment_service.cpp        # Payment service simulation
    ├── inventory_service.cpp      # Inventory service simulation
    └── run_full_system.sh         # Run script
```

## Common Utilities

### tracer_init.h

Provides a standardized way to create TracerProvider with OTLP HTTP exporter.

```cpp
std::shared_ptr<api::trace::TracerProvider> CreateTracerProvider(
    const std::string& service_name,
    const std::string& otlp_endpoint = "http://localhost:4318/v1/traces");
```

### message_queue.h

Simple file-based message queue for cross-process communication.

```cpp
struct Message {
    std::string body;
    std::map<std::string, std::string> trace_headers;  // W3C trace context
};

class MessageQueue {
public:
    MessageQueue(const std::string& queue_name);
    void Send(const Message& msg);
    Message Receive();
    bool HasMessage();
    void Clear();
private:
    std::string queue_path_;
};
```

## Scenario 1: Same Thread Tracing

### Goal

Demonstrate the fundamental tracing pattern: creating parent-child span hierarchy within a single thread.

### Flow Diagram

```
main()
  └── span: "main-operation" (trace_id: T1, span_id: S1)
        ├── span: "init-resources" (parent: S1, span_id: S2)
        ├── span: "process-data" (parent: S1, span_id: S3)
        │     ├── span: "parse-input" (parent: S3, span_id: S4)
        │     └── span: "transform-data" (parent: S3, span_id: S5)
        └── span: "cleanup" (parent: S1, span_id: S6)
```

### Key Concepts

1. `tracer->StartSpan()` creates a new span
2. `context::WithCurrentSpan()` makes a span active in current scope
3. Child spans automatically link to the current span as parent
4. All spans share the same trace_id

### Code Pattern

```cpp
auto parent = tracer->StartSpan("parent");
{
    auto scope = context::WithCurrentSpan(parent);

    auto child1 = tracer->StartSpan("child1");
    child1->SetAttribute("key", "value");
    child1->End();

    auto child2 = tracer->StartSpan("child2");
    child2->End();
}
parent->End();
```

## Scenario 2: Cross Thread Tracing

### Goal

Demonstrate how to propagate trace context across threads.

### Flow Diagram

```
Main Thread
  └── span: "main-request" (T1, S1)
        │ [capture context]
        │
        ├── Worker Thread 1
        │     └── span: "async-task-1" (T1, parent: S1, S2)
        │
        ├── Worker Thread 2
        │     └── span: "async-task-2" (T1, parent: S1, S3)
        │
        └── Logger Thread
              └── span: "log-write" (T1, parent: S1, S4)
```

### Key Concepts

1. Capture current context before spawning threads: `context::Context::GetCurrent()`
2. Pass context to thread function
3. Create span with captured context as parent
4. Wait for all threads before ending parent span

### Code Pattern

```cpp
auto parent = tracer->StartSpan("parent");
auto scope = context::WithCurrentSpan(parent);
context::Context current_ctx = context::Context::GetCurrent();

std::thread worker([current_ctx, &tracer]() {
    // Create span with captured parent context
    auto span = tracer->StartSpan("worker-task");
    auto worker_scope = context::WithCurrentSpan(span);

    // Do work...

    span->End();
});

worker.join();
parent->End();
```

## Scenario 3: Cross Process Tracing

### Goal

Demonstrate W3C Trace Context propagation across processes using message queue.

### Flow Diagram

```
Producer Process                    Consumer Process
┌─────────────────────┐            ┌─────────────────────┐
│ span: "produce-msg" │            │ span: "consume-msg" │
│ (T1, S1)            │            │ (T1, parent: S1)    │
│                     │            │                     │
│ ┌─ Inject ─────────┐│            │┌─ Extract ─────────┐│
│ │ traceparent:     ││  ───────>  ││ traceparent:     ││
│ │ 00-T1-S1-01      ││  Message   ││ 00-T1-S1-01      ││
│ │ Queue            ││  Queue     ││ Queue            ││
│ └──────────────────┘│            │└──────────────────┘│
│                     │            │                     │
│ span: "serialize"   │            │ span: "deserialize" │
│ span: "send"        │            │ span: "process"     │
└─────────────────────┘            └─────────────────────┘
```

### Key Concepts

1. **Inject**: Serialize trace context into headers
   ```cpp
   propagation::InjectHttpHeaders(context::Context::GetCurrent(), headers);
   // headers["traceparent"] = "00-{trace_id}-{span_id}-{flags}"
   ```

2. **Extract**: Parse trace context from headers
   ```cpp
   context::Context extracted_ctx = propagation::ExtractHttpHeaders(
       context::Context::GetCurrent(), headers);
   ```

3. **SpanKind**: Use `kProducer` on sending side, `kConsumer` on receiving side

### Code Pattern - Producer

```cpp
auto span = tracer->StartSpan("produce-message");
span->SetSpanKind(api::trace::StartSpanOptions::SpanKind::kProducer);
auto scope = context::WithCurrentSpan(span);

// Prepare message with trace headers
Message msg;
msg.body = "Hello from producer";
propagation::InjectHttpHeaders(context::Context::GetCurrent(), msg.trace_headers);

queue.Send(msg);
span->End();
```

### Code Pattern - Consumer

```cpp
Message msg = queue.Receive();

// Extract trace context from message
context::Context parent_ctx = propagation::ExtractHttpHeaders(
    context::Context::GetCurrent(), msg.trace_headers);

// Create span as child of extracted context
api::trace::StartSpanOptions options;
options.kind = api::trace::StartSpanOptions::SpanKind::kConsumer;

auto span = tracer->StartSpan("consume-message", options);
auto scope = context::WithCurrentSpan(span);

// Process message...
span->End();
```

## Scenario 4: Full System

### Goal

Demonstrate a complete microservice simulation with service-to-service tracing.

### Architecture

```
┌────────────────────────────────────────────────────────────────────┐
│                        Trace (T1)                                   │
└────────────────────────────────────────────────────────────────────┘

Order Service           Payment Service          Inventory Service
┌──────────────┐       ┌──────────────┐         ┌──────────────┐
│ create-order │──────>│ process-pay  │────────>│ check-stock  │
│ (S1)         │       │ (S2)         │         │ (S3)         │
│              │       │              │         │              │
│ validate     │       │ charge-card  │         │ reserve      │
│ call-payment │       │ confirm      │         │ update-inv   │
└──────────────┘       └──────────────┘         └──────────────┘
```

### Services

1. **Order Service** (Process 1)
   - Receives order request
   - Validates order data
   - Calls Payment Service
   - Calls Inventory Service

2. **Payment Service** (Process 2)
   - Processes payment
   - Charges card
   - Confirms transaction

3. **Inventory Service** (Process 3)
   - Checks stock availability
   - Reserves items
   - Updates inventory

### Communication Pattern

Each service:
1. Receives request with trace context in headers
2. Extracts context and creates consumer span
3. Performs internal operations (child spans)
4. Calls next service with injected trace context

## Verification

### Prerequisites

1. OTLP Collector running: `docker run -p 4318:4318 otel/opentelemetry-collector`
2. Backend visualization: Jaeger or Grafana Tempo

### Verification Steps

For each scenario:

1. Build: `cd build && cmake .. && make`
2. Run: Execute the demo program
3. Check traces in visualization backend

### Expected Results

| Scenario | Trace ID Count | Span Count | Parent Relationships |
|----------|---------------|------------|---------------------|
| 1        | 1             | 6          | All correct         |
| 2        | 1             | 5          | All workers parent of main |
| 3        | 1             | 4+         | Consumer parent of Producer |
| 4        | 1             | 9+         | Complete service chain |

## Implementation Notes

### Span Attributes

Each span should include meaningful attributes:

- `service.name`: Service identifier
- `operation.type`: Type of operation
- `thread.id`: Thread identifier (cross-thread scenario)
- `process.id`: Process identifier (cross-process scenario)

### Error Handling

All demos should demonstrate:
- Setting span status: `span->SetStatus(StatusCode::kOk/kError)`
- Recording exceptions: `span->RecordException()`

### Shutdown

All demos must properly cleanup:
```cpp
provider->ForceFlush(std::chrono::seconds(5));
provider->Shutdown();
```