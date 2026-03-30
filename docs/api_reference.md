# AISF Tracer C++ SDK - API Reference

## Tracing API

### TracerProvider

```cpp
#include "aisf_trace/api/trace/tracer_provider.h"

namespace aisf_trace {
namespace api {
namespace trace {

class TracerProvider {
public:
    virtual ~TracerProvider() = default;

    // Get or create a tracer
    virtual nostd::shared_ptr<Tracer> GetTracer(
        const std::string& name,
        const std::string& version = "",
        const std::string& schema_url = "") = 0;

    // Force flush pending spans
    virtual bool ForceFlush(std::chrono::microseconds timeout =
                           std::chrono::microseconds::max()) = 0;

    // Shutdown the provider
    virtual bool Shutdown(std::chrono::microseconds timeout =
                         std::chrono::microseconds::max()) = 0;
};

} // namespace trace
} // namespace api
} // namespace aisf_trace
```

### Tracer

```cpp
#include "aisf_trace/api/trace/tracer.h"

// Start a span
auto span = tracer->StartSpan("operation-name");

// Start a span with options
api::trace::StartSpanOptions options;
options.kind = api::trace::StartSpanOptions::SpanKind::kServer;
options.attributes["key"] = common::AttributeValue("value");

auto span = tracer->StartSpan("operation-name", options);

// Start a root span (no parent)
auto root_span = tracer->StartRootSpan("root-operation");
```

### Span

```cpp
#include "aisf_trace/api/trace/span.h"

// Set attributes
span->SetAttribute("string-key", "value");
span->SetAttribute("int-key", 42);
span->SetAttribute("double-key", 3.14);
span->SetAttribute("bool-key", true);

// Add events
span->AddEvent("event-name");
span->AddEvent("event-with-attrs", {
    {"key1", common::AttributeValue("value1")},
    {"key2", common::AttributeValue(42)}
});

// Set status
span->SetStatus(api::trace::StatusCode::kOk);
span->SetStatus(api::trace::StatusCode::kError, "Error description");

// Set name (can be updated)
span->SetName("new-name");

// Add links
api::trace::Link link(other_span_context);
span->AddLink(link);

// Record exception
span->RecordException("std::runtime_error", "Error message");

// End the span
span->End();

// Scoped span (auto-end on scope exit)
{
    api::trace::ScopedSpan scoped_span(tracer->StartSpan("operation"));
    // ... do work ...
    // span automatically ends when scope exits
}
```

### SpanContext

```cpp
#include "aisf_trace/api/trace/span_context.h"

// Get context from span
auto context = span->GetContext();

// Check validity
if (context.IsValid()) { /* ... */ }

// Check if sampled
if (context.IsSampled()) { /* ... */ }

// Check if remote
if (context.IsRemote()) { /* ... */ }

// Access IDs
auto trace_id = context.TraceId();  // TraceId
auto span_id = context.SpanId();    // SpanId
auto flags = context.TraceFlags();  // TraceFlags
```

## Context API

```cpp
#include "aisf_trace/api/context.h"

// Get current context
auto ctx = context::Context::GetCurrent();

// Set current context
context::Context::SetCurrent(ctx);

// Get current span
auto span = context::GetCurrentSpan();

// Set span in context
auto new_ctx = context::WithSpan(ctx, span);

// Scoped span
auto scope = context::WithCurrentSpan(span);
// span is current within this scope
```

## Metrics API

### MeterProvider

```cpp
#include "aisf_trace/api/metrics/meter_provider.h"

// Get a meter
auto meter = provider->GetMeter("meter-name", "1.0.0");
```

### Meter

```cpp
#include "aisf_trace/api/metrics/meter.h"

// Create counters
auto int_counter = meter->CreateInt64Counter("requests_total",
    {"Total requests", "1"});
auto double_counter = meter->CreateDoubleCounter("bytes_total",
    {"Total bytes", "By"});

// Create histograms
auto int_histogram = meter->CreateInt64Histogram("request_size",
    {"Request size distribution", "By"});
auto double_histogram = meter->CreateDoubleHistogram("request_duration",
    {"Request duration", "s"});

// Create up-down counters
auto int_updown = meter->CreateInt64UpDownCounter("active_connections",
    {"Active connections", "1"});

// Create gauges
auto int_gauge = meter->CreateInt64Gauge("cpu_usage",
    {"CPU usage percent", "%"});
```

### Counter

```cpp
#include "aisf_trace/api/metrics/counter.h"

// Add value (must be non-negative)
counter->Add(1);
counter->Add(10, {{"endpoint", common::AttributeValue("/api/users")}});
```

### Histogram

```cpp
#include "aisf_trace/api/metrics/histogram.h"

// Record value
histogram->Record(0.5);
histogram->Record(0.123, {{"endpoint", common::AttributeValue("/api/users")}});
```

### UpDownCounter

```cpp
#include "aisf_trace/api/metrics/up_down_counter.h"

// Add value (can be negative)
updown_counter->Add(1);   // Increment
updown_counter->Add(-1);  // Decrement
```

## Logs API

### LoggerProvider

```cpp
#include "aisf_trace/api/logs/logger_provider.h"

// Get a logger
auto logger = provider->GetLogger("logger-name", "1.0.0");
```

### Logger

```cpp
#include "aisf_trace/api/logs/logger.h"

// Simple logging
logger->Info("Message");
logger->Debug("Debug message", {{"key", common::AttributeValue("value")}});
logger->Warn("Warning message");
logger->Error("Error message");
logger->Fatal("Fatal message");

// Custom severity
logger->Log(api::logs::Severity::kInfo, "Message");

// With attributes
logger->Log(api::logs::Severity::kError, "Error occurred", {
    {"error_code", common::AttributeValue(500)},
    {"error_message", common::AttributeValue("Internal server error")}
});
```

## Propagation API

### W3C TraceContext

```cpp
#include "aisf_trace/propagation/w3c_trace_context.h"

propagation::W3CTraceContextPropagator propagator;

// Inject context into headers
std::map<std::string, std::string> headers;
propagation::HttpHeadersTextMapWriter writer(headers);
propagator.Inject(context::Context::GetCurrent(), writer.GetCarrier());
// headers now contain "traceparent" and optionally "tracestate"

// Extract context from headers
propagation::HttpHeadersTextMapReader reader(headers);
auto new_context = propagator.Extract(context::Context::GetCurrent(),
                                      reader.GetCarrier());
```

### Baggage

```cpp
#include "aisf_trace/propagation/baggage_propagator.h"

// Set baggage
auto baggage = propagation::Baggage().Set("key", "value");
auto ctx = propagation::SetBaggage(context::Context::GetCurrent(), baggage);

// Get baggage
std::string value;
if (propagation::GetBaggageValue(ctx, "key", &value)) {
    // Found: value == "value"
}
```

## SDK Configuration

### TracerProvider Options

```cpp
#include "aisf_trace/sdk/trace/tracer_provider.h"

sdk::trace::TracerProviderOptions options;
options.resource = sdk::Resource::CreateServiceResource("my-service", "1.0.0");
options.sampler = std::make_unique<sdk::trace::AlwaysOnSampler>();

auto provider = std::make_shared<sdk::trace::TracerProviderImpl>(options);
```

### BatchSpanProcessor Options

```cpp
#include "aisf_trace/sdk/trace/batch_span_processor.h"

sdk::trace::BatchSpanProcessorOptions options;
options.max_queue_size = 2048;
options.schedule_delay = std::chrono::milliseconds(5000);
options.max_export_batch_size = 512;
options.export_timeout = std::chrono::milliseconds(30000);

auto processor = std::make_unique<sdk::trace::BatchSpanProcessor>(
    std::move(exporter), options);
```

### OTLP HTTP Exporter Options

```cpp
#include "aisf_trace/exporters/otlp/otlp_http_exporter.h"

exporter::otlp::OtlpHttpExporterOptions options;
options.url = "http://localhost:4318/v1/traces";
options.timeout = std::chrono::milliseconds(10000);
options.content_type = exporter::otlp::HttpClientOptions::ContentType::kProtobuf;
options.headers["Authorization"] = "Bearer token";

auto exporter = std::make_unique<exporter::otlp::OtlpHttpSpanExporter>(options);
```

## Common Types

### Timestamp

```cpp
#include "aisf_trace/common/timestamp.h"

// Current time
auto now = common::Timestamp::Now();

// From nanoseconds
auto ts = common::Timestamp::FromNanoseconds(1234567890);

// From milliseconds
auto ts = common::Timestamp::FromMilliseconds(12345);

// Convert to string
std::string iso = ts.ToISO8601();

// Arithmetic
auto later = now + std::chrono::milliseconds(1000);
auto duration = later - now;
```

### AttributeValue

```cpp
#include "aisf_trace/common/attribute.h"

// Various types
common::AttributeValue bool_val(true);
common::AttributeValue int_val(42);
common::AttributeValue int64_val(static_cast<int64_t>(42));
common::AttributeValue uint64_val(static_cast<uint64_t>(42));
common::AttributeValue double_val(3.14);
common::AttributeValue string_val("value");

// Array types
common::AttributeValue int_array(std::vector<int64_t>{1, 2, 3});
common::AttributeValue double_array(std::vector<double>{1.0, 2.0, 3.0});
common::AttributeValue string_array(std::vector<std::string>{"a", "b", "c"});

// Get type
auto type = value.GetType();  // AttributeValueType enum

// Get value
if (value.GetType() == AttributeValueType::kString) {
    std::string str = value.GetString();
}
```

### KeyValueIterable

```cpp
#include "aisf_trace/common/key_value_iterable.h"

// Using builder
auto builder = common::KeyValueBuilder()
    .Add("key1", "value1")
    .Add("key2", 42)
    .Add("key3", 3.14);

// Iterate
builder.ForEachEntry([](const std::string& key, const common::AttributeValue& value) {
    // Process each key-value pair
    return true;  // Continue iteration
});
```