#!/bin/bash

# Scenario 3: Cross Process Tracing Demo Run Script
# Runs both producer and consumer processes sequentially

set -e

echo "==============================================="
echo "Scenario 3: Cross Process Tracing Demo"
echo "==============================================="
echo ""
echo "This script runs the cross-process tracing demo."
echo ""

# Build directory
BUILD_DIR="${BUILD_DIR:-/opt/aisf_tracer/build}"

# Check if binaries exist
PRODUCER_BIN="${BUILD_DIR}/bin/producer_process"
CONSUMER_BIN="${BUILD_DIR}/bin/consumer_process"

if [ ! -f "$PRODUCER_BIN" ]; then
    echo "Error: producer_process binary not found at $PRODUCER_BIN"
    echo "Please build the demo first: cd build && cmake .. && make"
    exit 1
fi

if [ ! -f "$CONSUMER_BIN" ]; then
    echo "Error: consumer_process binary not found at $CONSUMER_BIN"
    echo "Please build the demo first: cd build && cmake .. && make"
    exit 1
fi

# Clear any existing messages in queue
rm -f /tmp/aisf_trace_demo_queues/cross_process_queue_*.msg

echo "Starting Producer Process..."
echo ""

# Run producer
"$PRODUCER_BIN"

echo ""
echo "Waiting 1 second before starting consumer..."
sleep 1

echo ""
echo "Starting Consumer Process..."
echo ""

# Run consumer
"$CONSUMER_BIN"

echo ""
echo "==============================================="
echo "Cross Process Demo Complete!"
echo "==============================================="
echo ""
echo "Check your OpenTelemetry Collector for traces."
echo "Both processes should appear in the same trace."