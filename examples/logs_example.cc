// Example: Logs
// This example demonstrates how to emit logs with trace correlation.

#include <iostream>
#include <thread>

#include "aisf_trace/api/logs/logger_provider.h"
#include "aisf_trace/api/logs/logger.h"
#include "aisf_trace/api/trace/tracer.h"
#include "aisf_trace/api/context.h"
#include "aisf_trace/sdk/logs/logger_provider.h"
#include "aisf_trace/sdk/trace/tracer_provider.h"

using namespace aisf_trace;

int main() {
    std::cout << "AISF Trace - Logs Example\n";
    std::cout << "=========================\n\n";

    // Create logger provider
    sdk::logs::LoggerProviderOptions log_options;
    log_options.resource = sdk::Resource::CreateServiceResource("logs-example", "1.0.0");

    auto logger_provider = std::make_shared<sdk::logs::LoggerProviderImpl>(log_options);

    // Create tracer provider for trace correlation
    sdk::trace::TracerProviderOptions trace_options;
    trace_options.resource = sdk::Resource::CreateServiceResource("logs-example", "1.0.0");

    auto tracer_provider = std::make_shared<sdk::trace::TracerProviderImpl>();
    auto tracer = tracer_provider->GetTracer("example-tracer");

    // Get a logger
    auto logger = logger_provider->GetLogger("example-logger", "1.0.0");

    std::cout << "Emitting logs...\n";

    // Simple log messages
    logger->Info("Application started");
    logger->Debug("Debug information", {{"key", common::AttributeValue("value")}});
    logger->Warn("Warning message", {{"count", common::AttributeValue(42)}});
    logger->Error("Error occurred", {{"error_code", common::AttributeValue(500)}});

    // Log with trace context
    auto span = tracer->StartSpan("LogOperation");
    {
        auto scope = context::WithCurrentSpan(span);

        // This log will be correlated with the span
        logger->Info("Log with trace context", {
            {"operation", common::AttributeValue("test")},
            {"span_name", common::AttributeValue("LogOperation")}
        });

        // Nested operation
        auto child_span = tracer->StartSpan("NestedOperation");
        {
            auto child_scope = context::WithCurrentSpan(child_span);
            logger->Info("Nested log with trace context");
        }
        child_span->End();
    }
    span->End();

    std::cout << "Logs emitted.\n";

    // Force flush and shutdown
    logger_provider->ForceFlush(std::chrono::seconds(5));
    logger_provider->Shutdown();
    tracer_provider->Shutdown();

    std::cout << "\nDone! Check your OpenTelemetry Collector for logs.\n";

    return 0;
}