# AISF Tracer C++ SDK - Configuration

## Overview

This document describes all configuration options for the AISF Tracer C++ SDK.

## Environment Variables

### Service Identification

| Variable | Description | Example |
|----------|-------------|---------|
| `OTEL_SERVICE_NAME` | Sets the service name | `my-service` |
| `OTEL_RESOURCE_ATTRIBUTES` | Key-value pairs for resource attributes | `key1=value1,key2=value2` |

### Exporter Configuration

| Variable | Description | Default |
|----------|-------------|---------|
| `OTEL_TRACES_EXPORTER` | Traces exporter type | `otlp` |
| `OTEL_METRICS_EXPORTER` | Metrics exporter type | `otlp` |
| `OTEL_LOGS_EXPORTER` | Logs exporter type | `otlp` |
| `OTEL_EXPORTER_OTLP_ENDPOINT` | OTLP endpoint URL | `http://localhost:4318` |
| `OTEL_EXPORTER_OTLP_TRACES_ENDPOINT` | OTLP traces endpoint | `{endpoint}/v1/traces` |
| `OTEL_EXPORTER_OTLP_METRICS_ENDPOINT` | OTLP metrics endpoint | `{endpoint}/v1/metrics` |
| `OTEL_EXPORTER_OTLP_LOGS_ENDPOINT` | OTLP logs endpoint | `{endpoint}/v1/logs` |
| `OTEL_EXPORTER_OTLP_HEADERS` | Headers for all requests | `key1=value1,key2=value2` |
| `OTEL_EXPORTER_OTLP_TIMEOUT` | Request timeout in milliseconds | `10000` |

### Propagation

| Variable | Description | Default |
|----------|-------------|---------|
| `OTEL_PROPAGATORS` | Comma-separated list of propagators | `tracecontext,baggage` |

### Sampling

| Variable | Description | Default |
|----------|-------------|---------|
| `OTEL_TRACES_SAMPLER` | Sampler type | `parentbased_always_on` |
| `OTEL_TRACES_SAMPLER_ARG` | Sampler argument (for probability) | `1.0` |

### Batch Processing

| Variable | Description | Default |
|----------|-------------|---------|
| `OTEL_BSP_SCHEDULE_DELAY` | Delay between exports (ms) | `5000` |
| `OTEL_BSP_EXPORT_TIMEOUT` | Export timeout (ms) | `30000` |
| `OTEL_BSP_MAX_QUEUE_SIZE` | Maximum queue size | `2048` |
| `OTEL_BSP_MAX_EXPORT_BATCH_SIZE` | Maximum batch size | `512` |

### Metrics

| Variable | Description | Default |
|----------|-------------|---------|
| `OTEL_METRIC_EXPORT_INTERVAL` | Export interval (ms) | `60000` |
| `OTEL_METRIC_EXPORT_TIMEOUT` | Export timeout (ms) | `30000` |

## Code Configuration

### TracerProvider

```cpp
#include "aisf_trace/sdk/trace/tracer_provider.h"

sdk::trace::TracerProviderOptions options;

// Resource configuration
options.resource = sdk::Resource::CreateServiceResource("my-service", "1.0.0");
options.resource.SetAttribute("deployment.environment", "production");

// Sampler configuration
options.sampler = std::make_unique<sdk::trace::TraceIdRatioBasedSampler>(0.1);

auto provider = std::make_shared<sdk::trace::TracerProviderImpl>(options);
```

### BatchSpanProcessor

```cpp
#include "aisf_trace/sdk/trace/batch_span_processor.h"

sdk::trace::BatchSpanProcessorOptions options;

// Queue configuration
options.max_queue_size = 4096;           // Maximum spans to buffer
options.max_export_batch_size = 1024;    // Spans per export

// Timing configuration
options.schedule_delay = std::chrono::milliseconds(5000);   // Export every 5s
options.export_timeout = std::chrono::milliseconds(30000);  // 30s timeout

auto processor = std::make_unique<sdk::trace::BatchSpanProcessor>(
    std::move(exporter), options);
```

### SimpleSpanProcessor

```cpp
#include "aisf_trace/sdk/trace/simple_span_processor.h"

// For development/testing only - exports synchronously
auto processor = std::make_unique<sdk::trace::SimpleSpanProcessor>(
    std::move(exporter));
```

### Samplers

```cpp
#include "aisf_trace/sdk/trace/sampler.h"

// Always sample (default for development)
auto sampler = std::make_unique<sdk::trace::AlwaysOnSampler>();

// Never sample (for testing)
auto sampler = std::make_unique<sdk::trace::AlwaysOffSampler>();

// Probability-based (10% sampling)
auto sampler = std::make_unique<sdk::trace::TraceIdRatioBasedSampler>(0.1);

// Parent-based (follows parent's sampling decision)
auto sampler = std::make_unique<sdk::trace::ParentBasedSampler>(
    std::make_unique<sdk::trace::AlwaysOnSampler>()  // Root sampler
);
```

### OTLP HTTP Exporter

```cpp
#include "aisf_trace/exporters/otlp/otlp_http_exporter.h"

exporter::otlp::OtlpHttpExporterOptions options;

// Endpoint configuration
options.url = "http://collector:4318/v1/traces";

// Content type
options.content_type = exporter::otlp::HttpClientOptions::ContentType::kProtobuf;
// or
options.content_type = exporter::otlp::HttpClientOptions::ContentType::kJson;

// Timeout
options.timeout = std::chrono::milliseconds(30000);

// Headers
options.headers["Authorization"] = "Bearer my-token";
options.headers["X-Custom-Header"] = "custom-value";

// SSL configuration
options.use_ssl = true;
options.ssl_cert_path = "/path/to/ca.crt";

auto exporter = std::make_unique<exporter::otlp::OtlpHttpSpanExporter>(options);
```

### Resource Configuration

```cpp
#include "aisf_trace/sdk/resource.h"

// Create service resource
auto resource = sdk::Resource::CreateServiceResource("my-service", "1.0.0");

// Add custom attributes
resource.SetAttribute("deployment.environment", "production");
resource.SetAttribute("service.namespace", "my-namespace");
resource.SetAttribute("service.instance.id", "instance-1");

// Merge multiple resources
auto resource = sdk::Resource::CreateDefault()
    .Merge(sdk::Resource::FromEnvironment())
    .Merge(sdk::Resource::Detect())
    .Merge(sdk::Resource::CreateServiceResource("my-service"));

// Use resource detectors
sdk::HostResourceDetector host_detector;
sdk::ProcessResourceDetector process_detector;

auto resource = sdk::Resource::CreateDefault()
    .Merge(host_detector.Detect())
    .Merge(process_detector.Detect());
```

### MeterProvider

```cpp
#include "aisf_trace/sdk/metrics/meter_provider.h"

sdk::metrics::MeterProviderOptions options;
options.resource = sdk::Resource::CreateServiceResource("my-service");

auto provider = std::make_shared<sdk::metrics::MeterProviderImpl>(options);

// Add reader for periodic export
// provider->AddReader(std::move(reader));
```

### LoggerProvider

```cpp
#include "aisf_trace/sdk/logs/logger_provider.h"

sdk::logs::LoggerProviderOptions options;
options.resource = sdk::Resource::CreateServiceResource("my-service");

auto provider = std::make_shared<sdk::logs::LoggerProviderImpl>(options);

// Add processor
// provider->AddProcessor(std::move(processor));
```

## Configuration Best Practices

### Development Environment

```cpp
// Use simple processor for immediate feedback
auto processor = std::make_unique<sdk::trace::SimpleSpanProcessor>(std::move(exporter));

// Always-on sampling
auto sampler = std::make_unique<sdk::trace::AlwaysOnSampler>();

// Short timeouts for quick feedback
exporter_options.timeout = std::chrono::milliseconds(5000);
```

### Production Environment

```cpp
// Batch processor for efficiency
sdk::trace::BatchSpanProcessorOptions batch_opts;
batch_opts.max_queue_size = 10000;
batch_opts.schedule_delay = std::chrono::milliseconds(5000);
auto processor = std::make_unique<sdk::trace::BatchSpanProcessor>(
    std::move(exporter), batch_opts);

// Probability-based sampling for high volume
auto sampler = std::make_unique<sdk::trace::TraceIdRatioBasedSampler>(0.1);

// Longer timeouts for reliability
exporter_options.timeout = std::chrono::milliseconds(30000);
```

### High-Volume Services

```cpp
// Larger queues and batches
batch_opts.max_queue_size = 50000;
batch_opts.max_export_batch_size = 2048;

// Lower sampling rate
auto sampler = std::make_unique<sdk::trace::TraceIdRatioBasedSampler>(0.01);

// More frequent exports to avoid queue buildup
batch_opts.schedule_delay = std::chrono::milliseconds(1000);
```

## Configuration Validation

The SDK validates configuration and falls back to defaults when needed:

- Invalid URLs default to `http://localhost:4318`
- Sampling probabilities outside [0, 1] are clamped
- Queue sizes below 1 default to 2048
- Timeouts below 0 default to 10000ms

## Troubleshooting

### Enable Debug Logging

```cpp
// Set log level (implementation-specific)
// This would typically be done via your logging framework
```

### Check Export Health

```cpp
// Check if exporter is initialized
if (!exporter->IsInitialized()) {
    // Handle initialization failure
}

// Check export results
auto result = exporter->Export(spans);
if (result != sdk::trace::ExportResult::kSuccess) {
    // Handle export failure
}
```

### Common Issues

1. **No traces appearing**
   - Check collector endpoint is reachable
   - Verify headers for authentication
   - Check sampling rate isn't too low

2. **High memory usage**
   - Reduce queue size
   - Lower export interval
   - Enable sampling

3. **Slow exports**
   - Increase timeout
   - Use batch processor
   - Check network connectivity

4. **Missing spans**
   - Check ForceFlush() is called before shutdown
   - Verify processor queue isn't full
   - Check for sampling decisions