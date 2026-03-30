# AISF Tracer C++ SDK

[![License](https://img.shields.io/badge/license-Apache%202.0-blue.svg)](LICENSE)
[![C++11](https://img.shields.io/badge/C%2B%2B-11-blue.svg)](https://en.cppreference.com/w/cpp/11)

AISF Tracer is a C++ SDK implementing the [OpenTelemetry](https://opentelemetry.io/) specification for distributed tracing, metrics, and logs. It provides a complete solution for instrumenting C++ applications with observability signals.

## Features

- **Tracing**: Distributed tracing with span creation, attributes, events, and links
- **Metrics**: Counter, Gauge, Histogram, and UpDownCounter instruments
- **Logs**: Structured logging with trace correlation
- **OTLP Export**: HTTP and gRPC exporters for OpenTelemetry Collector
- **Context Propagation**: W3C TraceContext and Baggage propagation
- **C++11 Compatible**: Works with older compilers

## Quick Start

### Prerequisites

- C++11 compatible compiler
- CMake 3.5+
- libcurl (for OTLP HTTP exporter)

### Installation

```bash
git clone https://github.com/your-org/aisf-trace.git
cd aisf-trace
mkdir build && cd build
cmake ..
make
make install
```

### Basic Usage

```cpp
#include "aisf_trace/sdk/trace/tracer_provider.h"
#include "aisf_trace/sdk/trace/batch_span_processor.h"
#include "aisf_trace/exporters/otlp/otlp_http_exporter.h"

using namespace aisf_trace;

int main() {
    // Create OTLP exporter
    exporter::otlp::OtlpHttpExporterOptions exporter_options;
    exporter_options.url = "http://localhost:4318/v1/traces";
    auto exporter = std::make_unique<exporter::otlp::OtlpHttpSpanExporter>(exporter_options);

    // Create batch processor
    auto processor = std::make_unique<sdk::trace::BatchSpanProcessor>(std::move(exporter));

    // Create tracer provider
    auto provider = std::make_shared<sdk::trace::TracerProviderImpl>(std::move(processor));

    // Get tracer
    auto tracer = provider->GetTracer("my-service", "1.0.0");

    // Create a span
    auto span = tracer->StartSpan("my-operation");
    span->SetAttribute("key", "value");
    span->End();

    // Shutdown
    provider->Shutdown();
    return 0;
}
```

## Documentation

- [Architecture](docs/architecture.md) - System architecture and design
- [API Reference](docs/api_reference.md) - Complete API documentation
- [Integration Guide](docs/integration_guide.md) - How to integrate with your application
- [Configuration](docs/configuration.md) - Configuration options

## Examples

See the [examples](examples/) directory for complete examples:

- [trace_example.cc](examples/trace_example.cc) - Basic tracing example
- [metrics_example.cc](examples/metrics_example.cc) - Metrics example
- [logs_example.cc](examples/logs_example.cc) - Logging example
- [full_integration_example.cc](examples/full_integration_example.cc) - Complete integration

## Components

### Tracing

```cpp
// Create spans
auto span = tracer->StartSpan("operation-name");
span->SetAttribute("key", "value");
span->AddEvent("event-name");
span->SetStatus(StatusCode::kOk);
span->End();

// Scoped spans
{
    auto span = tracer->StartSpan("scoped");
    api::trace::ScopedSpan scoped(span);
    // ... span automatically ends when scope exits
}
```

### Metrics

```cpp
// Create instruments
auto counter = meter->CreateInt64Counter("requests_total");
auto histogram = meter->CreateDoubleHistogram("request_duration");
auto updown = meter->CreateInt64UpDownCounter("active_connections");

// Record measurements
counter->Add(1, {{"endpoint", "/api/users"}});
histogram->Record(0.123, {{"endpoint", "/api/users"}});
updown->Add(1);
```

### Logs

```cpp
// Log with trace correlation
auto logger = logger_provider->GetLogger("my-app");
logger->Info("Processing request", {{"request_id", "abc123"}});
logger->Error("Request failed", {{"error", "timeout"}});
```

### Context Propagation

```cpp
// Inject trace context into HTTP headers
std::map<std::string, std::string> headers;
propagation::InjectHttpHeaders(context::Context::GetCurrent(), headers);

// Extract trace context from HTTP headers
auto ctx = propagation::ExtractHttpHeaders(
    context::Context::GetCurrent(), headers);
```

## Configuration

### Environment Variables

```bash
export OTEL_SERVICE_NAME=my-service
export OTEL_EXPORTER_OTLP_ENDPOINT=http://collector:4318
export OTEL_TRACES_SAMPLER=traceidratio
export OTEL_TRACES_SAMPLER_ARG=0.1
```

### Code Configuration

```cpp
// OTLP HTTP Exporter
exporter::otlp::OtlpHttpExporterOptions opts;
opts.url = "http://collector:4318/v1/traces";
opts.timeout = std::chrono::milliseconds(30000);
opts.headers["Authorization"] = "Bearer token";

// Batch Processor
sdk::trace::BatchSpanProcessorOptions batch_opts;
batch_opts.max_queue_size = 4096;
batch_opts.schedule_delay = std::chrono::milliseconds(5000);

// Sampler
auto sampler = std::make_unique<sdk::trace::TraceIdRatioBasedSampler>(0.1);
```

## Building

```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release \
      -DAISF_TRACE_WITH_OTLP_HTTP=ON \
      -DAISF_TRACE_BUILD_TESTS=ON \
      -DAISF_TRACE_BUILD_EXAMPLES=ON \
      ..
make
make test
```

### CMake Options

| Option | Default | Description |
|--------|---------|-------------|
| `AISF_TRACE_BUILD_TESTS` | ON | Build unit tests |
| `AISF_TRACE_BUILD_EXAMPLES` | ON | Build example programs |
| `AISF_TRACE_WITH_OTLP_HTTP` | ON | Enable OTLP HTTP exporter |
| `AISF_TRACE_WITH_OTLP_GRPC` | OFF | Enable OTLP gRPC exporter |

## Dependencies

| Dependency | Version | Required |
|------------|---------|----------|
| CMake | >= 3.5 | Yes |
| libcurl | >= 7.55 | For HTTP exporter |
| Protobuf | >= 3.7 | For protobuf serialization |
| gRPC | >= 1.20 | For gRPC exporter (optional) |
| GoogleTest | >= 1.8 | For tests (optional) |

## License

Apache License 2.0

## Contributing

Contributions are welcome! Please read our contributing guidelines before submitting PRs.

## Support

- [GitHub Issues](https://github.com/your-org/aisf-trace/issues)
- [Documentation](docs/)

## Compatibility

- OpenTelemetry Specification: v1.0.0
- OTLP Protocol: v1.0.0
- W3C TraceContext: v1.0.0
- W3C Baggage: v1.0.0