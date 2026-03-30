// Scenario 4: Full System Demo - Order Service
// Simulates an order service that initiates a microservice transaction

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

// Simulate calling payment service
void CallPaymentService(api::trace::Tracer& tracer,
                        const std::string& order_id,
                        demo::MessageQueue& payment_queue) {

    // Create client span for calling payment service
    api::trace::StartSpanOptions options;
    options.kind = api::trace::StartSpanOptions::SpanKind::kClient;

    auto span = tracer.StartSpan("call-payment-service", options);
    span->SetAttribute("rpc.system", "message-queue");
    span->SetAttribute("rpc.service", "payment-service");
    span->SetAttribute("rpc.method", "process-payment");
    span->SetAttribute("order.id", order_id);

    auto scope = context::WithCurrentSpan(span);

    // Prepare payment request
    demo::Message payment_request;
    payment_request.body = "Payment request for order: " + order_id;

    // Inject trace context into request
    propagation::InjectHttpHeaders(context::Context::GetCurrent(), payment_request.trace_headers);

    std::cout << "[OrderService] Sending payment request..." << std::endl;
    std::cout << "[OrderService] traceparent: " << payment_request.trace_headers["traceparent"] << std::endl;

    payment_queue.Send(payment_request);

    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();

    std::cout << "[OrderService] Payment request sent" << std::endl;
}

// Simulate calling inventory service
void CallInventoryService(api::trace::Tracer& tracer,
                          const std::string& order_id,
                          demo::MessageQueue& inventory_queue) {

    // Create client span for calling inventory service
    api::trace::StartSpanOptions options;
    options.kind = api::trace::StartSpanOptions::SpanKind::kClient;

    auto span = tracer.StartSpan("call-inventory-service", options);
    span->SetAttribute("rpc.system", "message-queue");
    span->SetAttribute("rpc.service", "inventory-service");
    span->SetAttribute("rpc.method", "check-stock");
    span->SetAttribute("order.id", order_id);

    auto scope = context::WithCurrentSpan(span);

    // Prepare inventory request
    demo::Message inventory_request;
    inventory_request.body = "Inventory check for order: " + order_id;

    // Inject trace context into request
    propagation::InjectHttpHeaders(context::Context::GetCurrent(), inventory_request.trace_headers);

    std::cout << "[OrderService] Sending inventory request..." << std::endl;
    std::cout << "[OrderService] traceparent: " << inventory_request.trace_headers["traceparent"] << std::endl;

    inventory_queue.Send(inventory_request);

    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();

    std::cout << "[OrderService] Inventory request sent" << std::endl;
}

// Validate order
void ValidateOrder(api::trace::Tracer& tracer, const std::string& order_id) {
    auto span = tracer.StartSpan("validate-order");
    auto scope = context::WithCurrentSpan(span);

    span->SetAttribute("order.id", order_id);
    span->SetAttribute("validation.type", "business-rules");

    std::cout << "[OrderService] Validating order..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(30));

    span->AddEvent("validation-complete", {
        {"result", common::AttributeValue("valid")}
    });

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();

    std::cout << "[OrderService] Order validated" << std::endl;
}

int main(int argc, char* argv[]) {
    std::cout << "===============================================" << std::endl;
    std::cout << "Full System Demo - Order Service" << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << std::endl;
    std::cout << "This service simulates:" << std::endl;
    std::cout << "- Receiving order request" << std::endl;
    std::cout << "- Validating order" << std::endl;
    std::cout << "- Calling payment service" << std::endl;
    std::cout << "- Calling inventory service" << std::endl;
    std::cout << std::endl;

    // Initialize tracer for order service
    auto provider = demo::CreateTracerProvider("order-service");
    auto tracer = demo::CreateTracer(provider, "order-tracer");

    // Create message queues for calling other services
    demo::MessageQueue payment_queue("payment_queue");
    demo::MessageQueue inventory_queue("inventory_queue");

    std::cout << "=== Service Flow ===" << std::endl;
    std::cout << "Order Service -> Payment Service -> Inventory Service" << std::endl;
    std::cout << std::endl;

    // Generate order ID
    std::string order_id = "ORDER-" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count());

    std::cout << "Processing order: " << order_id << std::endl;
    std::cout << std::endl;

    // Create root span for order creation (Server span receiving request)
    api::trace::StartSpanOptions create_options;
    create_options.kind = api::trace::StartSpanOptions::SpanKind::kServer;

    auto create_span = tracer->StartSpan("create-order", create_options);
    create_span->SetAttribute("service.name", "order-service");
    create_span->SetAttribute("order.id", order_id);
    create_span->SetAttribute("http.method", "POST");
    create_span->SetAttribute("http.route", "/orders");
    create_span->SetAttribute("order.status", "created");

    auto scope = context::WithCurrentSpan(create_span);

    // Step 1: Validate order
    ValidateOrder(*tracer, order_id);

    // Step 2: Call payment service
    CallPaymentService(*tracer, order_id, payment_queue);

    // Step 3: Call inventory service
    CallInventoryService(*tracer, order_id, inventory_queue);

    // Complete order creation
    std::cout << std::endl;
    std::cout << "[OrderService] Order creation complete" << std::endl;

    create_span->AddEvent("order-created", {
        {"order_id", common::AttributeValue(order_id)},
        {"status", common::AttributeValue("pending-payment")}
    });

    create_span->SetStatus(api::trace::StatusCode::kOk);
    create_span->End();

    std::cout << std::endl;
    std::cout << "Order Service complete!" << std::endl;
    std::cout << std::endl;

    // Cleanup
    demo::CleanupTracerProvider(provider);

    std::cout << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << "Order Service Complete!" << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << std::endl;
    std::cout << "Next: Run payment_service and inventory_service" << std::endl;
    std::cout << "Or use run_full_system.sh to run all services" << std::endl;

    return 0;
}