// Scenario 2: Cross Thread Tracing Demo
// Demonstrates context propagation across threads

#include <iostream>
#include <chrono>
#include <thread>
#include <vector>
#include <mutex>

#include "../common/tracer_init.h"
#include "aisf_trace/api/trace/span.h"
#include "aisf_trace/api/context.h"

using namespace aisf_trace;

// Mutex for thread-safe console output
std::mutex console_mutex;

void SafePrint(const std::string& msg) {
    std::lock_guard<std::mutex> lock(console_mutex);
    std::cout << msg << std::endl;
}

void WorkerTask(api::trace::Tracer& tracer,
                context::Context parent_ctx,
                int worker_id,
                const std::string& task_name) {

    SafePrint("[Worker " + std::to_string(worker_id) + "] Starting task: " + task_name);

    // Create span - it will automatically use the parent context
    // because WithCurrentSpan sets the thread-local context
    auto span = tracer.StartSpan(task_name);

    // Set the parent context explicitly by making it current
    // First, extract the parent span from the captured context
    auto parent_span = parent_ctx.GetValue<api::trace::Span>(context::Context::kSpanKey);
    if (parent_span) {
        // Make parent span current in this thread's context
        auto parent_scope = context::WithCurrentSpan(parent_span);

        // Now create child span with parent context active
        span = tracer.StartSpan(task_name);
    }

    auto scope = context::WithCurrentSpan(span);

    span->SetAttribute("worker.id", worker_id);
    span->SetAttribute("worker.thread_id", std::hash<std::thread::id>{}(std::this_thread::get_id()));
    span->SetAttribute("task.type", "async");

    // Simulate work
    std::this_thread::sleep_for(std::chrono::milliseconds(50 + worker_id * 30));

    // Add progress event
    span->AddEvent("task-progress", {
        {"worker_id", common::AttributeValue(worker_id)},
        {"progress", common::AttributeValue(100)}
    });

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();

    SafePrint("[Worker " + std::to_string(worker_id) + "] Task complete: " + task_name);
}

void LoggerTask(api::trace::Tracer& tracer,
                context::Context parent_ctx,
                const std::string& log_message) {

    SafePrint("[Logger] Starting log write");

    // Set parent context and create child span
    auto parent_span = parent_ctx.GetValue<api::trace::Span>(context::Context::kSpanKey);
    if (parent_span) {
        auto parent_scope = context::WithCurrentSpan(parent_span);
    }

    auto span = tracer.StartSpan("log-write");
    auto scope = context::WithCurrentSpan(span);

    span->SetAttribute("log.level", "info");
    span->SetAttribute("log.message", log_message);
    span->SetAttribute("logger.thread_id", std::hash<std::thread::id>{}(std::this_thread::get_id()));

    // Simulate log write
    std::this_thread::sleep_for(std::chrono::milliseconds(20));

    span->AddEvent("log-written", {
        {"bytes_written", common::AttributeValue(static_cast<int64_t>(log_message.size()))}
    });

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();

    SafePrint("[Logger] Log write complete");
}

int main() {
    std::cout << "===============================================" << std::endl;
    std::cout << "Scenario 2: Cross Thread Tracing Demo" << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << std::endl;
    std::cout << "This demo demonstrates:" << std::endl;
    std::cout << "- Capturing context before spawning threads" << std::endl;
    std::cout << "- Passing context to worker threads" << std::endl;
    std::cout << "- Creating child spans with parent context" << std::endl;
    std::cout << "- All threads share the same trace ID" << std::endl;
    std::cout << std::endl;

    // Initialize tracer
    auto provider = demo::CreateTracerProvider("cross-thread-demo");
    auto tracer = demo::CreateTracer(provider, "demo-tracer");

    std::cout << "Starting main request..." << std::endl;
    std::cout << std::endl;

    // Create root span for main request
    auto main_span = tracer->StartSpan("main-request");
    main_span->SetAttribute("demo.scenario", "cross-thread");
    main_span->SetAttribute("demo.version", "1.0");
    main_span->SetAttribute("main.thread_id", std::hash<std::thread::id>{}(std::this_thread::get_id()));

    // Set as current span
    auto scope = context::WithCurrentSpan(main_span);

    std::cout << "=== Trace Structure ===" << std::endl;
    std::cout << "main-request (root, main thread)" << std::endl;
    std::cout << "  ├── async-task-1 (worker thread 1)" << std::endl;
    std::cout << "  ├── async-task-2 (worker thread 2)" << std::endl;
    std::cout << "  ├── async-task-3 (worker thread 3)" << std::endl;
    std::cout << "  └── log-write (logger thread)" << std::endl;
    std::cout << std::endl;

    // CAPTURE the current context before spawning threads
    // This is critical - we need to pass this context to each thread
    context::Context current_ctx = context::Context::GetCurrent();

    SafePrint("[Main] Captured current context for thread propagation");

    // Spawn worker threads with captured context
    std::vector<std::thread> workers;

    // Worker 1 - Data processing task
    workers.emplace_back([&tracer, current_ctx]() {
        WorkerTask(*tracer, current_ctx, 1, "async-task-1");
    });

    // Worker 2 - Network call task
    workers.emplace_back([&tracer, current_ctx]() {
        WorkerTask(*tracer, current_ctx, 2, "async-task-2");
    });

    // Worker 3 - Cache update task
    workers.emplace_back([&tracer, current_ctx]() {
        WorkerTask(*tracer, current_ctx, 3, "async-task-3");
    });

    // Logger thread
    std::thread logger_thread([&tracer, current_ctx]() {
        LoggerTask(*tracer, current_ctx, "Processing request with 3 workers");
    });

    // Wait for all workers to complete
    SafePrint("[Main] Waiting for workers to complete...");
    for (auto& worker : workers) {
        worker.join();
    }

    // Wait for logger
    logger_thread.join();

    SafePrint("[Main] All threads completed");

    // End main span AFTER all child threads have finished
    // This ensures proper span timing
    main_span->SetStatus(api::trace::StatusCode::kOk);
    main_span->End();

    std::cout << std::endl;
    std::cout << "Main request complete!" << std::endl;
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
    std::cout << "Worker spans should be children of main-request." << std::endl;
    std::cout << "Each span should have thread_id attribute." << std::endl;

    return 0;
}