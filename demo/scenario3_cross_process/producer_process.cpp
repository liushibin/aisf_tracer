// Scenario 3: Cross Process Tracing Demo - Producer Process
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
    std::cout << "Scenario 3: Cross Process Tracing - Producer" << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << std::endl;
    std::cout << "This demo demonstrates:" << std::endl;
    std::cout << "- Creating a span with SpanKind::kProducer" << std::endl;
    std::cout << "- Injecting trace context into message headers" << std::endl;
    std::cout << "- Sending message to consumer process" << std::endl;
    std::cout << std::endl;

    // Initialize tracer for producer
    auto provider = demo::CreateTracerProvider("producer-service");
    auto tracer = demo::CreateTracer(provider, "producer-tracer");

    // Create message queue
    demo::MessageQueue queue("cross_process_queue");

    std::cout << "Starting message production..." << std::endl;
    std::cout << std::endl;

    // Create root span with SpanKind::kProducer
    // This marks the span as producing a message for another process
    api::trace::StartSpanOptions options;
    options.kind = api::trace::StartSpanOptions::SpanKind::kProducer;

    auto produce_span = tracer->StartSpan("produce-message", options);
    produce_span->SetAttribute("messaging.system", "file-queue");
    produce_span->SetAttribute("messaging.destination", "cross_process_queue");
    produce_span->SetAttribute("messaging.operation", "send");
    produce_span->SetAttribute("producer.pid", getpid());

    // Set as current span
    auto scope = context::WithCurrentSpan(produce_span);

    std::cout << "=== Trace Structure ===" << std::endl;
    std::cout << "Producer Process:" << std::endl;
    std::cout << "  produce-message (SpanKind::kProducer)" << std::endl;
    std::cout << "    ├── serialize-message" << std::endl;
    std::cout << "    └── send-message" << std::endl;
    std::cout << std::endl;
    std::cout << "Consumer Process:" << std::endl;
    std::cout << "  consume-message (SpanKind::kConsumer)" << std::endl;
    std::cout << "    ├── deserialize-message" << std::endl;
    std::cout << "    └── process-message" << std::endl;
    std::cout << std::endl;

    // Step 1: Serialize the message
    auto serialize_span = tracer->StartSpan("serialize-message");
    auto serialize_scope = context::WithCurrentSpan(serialize_span);

    serialize_span->SetAttribute("serialization.format", "text");
    serialize_span->SetAttribute("message.type", "demo-message");

    std::cout << "[Producer] Serializing message..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(30));

    serialize_span->SetStatus(api::trace::StatusCode::kOk);
    serialize_span->End();
    std::cout << "[Producer] Message serialized" << std::endl;

    // Step 2: Prepare message with trace context
    demo::Message msg;
    msg.body = "Hello from Producer Process! PID: " + std::to_string(getpid());

    // INJECT trace context into message headers
    // This creates the W3C traceparent header: 00-{trace_id}-{span_id}-{flags}
    std::cout << std::endl;
    std::cout << "[Producer] Injecting trace context into headers..." << std::endl;

    propagation::InjectHttpHeaders(context::Context::GetCurrent(), msg.trace_headers);

    std::cout << "[Producer] traceparent: " << msg.trace_headers["traceparent"] << std::endl;
    if (msg.trace_headers.count("tracestate") > 0) {
        std::cout << "[Producer] tracestate: " << msg.trace_headers["tracestate"] << std::endl;
    }

    // Step 3: Send message
    auto send_span = tracer->StartSpan("send-message");
    auto send_scope = context::WithCurrentSpan(send_span);

    send_span->SetAttribute("messaging.destination.name", "cross_process_queue");
    send_span->SetAttribute("messaging.message.size", static_cast<int64_t>(msg.body.size()));

    std::cout << std::endl;
    std::cout << "[Producer] Sending message to queue..." << std::endl;
    queue.Send(msg);
    std::this_thread::sleep_for(std::chrono::milliseconds(20));

    send_span->SetStatus(api::trace::StatusCode::kOk);
    send_span->End();
    std::cout << "[Producer] Message sent" << std::endl;

    // End producer span
    produce_span->SetStatus(api::trace::StatusCode::kOk);
    produce_span->End();

    std::cout << std::endl;
    std::cout << "Producer process complete!" << std::endl;
    std::cout << std::endl;
    std::cout << "Waiting for consumer process to receive..." << std::endl;
    std::cout << "(Run consumer_process in another terminal or use run_cross_process.sh)" << std::endl;

    // Cleanup
    demo::CleanupTracerProvider(provider);

    std::cout << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << "Producer Complete!" << std::endl;
    std::cout << "===============================================" << std::endl;

    return 0;
}