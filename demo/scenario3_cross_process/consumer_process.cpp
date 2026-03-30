// Scenario 3: Cross Process Tracing Demo - Consumer Process
// Demonstrates W3C Trace Context propagation across processes

#include <iostream>
#include <chrono>
#include <thread>
#include <unistd.h>

#include "../common/tracer_init.h"
#include "../common/message_queue.h"
#include "aisf_trace/api/trace/span.h"
#include "aisf_trace/api/context.h"
#include "aisf_trace/propagation/http_trace_context.h"

using namespace aisf_trace;

int main(int argc, char* argv[]) {
    std::cout << "===============================================" << std::endl;
    std::cout << "Scenario 3: Cross Process Tracing - Consumer" << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << std::endl;
    std::cout << "This demo demonstrates:" << std::endl;
    std::cout << "- Receiving message from producer process" << std::endl;
    std::cout << "- Extracting trace context from message headers" << std::endl;
    std::cout << "- Creating span with SpanKind::kConsumer" << std::endl;
    std::cout << "- Span inherits trace_id from producer" << std::endl;
    std::cout << std::endl;

    // Initialize tracer for consumer
    auto provider = demo::CreateTracerProvider("consumer-service");
    auto tracer = demo::CreateTracer(provider, "consumer-tracer");

    // Create message queue (same name as producer, but don't clear existing messages)
    demo::MessageQueue queue("cross_process_queue", false);

    std::cout << "Waiting for message from producer..." << std::endl;
    std::cout << std::endl;

    // Wait for and receive message
    demo::Message msg = queue.Receive();

    std::cout << std::endl;
    std::cout << "Message received!" << std::endl;
    std::cout << "Body: " << msg.body << std::endl;
    std::cout << std::endl;

    // EXTRACT trace context from message headers
    std::cout << "[Consumer] Extracting trace context from headers..." << std::endl;

    if (msg.trace_headers.count("traceparent") > 0) {
        std::cout << "[Consumer] Received traceparent: " << msg.trace_headers["traceparent"] << std::endl;
    }

    // Extract the context - this creates a new context with the parent span info
    context::Context parent_ctx = propagation::ExtractHttpHeaders(
        context::Context::GetCurrent(), msg.trace_headers);

    std::cout << "[Consumer] Trace context extracted" << std::endl;
    std::cout << std::endl;

    // Get the extracted SpanContext from the context
    auto parent_span_ctx_ptr = parent_ctx.GetValue<api::trace::SpanContext>(context::Context::kSpanKey);

    // Create consumer span with SpanKind::kConsumer
    // This marks the span as consuming a message from another process
    api::trace::StartSpanOptions options;
    options.kind = api::trace::StartSpanOptions::SpanKind::kConsumer;

    // Set the parent context from the extracted SpanContext
    if (parent_span_ctx_ptr && parent_span_ctx_ptr->IsValid()) {
        std::cout << "[Consumer] Using extracted SpanContext as parent" << std::endl;
        std::cout << "[Consumer] Parent Trace ID: " << parent_span_ctx_ptr->GetTraceId().ToLowerBase16() << std::endl;
        std::cout << "[Consumer] Parent Span ID: " << parent_span_ctx_ptr->GetSpanId().ToLowerBase16() << std::endl;
        options.parent = *parent_span_ctx_ptr;
    }

    auto consume_span = tracer->StartSpan("consume-message", options);

    consume_span->SetAttribute("messaging.system", "file-queue");
    consume_span->SetAttribute("messaging.source", "cross_process_queue");
    consume_span->SetAttribute("messaging.operation", "receive");
    consume_span->SetAttribute("consumer.pid", getpid());
    consume_span->SetAttribute("message.body", msg.body);

    auto scope = context::WithCurrentSpan(consume_span);

    // Step 1: Deserialize the message
    auto deserialize_span = tracer->StartSpan("deserialize-message");
    auto deserialize_scope = context::WithCurrentSpan(deserialize_span);

    deserialize_span->SetAttribute("deserialization.format", "text");
    deserialize_span->SetAttribute("message.size", static_cast<int64_t>(msg.body.size()));

    std::cout << "[Consumer] Deserializing message..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(30));

    deserialize_span->SetStatus(api::trace::StatusCode::kOk);
    deserialize_span->End();
    std::cout << "[Consumer] Message deserialized" << std::endl;

    // Step 2: Process the message
    auto process_span = tracer->StartSpan("process-message");
    auto process_scope = context::WithCurrentSpan(process_span);

    process_span->SetAttribute("processing.type", "demo-processing");
    process_span->SetAttribute("processing.result", "success");

    std::cout << std::endl;
    std::cout << "[Consumer] Processing message..." << std::endl;

    // Simulate processing with progress events
    process_span->AddEvent("processing-start", {
        {"progress", common::AttributeValue(0)}
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    process_span->AddEvent("processing-progress", {
        {"progress", common::AttributeValue(50)}
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    process_span->AddEvent("processing-complete", {
        {"progress", common::AttributeValue(100)}
    });

    process_span->SetStatus(api::trace::StatusCode::kOk);
    process_span->End();
    std::cout << "[Consumer] Message processed" << std::endl;

    // End consumer span
    consume_span->SetStatus(api::trace::StatusCode::kOk);
    consume_span->End();

    std::cout << std::endl;
    std::cout << "Consumer process complete!" << std::endl;

    // Cleanup
    demo::CleanupTracerProvider(provider);

    std::cout << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << "Consumer Complete!" << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << std::endl;
    std::cout << "Check your OpenTelemetry Collector for traces." << std::endl;
    std::cout << "Producer and Consumer spans should share the same trace ID." << std::endl;
    std::cout << "Consumer span should link to Producer span." << std::endl;

    return 0;
}