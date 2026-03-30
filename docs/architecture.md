# AISF Tracer C++ SDK - Architecture

## Overview

AISF Tracer is a C++ SDK implementing the OpenTelemetry specification for distributed tracing, metrics, and logs. It provides a complete solution for instrumenting C++ applications with observability signals.

## Architecture Layers

```
┌─────────────────────────────────────────────────────────────────────┐
│                        Application Code                              │
└────────────────────────────────┬────────────────────────────────────┘
                                 │
                                 ▼
┌─────────────────────────────────────────────────────────────────────┐
│                          API Layer                                   │
│  ┌─────────────────┐  ┌─────────────────┐  ┌─────────────────┐     │
│  │ TracerProvider  │  │  MeterProvider  │  │ LoggerProvider  │     │
│  │   Tracer        │  │    Meter        │  │    Logger       │     │
│  │   Span          │  │   Instruments   │  │   LogRecord     │     │
│  └─────────────────┘  └─────────────────┘  └─────────────────┘     │
│                                                                      │
│  ┌──────────────────────────────────────────────────────────────┐   │
│  │                    Context Propagation                        │   │
│  │         W3C TraceContext / Baggage / TextMap                 │   │
│  └──────────────────────────────────────────────────────────────┘   │
└────────────────────────────────┬────────────────────────────────────┘
                                 │
                                 ▼
┌─────────────────────────────────────────────────────────────────────┐
│                          SDK Layer                                   │
│  ┌─────────────────┐  ┌─────────────────┐  ┌─────────────────┐     │
│  │ TracerProvider  │  │  MeterProvider  │  │ LoggerProvider  │     │
│  │    Impl         │  │     Impl        │  │     Impl        │     │
│  └────────┬────────┘  └────────┬────────┘  └────────┬────────┘     │
│           │                    │                    │               │
│           ▼                    ▼                    ▼               │
│  ┌─────────────────┐  ┌─────────────────┐  ┌─────────────────┐     │
│  │ SpanProcessor   │  │  MetricReader    │  │ LogProcessor    │     │
│  │ (Simple/Batch)  │  │ (Periodic/Manual)│  │ (Simple/Batch)  │     │
│  └────────┬────────┘  └────────┬────────┘  └────────┬────────┘     │
└───────────┼────────────────────┼────────────────────┼───────────────┘
            │                    │                    │
            └────────────────────┼────────────────────┘
                                 │
                                 ▼
┌─────────────────────────────────────────────────────────────────────┐
│                       Exporter Layer                                 │
│  ┌──────────────────────────────────────────────────────────────┐   │
│  │                    OTLP Exporter                              │   │
│  │  ┌─────────────────────┐    ┌─────────────────────┐         │   │
│  │  │   OTLP HTTP         │    │   OTLP gRPC         │         │   │
│  │  │   (Protobuf/JSON)   │    │   (Protobuf)        │         │   │
│  │  └─────────────────────┘    └─────────────────────┘         │   │
│  └──────────────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────────────┘
```

## Core Components

### 1. Tracing

#### TracerProvider
- Factory for creating Tracer instances
- Manages the SDK configuration (sampler, processors, resource)
- Handles shutdown and flush operations

#### Tracer
- Creates Spans with automatic parent context propagation
- Associated with an instrumentation library (name + version)
- Integrates with the Context API

#### Span
- Represents a unit of work
- Contains: name, timing, attributes, events, links, status
- Supports multiple span kinds: Internal, Server, Client, Producer, Consumer

#### SpanProcessor
- Processes spans at start and end
- Implementations:
  - **SimpleSpanProcessor**: Synchronous export on span end
  - **BatchSpanProcessor**: Batches spans for efficient export

#### Sampler
- Makes sampling decisions at span creation
- Implementations:
  - **AlwaysOnSampler**: Always sample
  - **AlwaysOffSampler**: Never sample
  - **TraceIdRatioBasedSampler**: Probability-based sampling
  - **ParentBasedSampler**: Delegates to parent's sampling decision

### 2. Metrics

#### MeterProvider
- Factory for creating Meter instances
- Manages metric readers

#### Meter
- Creates metric instruments (Counter, Gauge, Histogram, UpDownCounter)
- Associated with an instrumentation library

#### Instruments
- **Counter**: Monotonically increasing values
- **Gauge**: Point-in-time values
- **Histogram**: Distribution of values
- **UpDownCounter**: Values that can increase or decrease

### 3. Logs

#### LoggerProvider
- Factory for creating Logger instances
- Manages log processors

#### Logger
- Emits log records with severity levels
- Supports trace correlation via embedded span context

#### LogRecord
- Contains: timestamp, severity, body, attributes, trace context

## Data Flow

### Tracing Data Flow

```
StartSpan
    │
    ├─► Generate TraceId/SpanId
    │
    ├─► Sampler.ShouldSample()
    │       │
    │       ├─► Drop ──► Return NoopSpan
    │       │
    │       └─► Record/Sample ──► Continue
    │
    ├─► Create SpanImpl
    │
    └─► Processor.OnStart()
            │
            ▼
        Span Operations (SetAttribute, AddEvent, etc.)
            │
            ▼
        End()
            │
            ├─► Set end timestamp
            │
            └─► Processor.OnEnd()
                    │
                    ▼
                Exporter.Export()
                    │
                    ▼
                OTLP Serialization
                    │
                    ▼
                HTTP POST to Collector
```

### Context Propagation

```
Inject (Outgoing):
Context ──► Get Current Span ──► Create traceparent header
                                     │
                                     └─► Set in carrier (HTTP headers)

Extract (Incoming):
Carrier ──► Parse traceparent header ──► Create SpanContext
                                            │
                                            └─► Set in Context
```

## Thread Safety

The SDK is designed for concurrent use:

- **Context**: Thread-local storage for current span
- **Processors**: Thread-safe with mutex/atomic operations
- **CircularBuffer**: Lock-free SPSC for batch processor
- **Exporters**: Stateful but thread-safe

## C++11 Compatibility

The SDK implements C++11-compatible alternatives for later features:

| C++17 Feature | C++11 Alternative |
|--------------|-------------------|
| `std::string_view` | `nostd::string_view` |
| `std::optional<T>` | `nostd::optional<T>` |
| `std::span<T>` | `nostd::span<T>` |
| `if constexpr` | Template specialization |
| `std::shared_mutex` | Custom ReadWriteLock |

## Resource Management

Resources describe the entity producing telemetry:

- **Service**: name, version, instance.id, namespace
- **Host**: name, id, type
- **Process**: pid, executable.name, command
- **Telemetry SDK**: name, language, version

Resources are merged from multiple sources:
1. Environment variables (OTEL_RESOURCE_ATTRIBUTES)
2. Service configuration
3. Auto-detected attributes

## Error Handling

The SDK uses a defensive programming approach:

- Null checks with safe defaults
- Export failures are logged but don't crash
- Graceful degradation (fallback to noop implementations)
- Configurable timeouts for all blocking operations

## Configuration

Configuration is available via:

1. **Code**: Options structs for each component
2. **Environment Variables**:
   - `OTEL_RESOURCE_ATTRIBUTES`
   - `OTEL_SERVICE_NAME`
   - `OTEL_TRACES_EXPORTER`
   - `OTEL_EXPORTER_OTLP_ENDPOINT`