// Example: Full Integration
// This example demonstrates tracing, metrics, and logs working together.

#include <iostream>
#include <thread>
#include <chrono>
#include <random>
#include <map>

#include "aisf_trace/api/trace/tracer_provider.h"
#include "aisf_trace/api/trace/tracer.h"
#include "aisf_trace/api/trace/span.h"
#include "aisf_trace/api/metrics/meter_provider.h"
#include "aisf_trace/api/metrics/meter.h"
#include "aisf_trace/api/logs/logger_provider.h"
#include "aisf_trace/api/logs/logger.h"
#include "aisf_trace/api/context.h"
#include "aisf_trace/sdk/trace/tracer_provider.h"
#include "aisf_trace/sdk/trace/batch_span_processor.h"
#include "aisf_trace/sdk/metrics/meter_provider.h"
#include "aisf_trace/sdk/logs/logger_provider.h"
#include "aisf_trace/exporters/otlp/otlp_http_exporter.h"
#include "aisf_trace/propagation/w3c_trace_context.h"
#include "aisf_trace/propagation/http_trace_context.h"

using namespace aisf_trace;

// Simulated HTTP server handler
class HttpHandler {
public:
    HttpHandler(api::trace::Tracer& tracer,
                api::metrics::Meter& meter,
                api::logs::Logger& logger)
        : tracer_(tracer),
          meter_(meter),
          logger_(logger),
          request_counter_(meter.CreateInt64Counter("http_requests_total")),
          request_duration_(meter.CreateDoubleHistogram("http_request_duration_seconds")),
          active_requests_(meter.CreateInt64UpDownCounter("http_active_requests")) {}

    void HandleRequest(const std::string& path,
                      const std::map<std::string, std::string>& headers) {
        // Extract trace context from incoming headers
        auto parent_context = propagation::ExtractHttpHeaders(
            context::Context::GetCurrent(), headers);

        // Start span with parent context
        api::trace::StartSpanOptions options;
        auto parent_span = parent_context.GetValue<api::trace::Span>(context::Context::kSpanKey);
        if (parent_span) {
            // Parent span exists, we would set options.parent here
        }
        auto span = tracer_.StartSpan("HTTP " + path, options);

        span->SetAttribute("http.method", "GET");
        span->SetAttribute("http.route", path);
        span->SetSpanKind(api::trace::StartSpanOptions::SpanKind::kServer);

        auto scope = context::WithCurrentSpan(span);

        // Increment active requests
        active_requests_->Add(1);

        // Log request
        logger_.Info("Handling request", {
            {"http.method", common::AttributeValue("GET")},
            {"http.path", common::AttributeValue(path)}
        });

        auto start = std::chrono::steady_clock::now();

        try {
            // Simulate request processing
            ProcessRequest(path);

            span->SetStatus(api::trace::StatusCode::kOk);
            common::AttributeMap attrs1;
            attrs1["status"] = common::AttributeValue("success");
            request_counter_->Add(1, attrs1);

        } catch (const std::exception& e) {
            span->RecordException("std::exception", e.what());
            span->SetStatus(api::trace::StatusCode::kError, e.what());
            common::AttributeMap attrs2;
            attrs2["status"] = common::AttributeValue("error");
            request_counter_->Add(1, attrs2);
            logger_.Error("Request failed", {{"error", common::AttributeValue(e.what())}});
        }

        // Record duration
        auto duration = std::chrono::duration<double>(
            std::chrono::steady_clock::now() - start).count();
        common::AttributeMap attrs3;
        attrs3["path"] = common::AttributeValue(path);
        request_duration_->Record(duration, attrs3);

        // Decrement active requests
        active_requests_->Add(-1);

        span->End();
    }

private:
    void ProcessRequest(const std::string& path) {
        // Simulate database query
        auto db_span = tracer_.StartSpan("DB Query");
        db_span->SetAttribute("db.system", "postgresql");
        db_span->SetAttribute("db.statement", "SELECT * FROM users");

        std::this_thread::sleep_for(std::chrono::milliseconds(50));

        db_span->End();

        // Simulate cache lookup
        auto cache_span = tracer_.StartSpan("Cache Lookup");
        cache_span->SetAttribute("cache.hit", true);

        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        cache_span->End();

        // Random failure
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(1, 10);
        if (dis(gen) == 1) {
            throw std::runtime_error("Random failure");
        }
    }

    api::trace::Tracer& tracer_;
    api::metrics::Meter& meter_;
    api::logs::Logger& logger_;
    nostd::shared_ptr<api::metrics::Counter<int64_t>> request_counter_;
    nostd::shared_ptr<api::metrics::Histogram<double>> request_duration_;
    nostd::shared_ptr<api::metrics::UpDownCounter<int64_t>> active_requests_;
};

int main() {
    std::cout << "AISF Trace - Full Integration Example\n";
    std::cout << "=====================================\n\n";

    // Create shared resource
    auto resource = sdk::Resource::CreateServiceResource("integration-example", "1.0.0");

    // Setup tracing
    exporter::otlp::OtlpHttpExporterOptions trace_exporter_options;
    trace_exporter_options.url = "http://localhost:4318/v1/traces";

    auto trace_exporter = std::unique_ptr<exporter::otlp::OtlpHttpSpanExporter>(
        new exporter::otlp::OtlpHttpSpanExporter(trace_exporter_options));
    auto trace_processor = std::unique_ptr<sdk::trace::BatchSpanProcessor>(
        new sdk::trace::BatchSpanProcessor(std::move(trace_exporter)));

    sdk::trace::TracerProviderOptions trace_options;
    trace_options.resource = resource;

    auto tracer_provider = std::make_shared<sdk::trace::TracerProviderImpl>(
        std::move(trace_processor));
    auto tracer = tracer_provider->GetTracer("integration-tracer");

    // Setup metrics
    sdk::metrics::MeterProviderOptions metrics_options;
    metrics_options.resource = resource;

    auto meter_provider = std::make_shared<sdk::metrics::MeterProviderImpl>(metrics_options);
    auto meter = meter_provider->GetMeter("integration-meter");

    // Setup logs
    sdk::logs::LoggerProviderOptions logs_options;
    logs_options.resource = resource;

    auto logger_provider = std::make_shared<sdk::logs::LoggerProviderImpl>(logs_options);
    auto logger = logger_provider->GetLogger("integration-logger");

    std::cout << "Simulating HTTP requests...\n";

    // Create handler
    HttpHandler handler(*tracer, *meter, *logger);

    // Simulate incoming requests
    std::vector<std::string> paths = {"/api/users", "/api/products", "/api/orders"};
    std::map<std::string, std::string> headers;  // Would contain traceparent in real scenario

    for (int i = 0; i < 5; ++i) {
        std::string path = paths[i % paths.size()];
        std::cout << "Request " << (i + 1) << ": " << path << "\n";

        handler.HandleRequest(path, headers);

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    std::cout << "\nShutting down...\n";

    // Force flush and shutdown all providers
    tracer_provider->ForceFlush(std::chrono::seconds(5));
    tracer_provider->Shutdown();

    meter_provider->ForceFlush(std::chrono::seconds(5));
    meter_provider->Shutdown();

    logger_provider->ForceFlush(std::chrono::seconds(5));
    logger_provider->Shutdown();

    std::cout << "\nDone! Check your OpenTelemetry Collector for:\n";
    std::cout << "  - Traces\n";
    std::cout << "  - Metrics\n";
    std::cout << "  - Logs\n";

    return 0;
}