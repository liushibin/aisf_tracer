# AISF Tracer Demo

This directory contains demo programs demonstrating the usage of the AISF Tracer SDK.

## Overview

The demos illustrate four key tracing scenarios:

| Scenario | Description | Key Concepts |
|----------|-------------|--------------|
| 1 | Same Thread Tracing | Parent-child span hierarchy in a single thread |
| 2 | Cross Thread Tracing | Context propagation across threads |
| 3 | Cross Process Tracing | W3C Trace Context across processes |
| 4 | Full System | Multi-service microservice simulation |

## Prerequisites

1. **OpenTelemetry Collector** running to receive traces:
   ```bash
   docker run -d --name otel-collector \
       -p 4318:4318 \
       otel/opentelemetry-collector
   ```

2. **Visualization Backend** (Jaeger or Grafana Tempo):
   ```bash
   # Jaeger (all-in-one)
   docker run -d --name jaeger \
       -p 16686:16686 \
       -p 14250:14250 \
       jaegertracing/all-in-one:latest
   ```

## Building

```bash
# From project root
cd /opt/aisf_tracer
mkdir -p build && cd build
cmake ..
make
```

Demo executables will be in `build/bin/`:
- `same_thread_demo`
- `cross_thread_demo`
- `producer_process`
- `consumer_process`
- `order_service`
- `payment_service`
- `inventory_service`

## Running the Demos

### Scenario 1: Same Thread Tracing

```bash
./bin/same_thread_demo
```

Demonstrates:
- Creating a root span
- Creating child spans automatically
- Span attributes and events
- Proper span lifecycle (Start/End)

Expected trace structure:
```
main-operation (root)
  ├── init-resources
  ├── process-data
  │     ├── parse-input
  │     └── transform-data
  └── cleanup
```

### Scenario 2: Cross Thread Tracing

```bash
./bin/cross_thread_demo
```

Demonstrates:
- Capturing context before spawning threads
- Passing context to worker threads
- Creating child spans with captured parent
- All threads share the same trace ID

Expected trace structure:
```
main-request (root, main thread)
  ├── async-task-1 (worker thread 1)
  ├── async-task-2 (worker thread 2)
  ├── async-task-3 (worker thread 3)
  └── log-write (logger thread)
```

### Scenario 3: Cross Process Tracing

Run both processes (sequential):
```bash
cd demo/scenario3_cross_process
chmod +x run_cross_process.sh
./run_cross_process.sh
```

Or run manually:
```bash
# Terminal 1 - Producer
./bin/producer_process

# Terminal 2 - Consumer (after producer completes)
./bin/consumer_process
```

Demonstrates:
- W3C Trace Context injection (`traceparent` header)
- W3C Trace Context extraction
- SpanKind::kProducer and SpanKind::kConsumer
- Cross-process trace continuity

Expected trace structure:
```
Producer Process:
  produce-message (SpanKind::kProducer)
    ├── serialize-message
    └── send-message

Consumer Process (same trace ID):
  consume-message (SpanKind::kConsumer)
    ├── deserialize-message
    └── process-message
```

### Scenario 4: Full System

Run all services in sequence:
```bash
cd demo/full_system
chmod +x run_full_system.sh
./run_full_system.sh
```

Or run manually (in order):
```bash
# 1. Order Service (initiates trace)
./bin/order_service

# 2. Payment Service
./bin/payment_service

# 3. Inventory Service
./bin/inventory_service
```

Demonstrates:
- Multi-service trace propagation
- Service-to-service calls via message queue
- Complete microservice transaction tracing
- Unified trace across all services

Expected trace structure:
```
Order Service:
  create-order (SpanKind::kServer)
    ├── validate-order
    ├── call-payment-service (SpanKind::kClient)
    └── call-inventory-service (SpanKind::kClient)

Payment Service (same trace):
  process-payment (SpanKind::kServer)
    ├── charge-card
    └── confirm-payment

Inventory Service (same trace):
  check-stock-request (SpanKind::kServer)
    ├── check-stock
    ├── reserve-items
    └── update-inventory
```

## Directory Structure

```
demo/
├── README.md                      # This file
├── DESIGN.md                      # Detailed design documentation
├── CMakeLists.txt                 # Build configuration
├── common/
│   ├── tracer_init.h/cpp          # TracerProvider helper
│   └── message_queue.h/cpp        # IPC message queue
├── scenario1_same_thread/
│   └── same_thread_demo.cpp
├── scenario2_cross_thread/
│   └── cross_thread_demo.cpp
├── scenario3_cross_process/
│   ├── producer_process.cpp
│   ├── consumer_process.cpp
│   └── run_cross_process.sh
└── full_system/
    ├── order_service.cpp
    ├── payment_service.cpp
    ├── inventory_service.cpp
    └── run_full_system.sh
```

## Verification

After running demos, verify traces in your backend:

1. **Jaeger UI**: http://localhost:16686
   - Look for service names: `same-thread-demo`, `cross-thread-demo`, etc.
   - Verify trace IDs are consistent across spans

2. **Expected Results**:
   - All demos should produce traces with multiple spans
   - Parent-child relationships should be visible
   - Span attributes should contain metadata
   - Events should be recorded at key points

## Key API Usage Patterns

### Creating Spans

```cpp
auto span = tracer->StartSpan("operation-name");
span->SetAttribute("key", "value");
span->End();
```

### Setting Current Span

```cpp
auto span = tracer->StartSpan("parent");
auto scope = context::WithCurrentSpan(span);
// Child spans automatically link to parent
auto child = tracer->StartSpan("child");
child->End();
span->End();
```

### Cross-Thread Context

```cpp
context::Context ctx = context::Context::GetCurrent();
std::thread worker([&ctx, &tracer]() {
    auto parent_span = ctx.GetValue<api::trace::Span>(context::Context::kSpanKey);
    if (parent_span) {
        auto scope = context::WithCurrentSpan(parent_span);
        auto span = tracer->StartSpan("worker-task");
        span->End();
    }
});
```

### Cross-Process Propagation

```cpp
// Sender - Inject
std::map<std::string, std::string> headers;
propagation::InjectHttpHeaders(context::Context::GetCurrent(), headers);
// headers["traceparent"] = "00-{trace_id}-{span_id}-{flags}"

// Receiver - Extract
context::Context ctx = propagation::ExtractHttpHeaders(
    context::Context::GetCurrent(), headers);
```

## Troubleshooting

### No traces appearing

1. Check OTLP collector is running: `curl http://localhost:4318/v1/traces`
2. Check demo outputs for errors
3. Verify ForceFlush() is called before exit

### Missing parent-child relationships

1. Ensure `WithCurrentSpan()` is used before creating child spans
2. Check parent span is not ended before child spans

### Cross-process trace not linking

1. Verify `traceparent` header is being passed
2. Check Inject/Extract are using the same propagator
3. Ensure SpanKind::kProducer/kConsumer are used

## Further Reading

- [DESIGN.md](DESIGN.md) - Detailed design documentation
- [W3C Trace Context Spec](https://www.w3.org/TR/trace-context/)
- [OpenTelemetry Concepts](https://opentelemetry.io/docs/concepts/)