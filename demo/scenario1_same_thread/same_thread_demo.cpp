// Scenario 1: Same Thread Tracing Demo
// Demonstrates basic span hierarchy within a single thread

#include <iostream>
#include <chrono>
#include <thread>

#include "../common/tracer_init.h"
#include "aisf_trace/api/trace/span.h"
#include "aisf_trace/api/context.h"

using namespace aisf_trace;

void InitResources(api::trace::Tracer& tracer) {
    // This span automatically becomes a child of the current span
    auto span = tracer.StartSpan("init-resources");
    auto scope = context::WithCurrentSpan(span);

    span->SetAttribute("resource.type", "database");
    span->SetAttribute("resource.count", 5);

    std::cout << "[InitResources] Initializing resources..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();
    std::cout << "[InitResources] Resources initialized" << std::endl;
}

void ParseInput(api::trace::Tracer& tracer) {
    auto span = tracer.StartSpan("parse-input");
    auto scope = context::WithCurrentSpan(span);

    span->SetAttribute("input.format", "json");
    span->SetAttribute("input.size", 1024);

    std::cout << "[ParseInput] Parsing input data..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(30));

    span->AddEvent("parse-complete", {
        {"bytes_processed", common::AttributeValue(1024)},
        {"lines_count", common::AttributeValue(10)}
    });

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();
    std::cout << "[ParseInput] Input parsed" << std::endl;
}

void TransformData(api::trace::Tracer& tracer) {
    auto span = tracer.StartSpan("transform-data");
    auto scope = context::WithCurrentSpan(span);

    span->SetAttribute("transform.type", "normalize");
    span->SetAttribute("transform.algorithm", "standard");

    std::cout << "[TransformData] Transforming data..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(40));

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();
    std::cout << "[TransformData] Data transformed" << std::endl;
}

void ProcessData(api::trace::Tracer& tracer) {
    // Create parent span for data processing
    auto span = tracer.StartSpan("process-data");
    auto scope = context::WithCurrentSpan(span);

    span->SetAttribute("data.source", "user-input");
    span->SetAttribute("data.version", "1.0");

    std::cout << "[ProcessData] Starting data processing..." << std::endl;

    // Child spans - they automatically become children of process-data
    ParseInput(tracer);
    TransformData(tracer);

    std::cout << "[ProcessData] Data processing complete" << std::endl;
    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();
}

void Cleanup(api::trace::Tracer& tracer) {
    auto span = tracer.StartSpan("cleanup");
    auto scope = context::WithCurrentSpan(span);

    span->SetAttribute("cleanup.type", "graceful");

    std::cout << "[Cleanup] Cleaning up resources..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(20));

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();
    std::cout << "[Cleanup] Cleanup complete" << std::endl;
}

int main() {
    std::cout << "===============================================" << std::endl;
    std::cout << "Scenario 1: Same Thread Tracing Demo" << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << std::endl;
    std::cout << "This demo demonstrates:" << std::endl;
    std::cout << "- Creating a parent-child span hierarchy" << std::endl;
    std::cout << "- All spans in the same thread" << std::endl;
    std::cout << "- Automatic parent span detection" << std::endl;
    std::cout << std::endl;

    // Initialize tracer
    auto provider = demo::CreateTracerProvider("same-thread-demo");
    auto tracer = demo::CreateTracer(provider, "demo-tracer");

    std::cout << "Starting main operation..." << std::endl;
    std::cout << std::endl;

    // Create root span for main operation
    auto main_span = tracer->StartSpan("main-operation");
    main_span->SetAttribute("demo.scenario", "same-thread");
    main_span->SetAttribute("demo.version", "1.0");

    // Set as current span - all child operations will inherit this as parent
    auto scope = context::WithCurrentSpan(main_span);

    std::cout << "=== Trace Structure ===" << std::endl;
    std::cout << "main-operation (root)" << std::endl;
    std::cout << "  ├── init-resources" << std::endl;
    std::cout << "  ├── process-data" << std::endl;
    std::cout << "  │     ├── parse-input" << std::endl;
    std::cout << "  │     └── transform-data" << std::endl;
    std::cout << "  └── cleanup" << std::endl;
    std::cout << std::endl;

    // Execute operations - each creates child spans
    InitResources(*tracer);
    ProcessData(*tracer);
    Cleanup(*tracer);

    // End main span
    main_span->SetStatus(api::trace::StatusCode::kOk);
    main_span->End();

    std::cout << std::endl;
    std::cout << "Main operation complete!" << std::endl;
    std::cout << std::endl;

    // Cleanup tracer provider
    demo::CleanupTracerProvider(provider);

    std::cout << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << "Demo Complete!" << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << std::endl;
    std::cout << "Check your OpenTelemetry Collector for traces." << std::endl;
    std::cout << "All spans should share the same trace ID." << std::endl;
    std::cout << "Parent-child relationships should be visible." << std::endl;

    return 0;
}