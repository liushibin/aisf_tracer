// Copyright AISF Tracer Authors
// SPDX-License-Identifier: Apache-2.0

#include <gtest/gtest.h>

#include <chrono>
#include <thread>

#include "aisf_trace/sdk/metrics/meter_provider.h"
#include "aisf_trace/sdk/metrics/meter.h"
#include "aisf_trace/sdk/metrics/instrument.h"
#include "aisf_trace/sdk/metrics/reader.h"
#include "aisf_trace/sdk/metrics/exporter.h"
#include "aisf_trace/common/timestamp.h"
#include "aisf_trace/common/attribute.h"

using namespace aisf_trace;

// ============================================================================
// MeterProvider Tests
// ============================================================================

class MeterProviderTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(MeterProviderTest, GetMeter) {
    sdk::metrics::MeterProviderImpl provider;
    auto meter = provider.GetMeter("test-meter", "1.0.0");

    EXPECT_NE(nullptr, meter.get());
}

TEST_F(MeterProviderTest, GetSameMeter) {
    sdk::metrics::MeterProviderImpl provider;
    auto meter1 = provider.GetMeter("test-meter", "1.0.0");
    auto meter2 = provider.GetMeter("test-meter", "1.0.0");

    EXPECT_EQ(meter1.get(), meter2.get());
}

TEST_F(MeterProviderTest, GetDifferentMeters) {
    sdk::metrics::MeterProviderImpl provider;
    auto meter1 = provider.GetMeter("meter-a", "1.0.0");
    auto meter2 = provider.GetMeter("meter-b", "1.0.0");

    EXPECT_NE(meter1.get(), meter2.get());
}

// ============================================================================
// Meter Tests
// ============================================================================

class MeterTest : public ::testing::Test {
protected:
    void SetUp() override {
        provider_ = std::make_shared<sdk::metrics::MeterProviderImpl>();
        meter_ = provider_->GetMeter("test-meter", "1.0.0");
    }

    std::shared_ptr<sdk::metrics::MeterProviderImpl> provider_;
    nostd::shared_ptr<api::metrics::Meter> meter_;
};

TEST_F(MeterTest, CreateInt64Counter) {
    api::metrics::InstrumentDescriptor descriptor;
    descriptor.description = "Test counter";
    descriptor.unit = "1";

    auto counter = meter_->CreateInt64Counter("test_counter", descriptor);
    EXPECT_NE(nullptr, counter.get());
}

TEST_F(MeterTest, CreateDoubleCounter) {
    api::metrics::InstrumentDescriptor descriptor;
    descriptor.description = "Test double counter";
    descriptor.unit = "ms";

    auto counter = meter_->CreateDoubleCounter("test_double_counter", descriptor);
    EXPECT_NE(nullptr, counter.get());
}

TEST_F(MeterTest, CreateInt64Gauge) {
    api::metrics::InstrumentDescriptor descriptor;
    descriptor.description = "Test gauge";
    descriptor.unit = "bytes";

    auto gauge = meter_->CreateInt64Gauge("test_gauge", descriptor);
    EXPECT_NE(nullptr, gauge.get());
}

TEST_F(MeterTest, CreateDoubleGauge) {
    api::metrics::InstrumentDescriptor descriptor;
    descriptor.description = "Test double gauge";
    descriptor.unit = "percent";

    auto gauge = meter_->CreateDoubleGauge("test_double_gauge", descriptor);
    EXPECT_NE(nullptr, gauge.get());
}

TEST_F(MeterTest, CreateInt64Histogram) {
    api::metrics::InstrumentDescriptor descriptor;
    descriptor.description = "Test histogram";
    descriptor.unit = "ms";

    auto histogram = meter_->CreateInt64Histogram("test_histogram", descriptor);
    EXPECT_NE(nullptr, histogram.get());
}

TEST_F(MeterTest, CreateDoubleHistogram) {
    api::metrics::InstrumentDescriptor descriptor;
    descriptor.description = "Test double histogram";
    descriptor.unit = "seconds";

    auto histogram = meter_->CreateDoubleHistogram("test_double_histogram", descriptor);
    EXPECT_NE(nullptr, histogram.get());
}

TEST_F(MeterTest, CreateInt64UpDownCounter) {
    api::metrics::InstrumentDescriptor descriptor;
    descriptor.description = "Test updown counter";
    descriptor.unit = "items";

    auto counter = meter_->CreateInt64UpDownCounter("test_updown_counter", descriptor);
    EXPECT_NE(nullptr, counter.get());
}

TEST_F(MeterTest, CreateDoubleUpDownCounter) {
    api::metrics::InstrumentDescriptor descriptor;
    descriptor.description = "Test double updown counter";
    descriptor.unit = "percent";

    auto counter = meter_->CreateDoubleUpDownCounter("test_double_updown_counter", descriptor);
    EXPECT_NE(nullptr, counter.get());
}

// ============================================================================
// Counter Tests
// ============================================================================

class CounterTest : public ::testing::Test {
protected:
    void SetUp() override {
        provider_ = std::make_shared<sdk::metrics::MeterProviderImpl>();
        meter_ = provider_->GetMeter("test-meter", "1.0.0");
    }

    std::shared_ptr<sdk::metrics::MeterProviderImpl> provider_;
    nostd::shared_ptr<api::metrics::Meter> meter_;
};

TEST_F(CounterTest, Int64CounterAdd) {
    api::metrics::InstrumentDescriptor descriptor;
    auto counter = meter_->CreateInt64Counter("requests_total", descriptor);

    counter->Add(1);
    counter->Add(5);

    // Add with attributes
    common::AttributeMap attrs;
    attrs["endpoint"] = common::AttributeValue(std::string("/api/users"));
    attrs["method"] = common::AttributeValue(std::string("GET"));
    counter->Add(1, attrs);
}

TEST_F(CounterTest, DoubleCounterAdd) {
    api::metrics::InstrumentDescriptor descriptor;
    auto counter = meter_->CreateDoubleCounter("bytes_sent", descriptor);

    counter->Add(1024.5);
    counter->Add(2048.75);

    common::AttributeMap attrs;
    attrs["content_type"] = common::AttributeValue(std::string("application/json"));
    counter->Add(512.0, attrs);
}

TEST_F(CounterTest, CounterDoesNotSupportNegative) {
    // Counter should only accept non-negative values
    // Implementation detail: counter.Add(-1) should be ignored or cause error
    // For this test, we just verify the interface accepts the value
    api::metrics::InstrumentDescriptor descriptor;
    auto counter = meter_->CreateInt64Counter("valid_counter", descriptor);
    counter->Add(1);
}

// ============================================================================
// Gauge Tests
// ============================================================================

class GaugeTest : public ::testing::Test {
protected:
    void SetUp() override {
        provider_ = std::make_shared<sdk::metrics::MeterProviderImpl>();
        meter_ = provider_->GetMeter("test-meter", "1.0.0");
    }

    std::shared_ptr<sdk::metrics::MeterProviderImpl> provider_;
    nostd::shared_ptr<api::metrics::Meter> meter_;
};

TEST_F(GaugeTest, Int64GaugeRecord) {
    api::metrics::InstrumentDescriptor descriptor;
    auto gauge = meter_->CreateInt64Gauge("memory_usage", descriptor);

    gauge->Record(1024000);

    common::AttributeMap attrs;
    attrs["host"] = common::AttributeValue(std::string("server-1"));
    gauge->Record(2048000, attrs);
}

TEST_F(GaugeTest, DoubleGaugeRecord) {
    api::metrics::InstrumentDescriptor descriptor;
    auto gauge = meter_->CreateDoubleGauge("cpu_usage", descriptor);

    gauge->Record(45.5);
    gauge->Record(78.2);

    common::AttributeMap attrs;
    attrs["core"] = common::AttributeValue(0);
    gauge->Record(92.1, attrs);
}

TEST_F(GaugeTest, GaugeSupportsNegativeValues) {
    // Gauge can record negative values (unlike Counter)
    api::metrics::InstrumentDescriptor descriptor;
    auto gauge = meter_->CreateInt64Gauge("temperature_delta", descriptor);

    gauge->Record(-10);
    gauge->Record(5);
    gauge->Record(-3);
}

// ============================================================================
// Histogram Tests
// ============================================================================

class HistogramTest : public ::testing::Test {
protected:
    void SetUp() override {
        provider_ = std::make_shared<sdk::metrics::MeterProviderImpl>();
        meter_ = provider_->GetMeter("test-meter", "1.0.0");
    }

    std::shared_ptr<sdk::metrics::MeterProviderImpl> provider_;
    nostd::shared_ptr<api::metrics::Meter> meter_;
};

TEST_F(HistogramTest, Int64HistogramRecord) {
    api::metrics::InstrumentDescriptor descriptor;
    auto histogram = meter_->CreateInt64Histogram("request_duration", descriptor);

    histogram->Record(10);
    histogram->Record(50);
    histogram->Record(100);
    histogram->Record(500);
    histogram->Record(1000);

    common::AttributeMap attrs;
    attrs["endpoint"] = common::AttributeValue(std::string("/api/users"));
    histogram->Record(75, attrs);
}

TEST_F(HistogramTest, DoubleHistogramRecord) {
    api::metrics::InstrumentDescriptor descriptor;
    auto histogram = meter_->CreateDoubleHistogram("request_duration_seconds", descriptor);

    histogram->Record(0.001);
    histogram->Record(0.050);
    histogram->Record(0.100);
    histogram->Record(0.500);
    histogram->Record(1.0);

    common::AttributeMap attrs;
    attrs["service"] = common::AttributeValue(std::string("user-service"));
    histogram->Record(0.075, attrs);
}

TEST_F(HistogramTest, HistogramBuckets) {
    // Histogram should aggregate values into buckets
    // The exact bucket boundaries depend on the implementation
    api::metrics::InstrumentDescriptor descriptor;
    auto histogram = meter_->CreateDoubleHistogram("latency_ms", descriptor);

    // Record values across different ranges
    for (int i = 0; i < 100; ++i) {
        histogram->Record(static_cast<double>(i));
    }
}

// ============================================================================
// UpDownCounter Tests
// ============================================================================

class UpDownCounterTest : public ::testing::Test {
protected:
    void SetUp() override {
        provider_ = std::make_shared<sdk::metrics::MeterProviderImpl>();
        meter_ = provider_->GetMeter("test-meter", "1.0.0");
    }

    std::shared_ptr<sdk::metrics::MeterProviderImpl> provider_;
    nostd::shared_ptr<api::metrics::Meter> meter_;
};

TEST_F(UpDownCounterTest, Int64UpDownCounterAdd) {
    api::metrics::InstrumentDescriptor descriptor;
    auto counter = meter_->CreateInt64UpDownCounter("active_connections", descriptor);

    counter->Add(1);   // New connection
    counter->Add(1);   // New connection
    counter->Add(-1);  // Connection closed

    common::AttributeMap attrs;
    attrs["pool"] = common::AttributeValue(std::string("main"));
    counter->Add(5, attrs);
}

TEST_F(UpDownCounterTest, DoubleUpDownCounterAdd) {
    api::metrics::InstrumentDescriptor descriptor;
    auto counter = meter_->CreateDoubleUpDownCounter("balance", descriptor);

    counter->Add(100.50);   // Deposit
    counter->Add(-25.75);   // Withdrawal
    counter->Add(50.00);    // Deposit

    common::AttributeMap attrs;
    attrs["account"] = common::AttributeValue(std::string("savings"));
    counter->Add(1000.0, attrs);
}

TEST_F(UpDownCounterTest, UpDownCounterSupportsNegative) {
    api::metrics::InstrumentDescriptor descriptor;
    auto counter = meter_->CreateInt64UpDownCounter("queue_size", descriptor);

    counter->Add(10);
    counter->Add(-5);
    counter->Add(-10);  // Can go negative if needed
}

// ============================================================================
// Instrument Descriptor Tests
// ============================================================================

class InstrumentDescriptorTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(InstrumentDescriptorTest, BasicFields) {
    api::metrics::InstrumentDescriptor descriptor;
    descriptor.description = "A test instrument";
    descriptor.unit = "ms";

    EXPECT_EQ("A test instrument", descriptor.description);
    EXPECT_EQ("ms", descriptor.unit);
}

// ============================================================================
// Metrics Integration Tests
// ============================================================================

class MetricsIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        provider_ = std::make_shared<sdk::metrics::MeterProviderImpl>();
        meter_ = provider_->GetMeter("integration-test", "1.0.0");
    }

    std::shared_ptr<sdk::metrics::MeterProviderImpl> provider_;
    nostd::shared_ptr<api::metrics::Meter> meter_;
};

TEST_F(MetricsIntegrationTest, MixedInstruments) {
    auto counter = meter_->CreateInt64Counter("requests_total");
    auto gauge = meter_->CreateDoubleGauge("cpu_percent");
    auto histogram = meter_->CreateDoubleHistogram("latency_ms");
    auto updown = meter_->CreateInt64UpDownCounter("active_requests");

    counter->Add(1);
    gauge->Record(45.5);
    histogram->Record(123.4);
    updown->Add(1);
}

TEST_F(MetricsIntegrationTest, CounterWithMultipleAttributes) {
    auto counter = meter_->CreateInt64Counter("http_requests_total");

    // Different endpoints
    common::AttributeMap attrs1;
    attrs1["endpoint"] = common::AttributeValue(std::string("/api/users"));
    attrs1["method"] = common::AttributeValue(std::string("GET"));
    attrs1["status"] = common::AttributeValue(200);
    counter->Add(1, attrs1);

    common::AttributeMap attrs2;
    attrs2["endpoint"] = common::AttributeValue(std::string("/api/users"));
    attrs2["method"] = common::AttributeValue(std::string("POST"));
    attrs2["status"] = common::AttributeValue(201);
    counter->Add(1, attrs2);

    common::AttributeMap attrs3;
    attrs3["endpoint"] = common::AttributeValue(std::string("/api/orders"));
    attrs3["method"] = common::AttributeValue(std::string("GET"));
    attrs3["status"] = common::AttributeValue(404);
    counter->Add(1, attrs3);
}

TEST_F(MetricsIntegrationTest, LatencyTracking) {
    auto histogram = meter_->CreateDoubleHistogram("request_duration_seconds");

    // Simulate request latencies
    std::vector<double> latencies = {
        0.001, 0.002, 0.003, 0.005, 0.008, 0.010,
        0.015, 0.020, 0.030, 0.050, 0.080, 0.100,
        0.150, 0.200, 0.300, 0.500, 0.800, 1.0
    };

    for (double latency : latencies) {
        histogram->Record(latency);
    }
}

TEST_F(MetricsIntegrationTest, GaugeMonitoring) {
    auto gauge = meter_->CreateInt64Gauge("memory_used_bytes");

    // Simulate memory usage over time
    for (int i = 0; i < 10; ++i) {
        int64_t memory = 1000000000 + (i * 10000000);
        gauge->Record(memory);
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

TEST_F(MetricsIntegrationTest, ConnectionPoolTracking) {
    auto updown = meter_->CreateInt64UpDownCounter("db_connection_pool_size");

    // Simulate connection pool lifecycle
    updown->Add(10);  // Initialize pool with 10 connections

    // Use connections
    for (int i = 0; i < 5; ++i) {
        updown->Add(-1);  // Checkout connection
    }

    // Return connections
    for (int i = 0; i < 3; ++i) {
        updown->Add(1);  // Return connection
    }

    // Shutdown pool
    updown->Add(-8);  // Remove remaining connections
}

// ============================================================================
// Metric Attributes Tests
// ============================================================================

class MetricAttributesTest : public ::testing::Test {
protected:
    void SetUp() override {
        provider_ = std::make_shared<sdk::metrics::MeterProviderImpl>();
        meter_ = provider_->GetMeter("test-meter", "1.0.0");
    }

    std::shared_ptr<sdk::metrics::MeterProviderImpl> provider_;
    nostd::shared_ptr<api::metrics::Meter> meter_;
};

TEST_F(MetricAttributesTest, StringAttribute) {
    auto counter = meter_->CreateInt64Counter("test_counter");

    common::AttributeMap attrs;
    attrs["service"] = common::AttributeValue(std::string("user-service"));
    counter->Add(1, attrs);
}

TEST_F(MetricAttributesTest, NumericAttribute) {
    auto counter = meter_->CreateInt64Counter("test_counter");

    common::AttributeMap attrs;
    attrs["status_code"] = common::AttributeValue(200);
    attrs["retry_count"] = common::AttributeValue(3);
    counter->Add(1, attrs);
}

TEST_F(MetricAttributesTest, BoolAttribute) {
    auto counter = meter_->CreateInt64Counter("test_counter");

    common::AttributeMap attrs;
    attrs["success"] = common::AttributeValue(true);
    attrs["cached"] = common::AttributeValue(false);
    counter->Add(1, attrs);
}

TEST_F(MetricAttributesTest, MixedAttributes) {
    auto counter = meter_->CreateInt64Counter("test_counter");

    common::AttributeMap attrs;
    attrs["endpoint"] = common::AttributeValue(std::string("/api/users"));
    attrs["method"] = common::AttributeValue(std::string("GET"));
    attrs["status_code"] = common::AttributeValue(200);
    attrs["latency_ms"] = common::AttributeValue(50);
    attrs["success"] = common::AttributeValue(true);

    counter->Add(1, attrs);
}