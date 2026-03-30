// Example: Metrics
// This example demonstrates how to create and record metrics.

#include <iostream>
#include <thread>
#include <chrono>
#include <random>

#include "aisf_trace/api/metrics/meter_provider.h"
#include "aisf_trace/api/metrics/meter.h"
#include "aisf_trace/api/metrics/counter.h"
#include "aisf_trace/api/metrics/histogram.h"
#include "aisf_trace/api/metrics/up_down_counter.h"
#include "aisf_trace/sdk/metrics/meter_provider.h"
#include "aisf_trace/sdk/resource.h"

using namespace aisf_trace;

// Simulate a simple service with metrics
class MyService {
public:
    MyService(api::metrics::Meter& meter)
        : request_counter_(meter.CreateInt64Counter("requests_total",
            {"Total number of requests", "1"})),
          request_duration_(meter.CreateDoubleHistogram("request_duration_seconds",
            {"Request duration in seconds", "s"})),
          active_connections_(meter.CreateInt64UpDownCounter("active_connections",
            {"Number of active connections", "1"})) {}

    void HandleRequest() {
        // Increment request counter
        common::AttributeMap attrs;
        attrs["endpoint"] = common::AttributeValue("/api/v1/handle");
        request_counter_->Add(1, attrs);

        // Track active connections
        active_connections_->Add(1);

        // Simulate request processing time
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis(0.01, 0.5);
        double duration = dis(gen);

        std::this_thread::sleep_for(std::chrono::milliseconds(
            static_cast<int>(duration * 1000)));

        // Record duration
        common::AttributeMap attrs2;
        attrs2["endpoint"] = common::AttributeValue("/api/v1/handle");
        request_duration_->Record(duration, attrs2);

        // Decrement active connections
        active_connections_->Add(-1);
    }

private:
    nostd::shared_ptr<api::metrics::Counter<int64_t>> request_counter_;
    nostd::shared_ptr<api::metrics::Histogram<double>> request_duration_;
    nostd::shared_ptr<api::metrics::UpDownCounter<int64_t>> active_connections_;
};

int main() {
    std::cout << "AISF Trace - Metrics Example\n";
    std::cout << "============================\n\n";

    // Create meter provider
    sdk::metrics::MeterProviderOptions options;
    options.resource = sdk::Resource::CreateServiceResource("metrics-example", "1.0.0");

    auto provider = std::make_shared<sdk::metrics::MeterProviderImpl>(options);

    // Get a meter
    auto meter = provider->GetMeter("example-meter", "1.0.0");

    std::cout << "Creating metrics...\n";

    // Create custom metrics
    auto counter = meter->CreateInt64Counter("custom_counter",
        {"A simple counter", "1"});

    auto histogram = meter->CreateDoubleHistogram("custom_histogram",
        {"A histogram for value distribution", "ms"});

    auto updown_counter = meter->CreateInt64UpDownCounter("custom_updown",
        {"An up-down counter", "1"});

    // Create service with metrics
    MyService service(*meter);

    // Record some metrics
    for (int i = 0; i < 10; ++i) {
        std::cout << "Processing request " << (i + 1) << "...\n";

        // Custom metrics
        common::AttributeMap attrs3;
        attrs3["iteration"] = common::AttributeValue(std::to_string(i));
        counter->Add(i + 1, attrs3);
        common::AttributeMap attrs4;
        attrs4["type"] = common::AttributeValue("custom");
        histogram->Record(static_cast<double>(i * 100), attrs4);
        updown_counter->Add(i % 2 == 0 ? 1 : -1);

        // Service metrics
        service.HandleRequest();
    }

    std::cout << "\nMetrics recorded.\n";

    // Force flush and shutdown
    provider->ForceFlush(std::chrono::seconds(5));
    provider->Shutdown();

    std::cout << "\nDone! Check your OpenTelemetry Collector for metrics.\n";

    return 0;
}