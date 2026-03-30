// Example: Basic Tracing
// This example demonstrates how to create spans, add attributes, and export traces.

#include <iostream>
#include <thread>
#include <chrono>

#include "aisf_trace/api/trace/tracer_provider.h"
#include "aisf_trace/api/trace/tracer.h"
#include "aisf_trace/api/trace/span.h"
#include "aisf_trace/api/context.h"
#include "aisf_trace/sdk/trace/tracer_provider.h"
#include "aisf_trace/sdk/trace/batch_span_processor.h"
#include "aisf_trace/exporters/otlp/otlp_http_exporter.h"

using namespace aisf_trace;

// Create a simple traced function
void DoWork(api::trace::Tracer& tracer) {
    // Start a span
    auto span = tracer.StartSpan("DoWork");

    // Add attributes
    span->SetAttribute("work.type", "example");
    span->SetAttribute("work.count", 42);

    // Simulate work
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // Add an event
    span->AddEvent("work-progress", {{"progress", common::AttributeValue(50)}});

    // Simulate more work
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // Set status
    span->SetStatus(api::trace::StatusCode::kOk);

    // End the span
    span->End();
}

// Create a child span
void DoSubWork(api::trace::Tracer& tracer) {
    // Start a span - it will automatically be a child of the current span
    auto span = tracer.StartSpan("DoSubWork");

    // Set scope to make this the current span
    auto scope = context::WithCurrentSpan(span);

    span->SetAttribute("subwork.type", "child");

    // Simulate work
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    // Record an exception
    try {
        throw std::runtime_error("Test exception");
    } catch (const std::exception& e) {
        span->RecordException("std::runtime_error", e.what());
        span->SetStatus(api::trace::StatusCode::kError, "Test error");
    }

    span->End();
}

int main() {
    std::cout << "AISF Trace - Tracing Example\n";
    std::cout << "============================\n\n";

    // Create OTLP HTTP exporter
    exporter::otlp::OtlpHttpExporterOptions exporter_options;
    exporter_options.url = "http://localhost:4318/v1/traces";

    auto exporter = std::unique_ptr<exporter::otlp::OtlpHttpSpanExporter>(
        new exporter::otlp::OtlpHttpSpanExporter(exporter_options));

    // Create batch processor
    sdk::trace::BatchSpanProcessorOptions processor_options;
    processor_options.max_queue_size = 2048;
    processor_options.schedule_delay = std::chrono::milliseconds(5000);
    processor_options.max_export_batch_size = 512;

    auto processor = std::unique_ptr<sdk::trace::BatchSpanProcessor>(
        new sdk::trace::BatchSpanProcessor(std::move(exporter), processor_options));

    // Create tracer provider
    auto provider = std::make_shared<sdk::trace::TracerProviderImpl>(std::move(processor));

    // Get a tracer
    auto tracer = provider->GetTracer("example-tracer", "1.0.0");

    std::cout << "Creating spans...\n";

    // Create a parent span
    auto parent_span = tracer->StartSpan("ParentOperation");
    parent_span->SetAttribute("parent", true);

    // Set as current span
    {
        auto scope = context::WithCurrentSpan(parent_span);

        // Do work - this will create child spans
        DoWork(*tracer);
        DoSubWork(*tracer);
    }

    // End parent span
    parent_span->End();

    std::cout << "Spans created and exported.\n";

    // Force flush before exit
    provider->ForceFlush(std::chrono::seconds(5));
    provider->Shutdown();

    std::cout << "\nDone! Check your OpenTelemetry Collector for traces.\n";

    return 0;
}