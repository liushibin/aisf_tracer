#!/bin/bash

# Scenario 4: Full System Demo Run Script
# Runs all three services (order, payment, inventory) in sequence

set -e

echo "==============================================="
echo "Full System Demo - Multi-Service Tracing"
echo "==============================================="
echo ""
echo "This script simulates a complete microservice flow:"
echo "Order Service -> Payment Service -> Inventory Service"
echo ""

# Build directory
BUILD_DIR="${BUILD_DIR:-/opt/aisf_tracer/build}"

# Check if binaries exist
ORDER_BIN="${BUILD_DIR}/bin/order_service"
PAYMENT_BIN="${BUILD_DIR}/bin/payment_service"
INVENTORY_BIN="${BUILD_DIR}/bin/inventory_service"

if [ ! -f "$ORDER_BIN" ]; then
    echo "Error: order_service binary not found at $ORDER_BIN"
    echo "Please build the demo first: cd build && cmake .. && make"
    exit 1
fi

if [ ! -f "$PAYMENT_BIN" ]; then
    echo "Error: payment_service binary not found at $PAYMENT_BIN"
    echo "Please build the demo first: cd build && cmake .. && make"
    exit 1
fi

if [ ! -f "$INVENTORY_BIN" ]; then
    echo "Error: inventory_service binary not found at $INVENTORY_BIN"
    echo "Please build the demo first: cd build && cmake .. && make"
    exit 1
fi

# Clear any existing messages in queues
rm -f /tmp/aisf_trace_demo_queues/payment_queue_*.msg
rm -f /tmp/aisf_trace_demo_queues/inventory_queue_*.msg

echo "=== Service Flow Visualization ==="
echo ""
echo "┌─────────────────┐"
echo "│  Order Service  │"
echo "│  (create-order) │"
echo "└────────┬────────┘"
echo "         │"
echo "         ▼"
echo "┌─────────────────┐"
echo "│ Payment Service │"
echo "│(process-payment)│"
echo "└────────┬────────┘"
echo "         │"
echo "         ▼"
echo "┌─────────────────┐"
echo "│Inventory Service│"
echo "│ (check-stock)   │"
echo "└─────────────────┘"
echo ""

echo "Starting Order Service..."
echo ""

# Run order service (creates trace, sends requests to other services)
"$ORDER_BIN"

echo ""
echo "Waiting 1 second before starting payment service..."
sleep 1

echo ""
echo "Starting Payment Service..."
echo ""

# Run payment service (receives request, processes payment)
"$PAYMENT_BIN"

echo ""
echo "Waiting 1 second before starting inventory service..."
sleep 1

echo ""
echo "Starting Inventory Service..."
echo ""

# Run inventory service (receives request, processes inventory)
"$INVENTORY_BIN"

echo ""
echo "==============================================="
echo "Full System Demo Complete!"
echo "==============================================="
echo ""
echo "Check your OpenTelemetry Collector for traces."
echo "All three services should appear in ONE unified trace!"
echo ""
echo "Expected trace structure:"
echo "  create-order (order-service)"
echo "    ├── validate-order"
echo "    ├── call-payment-service"
echo "    │     └── process-payment (payment-service)"
echo "    │           ├── charge-card"
echo "    │           └── confirm-payment"
echo "    └── call-inventory-service"
echo "          └── check-stock-request (inventory-service)"
echo "                ├── check-stock"
echo "                ├── reserve-items"
echo "                └── update-inventory"