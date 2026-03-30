# AISF Tracer C++ SDK - Integration Guide

## Quick Start

### Prerequisites

- C++11 compatible compiler (GCC 4.8+, Clang 3.4+, MSVC 2015+)
- CMake 3.5+
- libcurl (for OTLP HTTP exporter)
- Protobuf 3.7+ (optional, for protobuf serialization)

### Installation

#### From Source

```bash
git clone https://github.com/your-org/aisf-trace.git
cd aisf-trace
mkdir build && cd build
cmake ..
make
make install
```

#### CMake Integration

```cmake
# Find the package
find_package(aisf_trace REQUIRED)

# Link your target
target_link_libraries(your_target aisf_trace::aisf_trace)
```

### Basic Usage

#### 1. Initialize Tracing

```cpp
#include "aisf_trace/sdk/trace/tracer_provider.h"
#include "aisf_trace/sdk/trace/batch_span_processor.h"
#include "aisf_trace/exporters/otlp/otlp_http_exporter.h"

using namespace aisf_trace;

// Create exporter
exporter::otlp::OtlpHttpExporterOptions exporter_options;
exporter_options.url = "http://localhost:4318/v1/traces";

auto exporter = std::make_unique<exporter::otlp::OtlpHttpSpanExporter>(exporter_options);

// Create processor
auto processor = std::make_unique<sdk::trace::BatchSpanProcessor>(std::move(exporter));

// Create provider
sdk::trace::TracerProviderOptions provider_options;
provider_options.resource = sdk::Resource::CreateServiceResource("my-service", "1.0.0");

auto provider = std::make_shared<sdk::trace::TracerProviderImpl>(
    std::move(processor), provider_options);

// Get tracer
auto tracer = provider->GetTracer("my-instrumentation", "1.0.0");
```

#### 2. Create Spans

```cpp
// Start a span
auto span = tracer->StartSpan("my-operation");

// Add attributes
span->SetAttribute("user.id", "12345");
span->SetAttribute("operation.type", "query");

// Add events
span->AddEvent("cache-hit", {{"key", common::AttributeValue("user:12345")}});

// Set status
span->SetStatus(api::trace::StatusCode::kOk);

// End span
span->End();
```

#### 3. Scoped Spans

```cpp
// Span automatically ends when scope exits
{
    auto span = tracer->StartSpan("scoped-operation");
    api::trace::ScopedSpan scoped_span(span);

    // Do work...
    span->SetAttribute("result", "success");
}
```

#### 4. Child Spans

```cpp
auto parent = tracer->StartSpan("parent-operation");
{
    auto scope = context::WithCurrentSpan(parent);

    // This will be a child of parent
    auto child = tracer->StartSpan("child-operation");
    child->End();
}
parent->End();
```

### HTTP Server Integration

```cpp
#include "aisf_trace/propagation/http_trace_context.h"

void HandleRequest(const HttpRequest& request, HttpResponse& response) {
    // Extract trace context from incoming headers
    auto ctx = propagation::ExtractHttpHeaders(
        context::Context::GetCurrent(),
        request.headers);

    // Start server span
    auto span = tracer->StartSpan("HTTP " + request.method + " " + request.path,
        api::trace::StartSpanOptions()
            .kind = api::trace::StartSpanOptions::SpanKind::kServer
    );

    span->SetAttribute("http.method", request.method);
    span->SetAttribute("http.url", request.url);
    span->SetAttribute("http.host", request.host);

    auto scope = context::WithCurrentSpan(span);

    // Process request...

    span->SetAttribute("http.status_code", response.status_code);
    span->End();
}
```

### HTTP Client Integration

```cpp
#include "aisf_trace/propagation/http_trace_context.h"

void MakeRequest(const std::string& url) {
    // Start client span
    auto span = tracer->StartSpan("HTTP GET",
        api::trace::StartSpanOptions()
            .kind = api::trace::StartSpanOptions::SpanKind::kClient
    );

    span->SetAttribute("http.url", url);
    span->SetAttribute("http.method", "GET");

    auto scope = context::WithCurrentSpan(span);

    // Inject trace context into outgoing headers
    std::map<std::string, std::string> headers;
    propagation::InjectHttpHeaders(context::Context::GetCurrent(), headers);

    // Make HTTP request with headers...

    span->SetAttribute("http.status_code", response.status);
    span->End();
}
```

### Database Integration

```cpp
void QueryDatabase(const std::string& query) {
    auto span = tracer->StartSpan("DB Query",
        api::trace::StartSpanOptions()
            .kind = api::trace::StartSpanOptions::SpanKind::kClient
    );

    span->SetAttribute("db.system", "postgresql");
    span->SetAttribute("db.statement", query);
    span->SetAttribute("db.name", "mydb");

    // Execute query...

    span->SetAttribute("db.rows_affected", rows_affected);
    span->End();
}
```

### Metrics Integration

```cpp
#include "aisf_trace/sdk/metrics/meter_provider.h"

// Setup metrics
auto meter_provider = std::make_shared<sdk::metrics::MeterProviderImpl>();
auto meter = meter_provider->GetMeter("my-app");

// Create instruments
auto request_counter = meter->CreateInt64Counter("requests_total",
    {"Total requests", "1"});
auto request_duration = meter->CreateDoubleHistogram("request_duration_seconds",
    {"Request duration", "s"});

// Record metrics
request_counter->Add(1, {{"endpoint", "/api/users"}});
request_duration->Record(0.123, {{"endpoint", "/api/users"}});
```

### Logs Integration

```cpp
#include "aisf_trace/sdk/logs/logger_provider.h"

// Setup logging
auto logger_provider = std::make_shared<sdk::logs::LoggerProviderImpl>();
auto logger = logger_provider->GetLogger("my-app");

// Log with trace correlation
auto span = tracer->StartSpan("operation");
{
    auto scope = context::WithCurrentSpan(span);

    // This log will be correlated with the span
    logger->Info("Processing request", {
        {"request_id", common::AttributeValue("abc123")}
    });
}
span->End();
```

### Graceful Shutdown

```cpp
// At application shutdown
tracer_provider->ForceFlush(std::chrono::seconds(10));
tracer_provider->Shutdown();

meter_provider->ForceFlush(std::chrono::seconds(10));
meter_provider->Shutdown();

logger_provider->ForceFlush(std::chrono::seconds(10));
logger_provider->Shutdown();
```

## Configuration Options

### Environment Variables

| Variable | Description |
|----------|-------------|
| `OTEL_SERVICE_NAME` | Service name |
| `OTEL_RESOURCE_ATTRIBUTES` | Resource attributes (key1=value1,key2=value2) |
| `OTEL_TRACES_EXPORTER` | Traces exporter (otlp, none) |
| `OTEL_EXPORTER_OTLP_ENDPOINT` | OTLP endpoint URL |
| `OTEL_EXPORTER_OTLP_HEADERS` | OTLP headers (key1=value1,key2=value2) |

### Code Configuration

```cpp
// OTLP HTTP Exporter
exporter::otlp::OtlpHttpExporterOptions exporter_opts;
exporter_opts.url = "http://collector:4318/v1/traces";
exporter_opts.timeout = std::chrono::milliseconds(30000);
exporter_opts.headers["Authorization"] = "Bearer token";

// Batch Processor
sdk::trace::BatchSpanProcessorOptions processor_opts;
processor_opts.max_queue_size = 4096;
processor_opts.schedule_delay = std::chrono::milliseconds(1000);
processor_opts.max_export_batch_size = 1024;

// Sampler
auto sampler = std::make_unique<sdk::trace::TraceIdRatioBasedSampler>(0.1);  // 10% sampling

// Resource
auto resource = sdk::Resource::CreateServiceResource("my-service", "1.0.0")
    .Merge(sdk::Resource::FromEnvironment())
    .Merge(sdk::Resource::Detect());
```

## Best Practices

### Span Naming

- Use clear, descriptive names
- Avoid dynamic values (use attributes instead)
- Follow naming conventions: `<component>.<operation>`

```cpp
// Good
span->SetAttribute("user.id", user_id);
auto span = tracer->StartSpan("database.query");

// Bad
auto span = tracer->StartSpan("query_user_" + user_id);
```

### Attributes

- Use consistent attribute names
- Include relevant context
- Don't include sensitive data

```cpp
// Good
span->SetAttribute("db.system", "postgresql");
span->SetAttribute("db.statement", query);
span->SetAttribute("db.name", "mydb");

// Avoid
span->SetAttribute("password", password);  // Sensitive!
```

### Error Handling

- Record exceptions as events
- Set error status
- Include error details

```cpp
try {
    // Operation that might fail
} catch (const std::exception& e) {
    span->RecordException("std::runtime_error", e.what());
    span->SetStatus(api::trace::StatusCode::kError, e.what());
    throw;
}
```

### Performance

- Use batch processor in production
- Configure appropriate queue sizes
- Set reasonable timeouts
- Use sampling for high-volume services

```cpp
// Production configuration
sdk::trace::BatchSpanProcessorOptions opts;
opts.max_queue_size = 10000;
opts.schedule_delay = std::chrono::milliseconds(5000);
```