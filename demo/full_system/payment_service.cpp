// Scenario 4: Full System Demo - Payment Service
// Simulates a payment service that processes payments

#include <iostream>
#include <chrono>
#include <thread>
#include <map>

#include "../common/tracer_init.h"
#include "../common/message_queue.h"
#include "aisf_trace/api/trace/span.h"
#include "aisf_trace/api/context.h"
#include "aisf_trace/propagation/http_trace_context.h"

using namespace aisf_trace;

// Charge the credit card
void ChargeCard(api::trace::Tracer& tracer, const std::string& payment_id) {
    auto span = tracer.StartSpan("charge-card");
    auto scope = context::WithCurrentSpan(span);

    span->SetAttribute("payment.id", payment_id);
    span->SetAttribute("payment.method", "credit-card");
    span->SetAttribute("payment.amount", 99.99);

    std::cout << "[PaymentService] Charging card..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(80));

    span->AddEvent("charge-complete", {
        {"transaction_id", common::AttributeValue("TXN-" + payment_id)},
        {"status", common::AttributeValue("approved")}
    });

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();

    std::cout << "[PaymentService] Card charged successfully" << std::endl;
}

// Confirm payment
void ConfirmPayment(api::trace::Tracer& tracer, const std::string& payment_id) {
    auto span = tracer.StartSpan("confirm-payment");
    auto scope = context::WithCurrentSpan(span);

    span->SetAttribute("payment.id", payment_id);
    span->SetAttribute("payment.status", "confirmed");

    std::cout << "[PaymentService] Confirming payment..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(30));

    span->AddEvent("payment-confirmed", {
        {"confirmation_code", common::AttributeValue("CONF-" + payment_id)}
    });

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();

    std::cout << "[PaymentService] Payment confirmed" << std::endl;
}

int main(int argc, char* argv[]) {
    std::cout << "===============================================" << std::endl;
    std::cout << "Full System Demo - Payment Service" << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << std::endl;
    std::cout << "This service simulates:" << std::endl;
    std::cout << "- Receiving payment request from order service" << std::endl;
    std::cout << "- Charging the card" << std::endl;
    std::cout << "- Confirming payment" << std::endl;
    std::cout << std::endl;

    // Initialize tracer for payment service
    auto provider = demo::CreateTracerProvider("payment-service");
    auto tracer = demo::CreateTracer(provider, "payment-tracer");

    // Create message queue (same name as order service uses)
    demo::MessageQueue payment_queue("payment_queue");

    std::cout << "Waiting for payment request from order service..." << std::endl;
    std::cout << std::endl;

    // Receive payment request
    demo::Message request = payment_queue.Receive();

    std::cout << std::endl;
    std::cout << "Payment request received!" << std::endl;
    std::cout << "Request: " << request.body << std::endl;
    std::cout << std::endl;

    // Extract trace context from request
    if (request.trace_headers.count("traceparent") > 0) {
        std::cout << "[PaymentService] Received traceparent: " << request.trace_headers["traceparent"] << std::endl;
    }

    context::Context parent_ctx = propagation::ExtractHttpHeaders(
        context::Context::GetCurrent(), request.trace_headers);

    std::cout << "[PaymentService] Trace context extracted" << std::endl;
    std::cout << std::endl;

    // Generate payment ID
    std::string payment_id = "PAY-" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count());

    // Create server span for receiving request
    api::trace::StartSpanOptions process_options;
    process_options.kind = api::trace::StartSpanOptions::SpanKind::kServer;

    auto process_span = tracer->StartSpan("process-payment", process_options);
    process_span->SetAttribute("service.name", "payment-service");
    process_span->SetAttribute("payment.id", payment_id);
    process_span->SetAttribute("rpc.system", "message-queue");
    process_span->SetAttribute("rpc.service", "payment-service");

    auto scope = context::WithCurrentSpan(process_span);

    // Step 1: Charge card
    ChargeCard(*tracer, payment_id);

    // Step 2: Confirm payment
    ConfirmPayment(*tracer, payment_id);

    std::cout << std::endl;
    std::cout << "[PaymentService] Payment processing complete" << std::endl;

    process_span->SetStatus(api::trace::StatusCode::kOk);
    process_span->End();

    // Cleanup
    demo::CleanupTracerProvider(provider);

    std::cout << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << "Payment Service Complete!" << std::endl;
    std::cout << "===============================================" << std::endl;

    return 0;
}