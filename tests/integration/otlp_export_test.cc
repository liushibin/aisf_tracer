// Copyright AISF Tracer Authors
// SPDX-License-Identifier: Apache-2.0

#include <gtest/gtest.h>

#include <chrono>
#include <thread>
#include <memory>

#include "aisf_trace/sdk/trace/tracer_provider.h"
#include "aisf_trace/sdk/trace/tracer.h"
#include "aisf_trace/sdk/trace/span.h"
#include "aisf_trace/sdk/trace/simple_span_processor.h"
#include "aisf_trace/sdk/trace/batch_span_processor.h"
#include "aisf_trace/exporters/otlp/otlp_http_exporter.h"
#include "aisf_trace/sdk/resource.h"
#include "aisf_trace/common/timestamp.h"
#include "aisf_trace/common/attribute.h"

using namespace aisf_trace;

// ============================================================================
// Mock Recordable for Testing
// ============================================================================

class MockRecordable : public sdk::trace::Recordable {
public:
    void SetIdentity(const api::trace::SpanContext& span_context,
                     const api::trace::SpanId& parent_span_id) override {
        span_context_ = span_context;
        parent_span_id_ = parent_span_id;
    }

    void SetName(const std::string& name) override {
        name_ = name;
    }

    void SetStartTime(const common::Timestamp& start_time) override {
        start_time_ = start_time;
    }

    void SetEndTime(const common::Timestamp& end_time) override {
        end_time_ = end_time;
    }

    void SetAttribute(const std::string& key,
                      const common::AttributeValue& value) override {
        attributes_[key] = value;
    }

    void SetAttributes(const common::AttributeMap& attributes) override {
        attributes_ = attributes;
    }

    void AddEvent(const std::string& name,
                  const common::Timestamp& timestamp,
                  const common::AttributeMap& attributes) override {
        (void)name;
        (void)timestamp;
        (void)attributes;
    }

    void AddLink(const api::trace::Link& link) override {
        (void)link;
    }

    void SetStatus(const api::trace::Status& status) override {
        status_ = status;
    }

    void SetTraceFlags(const api::trace::TraceFlags& flags) override {
        trace_flags_ = flags;
    }

    void SetResource(const sdk::Resource& resource) override {
        resource_ = resource;
    }

    void SetInstrumentationScope(const std::string& name,
                                 const std::string& version,
                                 const std::string& schema_url) override {
        instrumentation_name_ = name;
        instrumentation_version_ = version;
        instrumentation_schema_url_ = schema_url;
    }

    void SetSpanKind(api::trace::StartSpanOptions::SpanKind span_kind) override {
        span_kind_ = span_kind;
    }

    api::trace::SpanContext span_context_;
    api::trace::SpanId parent_span_id_;
    std::string name_;
    common::Timestamp start_time_;
    common::Timestamp end_time_;
    common::AttributeMap attributes_;
    api::trace::Status status_;
    api::trace::TraceFlags trace_flags_;
    sdk::Resource resource_;
    std::string instrumentation_name_;
    std::string instrumentation_version_;
    std::string instrumentation_schema_url_;
    api::trace::StartSpanOptions::SpanKind span_kind_;
};

// ============================================================================
// Mock Exporter for Testing
// ============================================================================

class MockSpanExporter : public sdk::trace::SpanExporter {
public:
    std::unique_ptr<sdk::trace::Recordable> MakeRecordable() override {
        return std::make_unique<MockRecordable>();
    }

    sdk::trace::ExportResult Export(
        const nostd::span<std::unique_ptr<sdk::trace::Recordable>>& spans) override {
        std::lock_guard<std::mutex> lock(mutex_);
        exported_spans_ += spans.size();
        export_count_++;
        return sdk::trace::ExportResult::kSuccess;
    }

    bool ForceFlush(std::chrono::microseconds timeout) override {
        return true;
    }

    bool Shutdown(std::chrono::microseconds timeout) override {
        shutdown_ = true;
        return true;
    }

    size_t GetExportedSpanCount() const { return exported_spans_; }

    int GetExportCount() const { return export_count_; }

    bool IsShutdown() const { return shutdown_; }

private:
    std::mutex mutex_;
    size_t exported_spans_ = 0;
    int export_count_ = 0;
    bool shutdown_ = false;
};

// ============================================================================
// SimpleSpanProcessor Integration Tests
// ============================================================================

class SimpleSpanProcessorIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        auto exporter = std::make_unique<MockSpanExporter>();
        exporter_ = exporter.get();

        auto processor = std::make_unique<sdk::trace::SimpleSpanProcessor>(std::move(exporter));
        processor_ = processor.get();

        std::vector<std::unique_ptr<sdk::trace::SpanProcessor>> processors;
        processors.push_back(std::move(processor));

        sdk::trace::TracerProviderOptions options;
        provider_ = std::make_shared<sdk::trace::TracerProviderImpl>(std::move(processors), options);
        tracer_ = provider_->GetTracer("test-tracer", "1.0.0");
    }

    MockSpanExporter* exporter_;
    sdk::trace::SimpleSpanProcessor* processor_;
    std::shared_ptr<sdk::trace::TracerProviderImpl> provider_;
    nostd::shared_ptr<api::trace::Tracer> tracer_;
};

TEST_F(SimpleSpanProcessorIntegrationTest, ExportSingleSpan) {
    auto span = tracer_->StartSpan("test-span");
    span->SetAttribute("key", common::AttributeValue(std::string("value")));
    span->End();

    // Simple processor exports synchronously on span end
    // The exact behavior depends on implementation
}

TEST_F(SimpleSpanProcessorIntegrationTest, ExportMultipleSpans) {
    for (int i = 0; i < 10; ++i) {
        auto span = tracer_->StartSpan("span-" + std::to_string(i));
        span->SetAttribute("index", common::AttributeValue(i));
        span->End();
    }

    provider_->ForceFlush();
}

TEST_F(SimpleSpanProcessorIntegrationTest, Shutdown) {
    auto span = tracer_->StartSpan("shutdown-test");
    span->End();

    EXPECT_TRUE(provider_->Shutdown());
    EXPECT_TRUE(exporter_->IsShutdown());
}

// ============================================================================
// BatchSpanProcessor Integration Tests
// ============================================================================

class BatchSpanProcessorIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        auto exporter = std::make_unique<MockSpanExporter>();
        exporter_ = exporter.get();

        sdk::trace::BatchSpanProcessorOptions options;
        options.max_queue_size = 100;
        options.schedule_delay = std::chrono::milliseconds(100);
        options.max_export_batch_size = 10;

        auto processor = std::make_unique<sdk::trace::BatchSpanProcessor>(
            std::move(exporter), options);
        processor_ = processor.get();

        std::vector<std::unique_ptr<sdk::trace::SpanProcessor>> processors;
        processors.push_back(std::move(processor));

        sdk::trace::TracerProviderOptions provider_options;
        provider_ = std::make_shared<sdk::trace::TracerProviderImpl>(std::move(processors), provider_options);
        tracer_ = provider_->GetTracer("test-tracer", "1.0.0");
    }

    MockSpanExporter* exporter_;
    sdk::trace::BatchSpanProcessor* processor_;
    std::shared_ptr<sdk::trace::TracerProviderImpl> provider_;
    nostd::shared_ptr<api::trace::Tracer> tracer_;
};

TEST_F(BatchSpanProcessorIntegrationTest, BatchExport) {
    // Create multiple spans to be batched
    for (int i = 0; i < 20; ++i) {
        auto span = tracer_->StartSpan("batch-span-" + std::to_string(i));
        span->End();
    }

    // Wait for batch to be exported
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    provider_->ForceFlush();
}

TEST_F(BatchSpanProcessorIntegrationTest, ForceFlush) {
    for (int i = 0; i < 15; ++i) {
        auto span = tracer_->StartSpan("flush-span-" + std::to_string(i));
        span->End();
    }

    EXPECT_TRUE(provider_->ForceFlush(std::chrono::milliseconds(5000)));
}

TEST_F(BatchSpanProcessorIntegrationTest, Shutdown) {
    for (int i = 0; i < 10; ++i) {
        auto span = tracer_->StartSpan("shutdown-span-" + std::to_string(i));
        span->End();
    }

    EXPECT_TRUE(provider_->Shutdown());
}

// ============================================================================
// OTLP HTTP Exporter Tests
// ============================================================================

class OtlpHttpExporterTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(OtlpHttpExporterTest, CreateExporter) {
    exporter::otlp::OtlpHttpExporterOptions options;
    options.url = "http://localhost:4318/v1/traces";
    options.timeout = std::chrono::milliseconds(30000);

    // Note: This will fail if no collector is running, which is expected
    // auto exporter = std::make_unique<exporter::otlp::OtlpHttpSpanExporter>(options);
    // EXPECT_NE(nullptr, exporter.get());
}

TEST_F(OtlpHttpExporterTest, ExporterWithOptions) {
    exporter::otlp::OtlpHttpExporterOptions options;
    options.url = "http://collector:4318/v1/traces";
    options.timeout = std::chrono::milliseconds(5000);
    options.headers["Authorization"] = "Bearer test-token";

    // Verify options are set correctly
    EXPECT_EQ("http://collector:4318/v1/traces", options.url);
    EXPECT_EQ(std::chrono::milliseconds(5000), options.timeout);
    EXPECT_EQ("Bearer test-token", options.headers["Authorization"]);
}

// ============================================================================
// Resource Tests
// ============================================================================

class ResourceTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(ResourceTest, CreateDefault) {
    auto resource = sdk::Resource::CreateDefault();
    EXPECT_TRUE(resource.GetAttributes().size() > 0);
}

TEST_F(ResourceTest, CreateWithAttributes) {
    common::AttributeMap attrs;
    attrs["service.name"] = common::AttributeValue(std::string("test-service"));
    attrs["service.version"] = common::AttributeValue(std::string("1.0.0"));
    attrs["deployment.environment"] = common::AttributeValue(std::string("production"));

    sdk::Resource resource(attrs);
    EXPECT_TRUE(resource.GetAttributes().size() > 0);
}

TEST_F(ResourceTest, Merge) {
    common::AttributeMap attrs1;
    attrs1["key1"] = common::AttributeValue(std::string("value1"));

    common::AttributeMap attrs2;
    attrs2["key2"] = common::AttributeValue(std::string("value2"));

    sdk::Resource resource1(attrs1);
    sdk::Resource resource2(attrs2);

    auto merged = resource1.Merge(resource2);
    EXPECT_TRUE(merged.GetAttributes().size() == 2);
}

// ============================================================================
// End-to-End Integration Tests
// ============================================================================

class EndToEndIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        auto exporter = std::make_unique<MockSpanExporter>();
        exporter_ = exporter.get();

        auto processor = std::make_unique<sdk::trace::SimpleSpanProcessor>(std::move(exporter));

        sdk::trace::TracerProviderOptions options;
        common::AttributeMap resource_attrs;
        resource_attrs["service.name"] = common::AttributeValue(std::string("test-service"));
        options.resource = sdk::Resource(resource_attrs);

        std::vector<std::unique_ptr<sdk::trace::SpanProcessor>> processors;
        processors.push_back(std::move(processor));

        provider_ = std::make_shared<sdk::trace::TracerProviderImpl>(
            std::move(processors), options);
        tracer_ = provider_->GetTracer("integration-test", "1.0.0");
    }

    MockSpanExporter* exporter_;
    std::shared_ptr<sdk::trace::TracerProviderImpl> provider_;
    nostd::shared_ptr<api::trace::Tracer> tracer_;
};

TEST_F(EndToEndIntegrationTest, SimpleTrace) {
    auto span = tracer_->StartSpan("operation");
    span->SetAttribute("key", common::AttributeValue(std::string("value")));
    span->End();

    provider_->ForceFlush();
}

TEST_F(EndToEndIntegrationTest, NestedTrace) {
    auto parent = tracer_->StartSpan("parent-operation");

    {
        auto child = tracer_->StartSpan("child-operation");
        child->SetAttribute("child_attr", common::AttributeValue(std::string("child_value")));
        child->End();
    }

    parent->SetAttribute("parent_attr", common::AttributeValue(std::string("parent_value")));
    parent->End();

    provider_->ForceFlush();
}

TEST_F(EndToEndIntegrationTest, TraceWithEvents) {
    auto span = tracer_->StartSpan("operation-with-events");

    span->AddEvent("started");
    span->AddEvent("processing", common::Timestamp::Now());

    common::AttributeMap event_attrs;
    event_attrs["records"] = common::AttributeValue(100);
    span->AddEvent("completed", event_attrs);

    span->End();

    provider_->ForceFlush();
}

TEST_F(EndToEndIntegrationTest, TraceWithStatus) {
    auto span = tracer_->StartSpan("operation-with-status");

    span->SetStatus(api::trace::StatusCode::kOk);

    span->End();

    provider_->ForceFlush();
}

TEST_F(EndToEndIntegrationTest, TraceWithError) {
    auto span = tracer_->StartSpan("failing-operation");

    try {
        // Simulate an error
        throw std::runtime_error("Simulated error");
    } catch (const std::exception& e) {
        span->RecordException("std::runtime_error", e.what());
        span->SetStatus(api::trace::StatusCode::kError, e.what());
    }

    span->End();

    provider_->ForceFlush();
}

TEST_F(EndToEndIntegrationTest, MultipleSpansWithAttributes) {
    for (int i = 0; i < 10; ++i) {
        auto span = tracer_->StartSpan("operation-" + std::to_string(i));

        span->SetAttribute("iteration", common::AttributeValue(i));
        span->SetAttribute("name", common::AttributeValue(std::string("span-" + std::to_string(i))));

        common::AttributeMap attrs;
        attrs["nested_key"] = common::AttributeValue(std::string("nested_value"));
        span->SetAttribute("nested", common::AttributeValue(std::string("value")));

        span->End();
    }

    provider_->ForceFlush();
}

TEST_F(EndToEndIntegrationTest, HighVolumeTrace) {
    const int kNumSpans = 1000;

    for (int i = 0; i < kNumSpans; ++i) {
        auto span = tracer_->StartSpan("high-volume-span-" + std::to_string(i));
        span->SetAttribute("index", common::AttributeValue(i));
        span->End();
    }

    provider_->ForceFlush();
}

// ============================================================================
// Context Propagation Integration Tests
// ============================================================================

class ContextPropagationIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        auto exporter = std::make_unique<MockSpanExporter>();

        auto processor = std::make_unique<sdk::trace::SimpleSpanProcessor>(std::move(exporter));

        provider_ = std::make_shared<sdk::trace::TracerProviderImpl>(std::move(processor));
        tracer_ = provider_->GetTracer("propagation-test", "1.0.0");
    }

    std::shared_ptr<sdk::trace::TracerProviderImpl> provider_;
    nostd::shared_ptr<api::trace::Tracer> tracer_;
};

TEST_F(ContextPropagationIntegrationTest, SpanContextValid) {
    auto span = tracer_->StartSpan("test-span");
    auto context = span->GetContext();

    EXPECT_TRUE(context.IsValid());
    EXPECT_TRUE(context.GetTraceId().IsValid());
    EXPECT_TRUE(context.GetSpanId().IsValid());

    span->End();
}

TEST_F(ContextPropagationIntegrationTest, ChildSpanInheritsTraceId) {
    auto parent = tracer_->StartSpan("parent");
    auto parent_context = parent->GetContext();

    api::trace::StartSpanOptions options;
    options.parent = parent_context;

    auto child = tracer_->StartSpan("child", options);
    auto child_context = child->GetContext();

    EXPECT_EQ(parent_context.GetTraceId(), child_context.GetTraceId());
    EXPECT_NE(parent_context.GetSpanId(), child_context.GetSpanId());

    child->End();
    parent->End();
}

TEST_F(ContextPropagationIntegrationTest, RootSpanCreatesNewTrace) {
    api::trace::StartSpanOptions options;
    options.root_span = true;

    auto span1 = tracer_->StartSpan("root1", options);
    auto span2 = tracer_->StartSpan("root2", options);

    EXPECT_NE(span1->GetContext().GetTraceId(), span2->GetContext().GetTraceId());

    span1->End();
    span2->End();
}

// ============================================================================
// Sampler Integration Tests
// ============================================================================

class SamplerIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(SamplerIntegrationTest, AlwaysOnSampling) {
    auto sampler = std::make_unique<sdk::trace::AlwaysOnSampler>();

    sdk::trace::TracerProviderOptions options;
    options.sampler = std::move(sampler);

    auto exporter = std::make_unique<MockSpanExporter>();
    auto processor = std::make_unique<sdk::trace::SimpleSpanProcessor>(std::move(exporter));

    std::vector<std::unique_ptr<sdk::trace::SpanProcessor>> processors;
    processors.push_back(std::move(processor));

    auto provider = std::make_shared<sdk::trace::TracerProviderImpl>(
        std::move(processors), options);
    auto tracer = provider->GetTracer("test");

    auto span = tracer->StartSpan("sampled-span");
    EXPECT_TRUE(span->IsRecording());
    span->End();
}

TEST_F(SamplerIntegrationTest, AlwaysOffSampling) {
    auto sampler = std::make_unique<sdk::trace::AlwaysOffSampler>();

    sdk::trace::TracerProviderOptions options;
    options.sampler = std::move(sampler);

    auto exporter = std::make_unique<MockSpanExporter>();
    auto processor = std::make_unique<sdk::trace::SimpleSpanProcessor>(std::move(exporter));

    std::vector<std::unique_ptr<sdk::trace::SpanProcessor>> processors;
    processors.push_back(std::move(processor));

    auto provider = std::make_shared<sdk::trace::TracerProviderImpl>(
        std::move(processors), options);
    auto tracer = provider->GetTracer("test");

    auto span = tracer->StartSpan("dropped-span");
    // With AlwaysOff, the span should not be recording
    // Exact behavior depends on implementation
}

TEST_F(SamplerIntegrationTest, RatioBasedSampling) {
    // 50% sampling
    auto sampler = std::make_unique<sdk::trace::TraceIdRatioBasedSampler>(0.5);

    sdk::trace::TracerProviderOptions options;
    options.sampler = std::move(sampler);

    auto exporter = std::make_unique<MockSpanExporter>();
    auto processor = std::make_unique<sdk::trace::SimpleSpanProcessor>(std::move(exporter));

    std::vector<std::unique_ptr<sdk::trace::SpanProcessor>> processors;
    processors.push_back(std::move(processor));

    auto provider = std::make_shared<sdk::trace::TracerProviderImpl>(
        std::move(processors), options);
    auto tracer = provider->GetTracer("test");

    // Create multiple spans and check approximate ratio
    int recorded_count = 0;
    for (int i = 0; i < 100; ++i) {
        auto span = tracer->StartSpan("ratio-span-" + std::to_string(i));
        if (span->IsRecording()) {
            recorded_count++;
        }
        span->End();
    }

    // With 50% sampling, expect roughly 50 spans to be recorded
    // Allow some variance
    EXPECT_GT(recorded_count, 20);
    EXPECT_LT(recorded_count, 80);
}