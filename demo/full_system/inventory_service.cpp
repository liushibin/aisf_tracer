// Scenario 4: Full System Demo - Inventory Service
// Simulates an inventory service that checks and updates stock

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

// Check stock availability
void CheckStock(api::trace::Tracer& tracer, const std::string& inventory_id) {
    auto span = tracer.StartSpan("check-stock");
    auto scope = context::WithCurrentSpan(span);

    span->SetAttribute("inventory.id", inventory_id);
    span->SetAttribute("inventory.operation", "check");

    std::cout << "[InventoryService] Checking stock..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(60));

    span->AddEvent("stock-checked", {
        {"available", common::AttributeValue(true)},
        {"quantity", common::AttributeValue(static_cast<int64_t>(100))}
    });

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();

    std::cout << "[InventoryService] Stock checked - items available" << std::endl;
}

// Reserve items for order
void ReserveItems(api::trace::Tracer& tracer, const std::string& inventory_id) {
    auto span = tracer.StartSpan("reserve-items");
    auto scope = context::WithCurrentSpan(span);

    span->SetAttribute("inventory.id", inventory_id);
    span->SetAttribute("inventory.operation", "reserve");
    span->SetAttribute("reserve.quantity", static_cast<int64_t>(1));

    std::cout << "[InventoryService] Reserving items..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(40));

    span->AddEvent("items-reserved", {
        {"reservation_id", common::AttributeValue("RES-" + inventory_id)},
        {"status", common::AttributeValue("reserved")}
    });

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();

    std::cout << "[InventoryService] Items reserved" << std::endl;
}

// Update inventory after reservation
void UpdateInventory(api::trace::Tracer& tracer, const std::string& inventory_id) {
    auto span = tracer.StartSpan("update-inventory");
    auto scope = context::WithCurrentSpan(span);

    span->SetAttribute("inventory.id", inventory_id);
    span->SetAttribute("inventory.operation", "update");
    span->SetAttribute("update.type", "decrement");

    std::cout << "[InventoryService] Updating inventory..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(30));

    span->AddEvent("inventory-updated", {
        {"new_quantity", common::AttributeValue(static_cast<int64_t>(99))}
    });

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();

    std::cout << "[InventoryService] Inventory updated" << std::endl;
}

int main(int argc, char* argv[]) {
    std::cout << "===============================================" << std::endl;
    std::cout << "Full System Demo - Inventory Service" << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << std::endl;
    std::cout << "This service simulates:" << std::endl;
    std::cout << "- Receiving inventory request from order service" << std::endl;
    std::cout << "- Checking stock availability" << std::endl;
    std::cout << "- Reserving items" << std::endl;
    std::cout << "- Updating inventory count" << std::endl;
    std::cout << std::endl;

    // Initialize tracer for inventory service
    auto provider = demo::CreateTracerProvider("inventory-service");
    auto tracer = demo::CreateTracer(provider, "inventory-tracer");

    // Create message queue (same name as order service uses)
    demo::MessageQueue inventory_queue("inventory_queue");

    std::cout << "Waiting for inventory request from order service..." << std::endl;
    std::cout << std::endl;

    // Receive inventory request
    demo::Message request = inventory_queue.Receive();

    std::cout << std::endl;
    std::cout << "Inventory request received!" << std::endl;
    std::cout << "Request: " << request.body << std::endl;
    std::cout << std::endl;

    // Extract trace context from request
    if (request.trace_headers.count("traceparent") > 0) {
        std::cout << "[InventoryService] Received traceparent: " << request.trace_headers["traceparent"] << std::endl;
    }

    context::Context parent_ctx = propagation::ExtractHttpHeaders(
        context::Context::GetCurrent(), request.trace_headers);

    std::cout << "[InventoryService] Trace context extracted" << std::endl;
    std::cout << std::endl;

    // Generate inventory ID
    std::string inventory_id = "INV-" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count());

    // Create server span for receiving request
    api::trace::StartSpanOptions check_options;
    check_options.kind = api::trace::StartSpanOptions::SpanKind::kServer;

    auto check_span = tracer->StartSpan("check-stock-request", check_options);
    check_span->SetAttribute("service.name", "inventory-service");
    check_span->SetAttribute("inventory.id", inventory_id);
    check_span->SetAttribute("rpc.system", "message-queue");
    check_span->SetAttribute("rpc.service", "inventory-service");

    auto scope = context::WithCurrentSpan(check_span);

    // Step 1: Check stock
    CheckStock(*tracer, inventory_id);

    // Step 2: Reserve items
    ReserveItems(*tracer, inventory_id);

    // Step 3: Update inventory
    UpdateInventory(*tracer, inventory_id);

    std::cout << std::endl;
    std::cout << "[InventoryService] Inventory processing complete" << std::endl;

    check_span->SetStatus(api::trace::StatusCode::kOk);
    check_span->End();

    // Cleanup
    demo::CleanupTracerProvider(provider);

    std::cout << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << "Inventory Service Complete!" << std::endl;
    std::cout << "===============================================" << std::endl;

    return 0;
}