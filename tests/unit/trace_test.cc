// Copyright AISF Tracer Authors
// SPDX-License-Identifier: Apache-2.0

#include <gtest/gtest.h>

#include <chrono>
#include <thread>

#include "aisf_trace/api/trace/trace_id.h"
#include "aisf_trace/api/trace/span_id.h"
#include "aisf_trace/api/trace/trace_flags.h"
#include "aisf_trace/api/trace/trace_state.h"
#include "aisf_trace/api/trace/span_context.h"
#include "aisf_trace/api/trace/status_code.h"
#include "aisf_trace/sdk/trace/span.h"
#include "aisf_trace/sdk/trace/tracer.h"
#include "aisf_trace/sdk/trace/tracer_provider.h"
#include "aisf_trace/sdk/trace/simple_span_processor.h"
#include "aisf_trace/sdk/trace/batch_span_processor.h"
#include "aisf_trace/sdk/trace/sampler.h"
#include "aisf_trace/common/timestamp.h"
#include "aisf_trace/common/attribute.h"

using namespace aisf_trace;

// ============================================================================
// TraceId Tests
// ============================================================================

class TraceIdTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(TraceIdTest, DefaultConstructorCreatesInvalidId) {
    api::trace::TraceId id;
    EXPECT_FALSE(id.IsValid());
    EXPECT_TRUE(id.IsInvalid());
}

TEST_F(TraceIdTest, ConstructFromByteArray) {
    uint8_t bytes[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
    api::trace::TraceId id(bytes);
    EXPECT_TRUE(id.IsValid());
}

TEST_F(TraceIdTest, ConstructFromNullptr) {
    api::trace::TraceId id(nullptr);
    EXPECT_FALSE(id.IsValid());
}

TEST_F(TraceIdTest, ConstructFromUint64Pair) {
    api::trace::TraceId id(0x0102030405060708ULL, 0x090A0B0C0D0E0F10ULL);
    EXPECT_TRUE(id.IsValid());

    EXPECT_EQ(0x0102030405060708ULL, id.Upper());
    EXPECT_EQ(0x090A0B0C0D0E0F10ULL, id.Lower());
}

TEST_F(TraceIdTest, CopyConstructor) {
    api::trace::TraceId id1(0x123456789ABCDEF0ULL, 0xFEDCBA9876543210ULL);
    api::trace::TraceId id2(id1);
    EXPECT_EQ(id1, id2);
}

TEST_F(TraceIdTest, AssignmentOperator) {
    api::trace::TraceId id1(0x123456789ABCDEF0ULL, 0xFEDCBA9876543210ULL);
    api::trace::TraceId id2;
    id2 = id1;
    EXPECT_EQ(id1, id2);
}

TEST_F(TraceIdTest, ToLowerBase16) {
    uint8_t bytes[16] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef,
                          0xfe, 0xdc, 0xba, 0x98, 0x76, 0x54, 0x32, 0x10};
    api::trace::TraceId id(bytes);
    std::string hex = id.ToLowerBase16();
    EXPECT_EQ("0123456789abcdeffedcba9876543210", hex);
    EXPECT_EQ(32u, hex.length());
}

TEST_F(TraceIdTest, FromHex) {
    std::string hex = "0123456789abcdeffedcba9876543210";
    api::trace::TraceId id = api::trace::TraceId::FromHex(hex);

    uint8_t expected[16] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef,
                             0xfe, 0xdc, 0xba, 0x98, 0x76, 0x54, 0x32, 0x10};

    for (size_t i = 0; i < 16; ++i) {
        EXPECT_EQ(expected[i], id.Data()[i]);
    }
}

TEST_F(TraceIdTest, GenerateRandom) {
    api::trace::TraceId id1 = api::trace::TraceId::GenerateRandom();
    api::trace::TraceId id2 = api::trace::TraceId::GenerateRandom();

    EXPECT_TRUE(id1.IsValid());
    EXPECT_TRUE(id2.IsValid());
    EXPECT_NE(id1, id2);  // Very unlikely to be equal
}

TEST_F(TraceIdTest, ComparisonOperators) {
    api::trace::TraceId id1(1, 1);
    api::trace::TraceId id2(1, 1);
    api::trace::TraceId id3(2, 1);

    EXPECT_TRUE(id1 == id2);
    EXPECT_FALSE(id1 == id3);
    EXPECT_TRUE(id1 != id3);
    EXPECT_TRUE(id1 < id3);
    EXPECT_TRUE(id1 <= id2);
    EXPECT_TRUE(id3 > id1);
    EXPECT_TRUE(id1 >= id2);
}

// ============================================================================
// SpanId Tests
// ============================================================================

class SpanIdTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(SpanIdTest, DefaultConstructorCreatesInvalidId) {
    api::trace::SpanId id;
    EXPECT_FALSE(id.IsValid());
    EXPECT_TRUE(id.IsInvalid());
}

TEST_F(SpanIdTest, ConstructFromByteArray) {
    uint8_t bytes[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    api::trace::SpanId id(bytes);
    EXPECT_TRUE(id.IsValid());
}

TEST_F(SpanIdTest, ConstructFromUint64) {
    api::trace::SpanId id(0x0102030405060708ULL);
    EXPECT_TRUE(id.IsValid());
    EXPECT_EQ(0x0102030405060708ULL, id.Value());
}

TEST_F(SpanIdTest, ToLowerBase16) {
    uint8_t bytes[8] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef};
    api::trace::SpanId id(bytes);
    std::string hex = id.ToLowerBase16();
    EXPECT_EQ("0123456789abcdef", hex);
    EXPECT_EQ(16u, hex.length());
}

TEST_F(SpanIdTest, FromHex) {
    std::string hex = "0123456789abcdef";
    api::trace::SpanId id = api::trace::SpanId::FromHex(hex);
    EXPECT_TRUE(id.IsValid());
    EXPECT_EQ(0x0123456789abcdefULL, id.Value());
}

TEST_F(SpanIdTest, GenerateRandom) {
    api::trace::SpanId id1 = api::trace::SpanId::GenerateRandom();
    api::trace::SpanId id2 = api::trace::SpanId::GenerateRandom();

    EXPECT_TRUE(id1.IsValid());
    EXPECT_TRUE(id2.IsValid());
    EXPECT_NE(id1, id2);
}

TEST_F(SpanIdTest, ComparisonOperators) {
    api::trace::SpanId id1(1);
    api::trace::SpanId id2(1);
    api::trace::SpanId id3(2);

    EXPECT_TRUE(id1 == id2);
    EXPECT_FALSE(id1 == id3);
    EXPECT_TRUE(id1 != id3);
    EXPECT_TRUE(id1 < id3);
    EXPECT_TRUE(id1 <= id2);
    EXPECT_TRUE(id3 > id1);
    EXPECT_TRUE(id1 >= id2);
}

// ============================================================================
// TraceFlags Tests
// ============================================================================

class TraceFlagsTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(TraceFlagsTest, DefaultConstructor) {
    api::trace::TraceFlags flags;
    EXPECT_EQ(0u, flags.Value());
    EXPECT_FALSE(flags.IsSampled());
}

TEST_F(TraceFlagsTest, ConstructFromByte) {
    api::trace::TraceFlags flags(0x01);
    EXPECT_TRUE(flags.IsSampled());
    EXPECT_EQ(0x01u, flags.Value());
}

TEST_F(TraceFlagsTest, WithSampled) {
    api::trace::TraceFlags flags;
    EXPECT_FALSE(flags.IsSampled());

    api::trace::TraceFlags sampled = flags.WithSampled(true);
    EXPECT_TRUE(sampled.IsSampled());

    api::trace::TraceFlags not_sampled = sampled.WithSampled(false);
    EXPECT_FALSE(not_sampled.IsSampled());
}

TEST_F(TraceFlagsTest, ToLowerBase16) {
    api::trace::TraceFlags flags(0x01);
    EXPECT_EQ("01", flags.ToLowerBase16());

    api::trace::TraceFlags flags2(0xff);
    EXPECT_EQ("ff", flags2.ToLowerBase16());
}

TEST_F(TraceFlagsTest, FromHex) {
    api::trace::TraceFlags flags = api::trace::TraceFlags::FromHex("01");
    EXPECT_TRUE(flags.IsSampled());
    EXPECT_EQ(0x01u, flags.Value());
}

TEST_F(TraceFlagsTest, ComparisonOperators) {
    api::trace::TraceFlags f1(0x01);
    api::trace::TraceFlags f2(0x01);
    api::trace::TraceFlags f3(0x02);

    EXPECT_TRUE(f1 == f2);
    EXPECT_FALSE(f1 == f3);
    EXPECT_TRUE(f1 != f3);
    EXPECT_TRUE(f1 < f3);
}

// ============================================================================
// SpanContext Tests
// ============================================================================

class SpanContextTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(SpanContextTest, DefaultConstructorCreatesInvalid) {
    api::trace::SpanContext ctx;
    EXPECT_FALSE(ctx.IsValid());
}

TEST_F(SpanContextTest, ConstructWithTraceAndSpanId) {
    api::trace::TraceId trace_id(1, 1);
    api::trace::SpanId span_id(1);
    api::trace::TraceFlags flags(0x01);

    api::trace::SpanContext ctx(trace_id, span_id, flags);

    EXPECT_TRUE(ctx.IsValid());
    EXPECT_EQ(trace_id, ctx.GetTraceId());
    EXPECT_EQ(span_id, ctx.GetSpanId());
    EXPECT_TRUE(ctx.IsSampled());
}

TEST_F(SpanContextTest, IsRemote) {
    api::trace::TraceId trace_id(1, 1);
    api::trace::SpanId span_id(1);
    api::trace::TraceFlags flags;

    api::trace::SpanContext local_ctx(trace_id, span_id, flags, false);
    EXPECT_FALSE(local_ctx.IsRemote());

    api::trace::SpanContext remote_ctx(trace_id, span_id, flags, true);
    EXPECT_TRUE(remote_ctx.IsRemote());
}

TEST_F(SpanContextTest, WithRemote) {
    api::trace::TraceId trace_id(1, 1);
    api::trace::SpanId span_id(1);
    api::trace::TraceFlags flags;

    api::trace::SpanContext ctx(trace_id, span_id, flags, false);
    EXPECT_FALSE(ctx.IsRemote());

    api::trace::SpanContext remote_ctx = ctx.WithRemote(true);
    EXPECT_TRUE(remote_ctx.IsRemote());
    EXPECT_EQ(ctx.GetTraceId(), remote_ctx.GetTraceId());
    EXPECT_EQ(ctx.GetSpanId(), remote_ctx.GetSpanId());
}

TEST_F(SpanContextTest, ComparisonOperators) {
    api::trace::TraceId trace_id(1, 1);
    api::trace::SpanId span_id(1);
    api::trace::TraceFlags flags(0x01);

    api::trace::SpanContext ctx1(trace_id, span_id, flags);
    api::trace::SpanContext ctx2(trace_id, span_id, flags);
    api::trace::SpanContext ctx3(api::trace::TraceId(2, 2), span_id, flags);

    EXPECT_TRUE(ctx1 == ctx2);
    EXPECT_FALSE(ctx1 == ctx3);
    EXPECT_TRUE(ctx1 != ctx3);
}

TEST_F(SpanContextTest, GetInvalid) {
    api::trace::SpanContext invalid = api::trace::SpanContext::GetInvalid();
    EXPECT_FALSE(invalid.IsValid());
}

// ============================================================================
// Timestamp Tests
// ============================================================================

class TimestampTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(TimestampTest, DefaultConstructorCreatesInvalid) {
    common::Timestamp ts;
    EXPECT_FALSE(ts.IsValid());
    EXPECT_TRUE(ts.IsZero());
}

TEST_F(TimestampTest, ConstructFromNanoseconds) {
    common::Timestamp ts(1234567890);
    EXPECT_EQ(1234567890u, ts.NanosecondsSinceEpoch());
    EXPECT_TRUE(ts.IsValid());
}

TEST_F(TimestampTest, Now) {
    common::Timestamp ts1 = common::Timestamp::Now();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    common::Timestamp ts2 = common::Timestamp::Now();

    EXPECT_TRUE(ts1.IsValid());
    EXPECT_TRUE(ts2.IsValid());
    EXPECT_LT(ts1, ts2);
}

TEST_F(TimestampTest, FromMilliseconds) {
    common::Timestamp ts = common::Timestamp::FromMilliseconds(1000);
    EXPECT_EQ(1000u, ts.MillisecondsSinceEpoch());
    EXPECT_EQ(1000000000u, ts.NanosecondsSinceEpoch());
}

TEST_F(TimestampTest, FromMicroseconds) {
    common::Timestamp ts = common::Timestamp::FromMicroseconds(1000);
    EXPECT_EQ(1000u, ts.MicrosecondsSinceEpoch());
    EXPECT_EQ(1000000u, ts.NanosecondsSinceEpoch());
}

TEST_F(TimestampTest, ArithmeticOperators) {
    common::Timestamp ts1(1000000000);  // 1 second
    common::Timestamp ts2 = ts1 + std::chrono::milliseconds(500);

    EXPECT_EQ(1500000000u, ts2.NanosecondsSinceEpoch());

    common::Timestamp ts3 = ts2 - std::chrono::milliseconds(500);
    EXPECT_EQ(ts1, ts3);
}

TEST_F(TimestampTest, ComparisonOperators) {
    common::Timestamp ts1(1000);
    common::Timestamp ts2(1000);
    common::Timestamp ts3(2000);

    EXPECT_TRUE(ts1 == ts2);
    EXPECT_TRUE(ts1 != ts3);
    EXPECT_TRUE(ts1 < ts3);
    EXPECT_TRUE(ts1 <= ts2);
    EXPECT_TRUE(ts3 > ts1);
    EXPECT_TRUE(ts1 >= ts2);
}

TEST_F(TimestampTest, ToISO8601) {
    common::Timestamp ts = common::Timestamp::FromUnixTime(1609459200, 123456789);  // 2021-01-01 00:00:00.123456789 UTC
    std::string iso = ts.ToISO8601();

    EXPECT_TRUE(iso.find("2021-01-01") != std::string::npos);
    EXPECT_TRUE(iso.find("00:00:00") != std::string::npos);
    EXPECT_TRUE(iso.find("123456789Z") != std::string::npos);
}

// ============================================================================
// Duration Tests
// ============================================================================

class DurationTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(DurationTest, DefaultConstructor) {
    common::Duration d;
    EXPECT_TRUE(d.IsZero());
}

TEST_F(DurationTest, FactoryMethods) {
    auto d_ns = common::Duration::Nanoseconds(1000);
    EXPECT_EQ(1000, d_ns.Nanoseconds());

    auto d_us = common::Duration::Microseconds(1000);
    EXPECT_EQ(1000, d_us.Microseconds());
    EXPECT_EQ(1000000, d_us.Nanoseconds());

    auto d_ms = common::Duration::Milliseconds(1000);
    EXPECT_EQ(1000, d_ms.Milliseconds());
    EXPECT_EQ(1000000000, d_ns.Nanoseconds());

    auto d_sec = common::Duration::Seconds(1);
    EXPECT_EQ(1, d_sec.Seconds());
    EXPECT_EQ(1000000000, d_sec.Nanoseconds());
}

TEST_F(DurationTest, ArithmeticOperators) {
    common::Duration d1 = common::Duration::Milliseconds(500);
    common::Duration d2 = common::Duration::Milliseconds(300);

    auto sum = d1 + d2;
    EXPECT_EQ(800, sum.Milliseconds());

    auto diff = d1 - d2;
    EXPECT_EQ(200, diff.Milliseconds());

    auto neg = -d1;
    EXPECT_TRUE(neg.IsNegative());
}

TEST_F(DurationTest, ComparisonOperators) {
    common::Duration d1 = common::Duration::Milliseconds(500);
    common::Duration d2 = common::Duration::Milliseconds(500);
    common::Duration d3 = common::Duration::Milliseconds(1000);

    EXPECT_TRUE(d1 == d2);
    EXPECT_TRUE(d1 != d3);
    EXPECT_TRUE(d1 < d3);
    EXPECT_TRUE(d1 <= d2);
    EXPECT_TRUE(d3 > d1);
    EXPECT_TRUE(d1 >= d2);
}

// ============================================================================
// AttributeValue Tests
// ============================================================================

class AttributeValueTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(AttributeValueTest, DefaultConstructor) {
    common::AttributeValue val;
    EXPECT_TRUE(val.IsNull());
    EXPECT_EQ(common::AttributeValueType::kNull, val.GetType());
}

TEST_F(AttributeValueTest, BoolValue) {
    common::AttributeValue val(true);
    EXPECT_EQ(common::AttributeValueType::kBool, val.GetType());
    EXPECT_TRUE(val.GetBool());
}

TEST_F(AttributeValueTest, IntValue) {
    common::AttributeValue val(42);
    EXPECT_EQ(common::AttributeValueType::kInt, val.GetType());
    EXPECT_EQ(42, val.GetInt());
}

TEST_F(AttributeValueTest, Int64Value) {
    common::AttributeValue val(static_cast<int64_t>(12345678901234LL));
    EXPECT_EQ(common::AttributeValueType::kInt64, val.GetType());
    EXPECT_EQ(12345678901234LL, val.GetInt64());
}

TEST_F(AttributeValueTest, DoubleValue) {
    common::AttributeValue val(3.14159);
    EXPECT_EQ(common::AttributeValueType::kDouble, val.GetType());
    EXPECT_DOUBLE_EQ(3.14159, val.GetDouble());
}

TEST_F(AttributeValueTest, StringValue) {
    common::AttributeValue val(std::string("hello"));
    EXPECT_EQ(common::AttributeValueType::kString, val.GetType());
    EXPECT_EQ("hello", val.GetString());
}

TEST_F(AttributeValueTest, CStringValue) {
    common::AttributeValue val("world");
    EXPECT_EQ(common::AttributeValueType::kString, val.GetType());
    EXPECT_EQ("world", val.GetString());
}

TEST_F(AttributeValueTest, CopyConstructor) {
    common::AttributeValue val1(std::string("test"));
    common::AttributeValue val2(val1);
    EXPECT_EQ(val1, val2);
}

TEST_F(AttributeValueTest, MoveConstructor) {
    common::AttributeValue val1(std::string("test"));
    common::AttributeValue val2(std::move(val1));
    EXPECT_EQ("test", val2.GetString());
}

TEST_F(AttributeValueTest, AssignmentOperators) {
    common::AttributeValue val1(42);
    common::AttributeValue val2;
    val2 = val1;
    EXPECT_EQ(val1, val2);
}

// ============================================================================
// Stopwatch Tests
// ============================================================================

class StopwatchTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(StopwatchTest, BasicElapsed) {
    common::Stopwatch sw;
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    auto elapsed = sw.Elapsed();
    EXPECT_GE(elapsed.Milliseconds(), 40);  // Allow some tolerance
    EXPECT_LT(elapsed.Milliseconds(), 200);
}

TEST_F(StopwatchTest, Reset) {
    common::Stopwatch sw;
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    sw.Reset();
    auto elapsed = sw.Elapsed();

    EXPECT_LT(elapsed.Milliseconds(), 50);
}

// ============================================================================
// TracerProvider Tests
// ============================================================================

class TracerProviderTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(TracerProviderTest, GetTracer) {
    sdk::trace::TracerProviderImpl provider;
    auto tracer = provider.GetTracer("test-service", "1.0.0");

    EXPECT_NE(nullptr, tracer.get());
}

TEST_F(TracerProviderTest, GetSameTracer) {
    sdk::trace::TracerProviderImpl provider;
    auto tracer1 = provider.GetTracer("test-service", "1.0.0");
    auto tracer2 = provider.GetTracer("test-service", "1.0.0");

    EXPECT_EQ(tracer1.get(), tracer2.get());
}

TEST_F(TracerProviderTest, GetDifferentTracers) {
    sdk::trace::TracerProviderImpl provider;
    auto tracer1 = provider.GetTracer("service-a", "1.0.0");
    auto tracer2 = provider.GetTracer("service-b", "1.0.0");

    EXPECT_NE(tracer1.get(), tracer2.get());
}

TEST_F(TracerProviderTest, Shutdown) {
    sdk::trace::TracerProviderImpl provider;
    EXPECT_TRUE(provider.Shutdown());
    // Second shutdown should return true (already shutdown)
    EXPECT_TRUE(provider.Shutdown());
}

TEST_F(TracerProviderTest, ForceFlush) {
    sdk::trace::TracerProviderImpl provider;
    EXPECT_TRUE(provider.ForceFlush(std::chrono::milliseconds(1000)));
}

// ============================================================================
// Tracer Tests
// ============================================================================

class TracerTest : public ::testing::Test {
protected:
    void SetUp() override {
        provider_ = std::make_shared<sdk::trace::TracerProviderImpl>();
        tracer_ = provider_->GetTracer("test-tracer", "1.0.0");
    }

    std::shared_ptr<sdk::trace::TracerProviderImpl> provider_;
    nostd::shared_ptr<api::trace::Tracer> tracer_;
};

TEST_F(TracerTest, StartSpan) {
    auto span = tracer_->StartSpan("test-span");
    EXPECT_NE(nullptr, span.get());
    EXPECT_TRUE(span->IsRecording());
}

TEST_F(TracerTest, StartSpanWithAttributes) {
    api::trace::StartSpanOptions options;
    options.attributes["key1"] = common::AttributeValue(std::string("value1"));
    options.attributes["key2"] = common::AttributeValue(42);

    auto span = tracer_->StartSpan("test-span", options);
    EXPECT_NE(nullptr, span.get());
}

TEST_F(TracerTest, StartSpanWithKind) {
    api::trace::StartSpanOptions options;
    options.kind = api::trace::StartSpanOptions::SpanKind::kServer;

    auto span = tracer_->StartSpan("server-span", options);
    EXPECT_NE(nullptr, span.get());
}

TEST_F(TracerTest, StartRootSpan) {
    api::trace::StartSpanOptions options;
    options.root_span = true;

    auto span = tracer_->StartSpan("root-span", options);
    EXPECT_NE(nullptr, span.get());
}

// ============================================================================
// Span Tests
// ============================================================================

class SpanTest : public ::testing::Test {
protected:
    void SetUp() override {
        provider_ = std::make_shared<sdk::trace::TracerProviderImpl>();
        tracer_ = provider_->GetTracer("test-tracer", "1.0.0");
        span_ = tracer_->StartSpan("test-span");
    }

    void TearDown() override {
        if (span_) {
            span_->End();
        }
    }

    std::shared_ptr<sdk::trace::TracerProviderImpl> provider_;
    nostd::shared_ptr<api::trace::Tracer> tracer_;
    nostd::shared_ptr<api::trace::Span> span_;
};

TEST_F(SpanTest, SetAttribute) {
    span_->SetAttribute("string_key", common::AttributeValue(std::string("string_value")));
    span_->SetAttribute("int_key", common::AttributeValue(42));
    span_->SetAttribute("double_key", common::AttributeValue(3.14));
    span_->SetAttribute("bool_key", common::AttributeValue(true));
}

TEST_F(SpanTest, AddEvent) {
    span_->AddEvent("event1");
    span_->AddEvent("event2", common::Timestamp::Now());

    common::AttributeMap attrs;
    attrs["key"] = common::AttributeValue(std::string("value"));
    span_->AddEvent("event3", attrs);
}

TEST_F(SpanTest, SetStatus) {
    span_->SetStatus(api::trace::StatusCode::kOk);
    span_->SetStatus(api::trace::StatusCode::kError, "something went wrong");
}

TEST_F(SpanTest, SetName) {
    span_->SetName("new-name");
}

TEST_F(SpanTest, End) {
    EXPECT_TRUE(span_->IsRecording());
    span_->End();
    EXPECT_FALSE(span_->IsRecording());
}

TEST_F(SpanTest, EndOnlyOnce) {
    span_->End();
    span_->End();  // Should be idempotent
    EXPECT_FALSE(span_->IsRecording());
}

TEST_F(SpanTest, GetContext) {
    auto ctx = span_->GetContext();
    EXPECT_TRUE(ctx.IsValid());
}

TEST_F(SpanTest, RecordException) {
    span_->RecordException("std::runtime_error", "Something went wrong");
    span_->RecordException("std::logic_error", "Logic error", "stack trace here");
}

TEST_F(SpanTest, OperationsAfterEndAreNoOp) {
    span_->End();

    // These should be no-ops after End()
    span_->SetAttribute("key", common::AttributeValue(std::string("value")));
    span_->AddEvent("event");
    span_->SetStatus(api::trace::StatusCode::kError);
    span_->SetName("new-name");
}

// ============================================================================
// Sampler Tests
// ============================================================================

class SamplerTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(SamplerTest, AlwaysOnSampler) {
    sdk::trace::AlwaysOnSampler sampler;

    api::trace::TraceId trace_id(1, 1);
    api::trace::SpanContext parent_context;

    auto result = sampler.ShouldSample(
        parent_context,
        trace_id,
        "test-span",
        api::trace::StartSpanOptions::SpanKind::kInternal,
        {},
        {});

    EXPECT_EQ(sdk::trace::SamplingResult::Decision::kRecordAndSample, result.decision);
}

TEST_F(SamplerTest, AlwaysOffSampler) {
    sdk::trace::AlwaysOffSampler sampler;

    api::trace::TraceId trace_id(1, 1);

    auto result = sampler.ShouldSample(
        api::trace::SpanContext(),
        trace_id,
        "test-span",
        api::trace::StartSpanOptions::SpanKind::kInternal,
        {},
        {});

    EXPECT_EQ(sdk::trace::SamplingResult::Decision::kDrop, result.decision);
}

TEST_F(SamplerTest, TraceIdRatioBasedSampler) {
    // 100% sampling
    sdk::trace::TraceIdRatioBasedSampler sampler1(1.0);
    auto result1 = sampler1.ShouldSample(
        api::trace::SpanContext(),
        api::trace::TraceId(1, 1),
        "test-span",
        api::trace::StartSpanOptions::SpanKind::kInternal,
        {},
        {});
    EXPECT_EQ(sdk::trace::SamplingResult::Decision::kRecordAndSample, result1.decision);

    // 0% sampling
    sdk::trace::TraceIdRatioBasedSampler sampler0(0.0);
    auto result0 = sampler0.ShouldSample(
        api::trace::SpanContext(),
        api::trace::TraceId(1, 1),
        "test-span",
        api::trace::StartSpanOptions::SpanKind::kInternal,
        {},
        {});
    EXPECT_EQ(sdk::trace::SamplingResult::Decision::kDrop, result0.decision);
}

// ============================================================================
// Processor Tests
// ============================================================================

class MockSpanProcessor : public sdk::trace::SpanProcessor {
public:
    void OnStart(const api::trace::Span& span,
                 const api::trace::SpanContext& parent_context) override {
        (void)span;
        (void)parent_context;
        on_start_called_ = true;
    }

    void OnEnd(std::unique_ptr<sdk::trace::Recordable> span) override {
        (void)span;
        on_end_called_ = true;
    }

    bool ForceFlush(std::chrono::microseconds timeout) override {
        (void)timeout;
        return true;
    }

    bool Shutdown(std::chrono::microseconds timeout) override {
        (void)timeout;
        shutdown_called_ = true;
        return true;
    }

    bool on_start_called_ = false;
    bool on_end_called_ = false;
    bool shutdown_called_ = false;
};

class ProcessorTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(ProcessorTest, SimpleSpanProcessor) {
    auto mock_processor = new MockSpanProcessor();
    std::unique_ptr<sdk::trace::SpanProcessor> processor(mock_processor);

    sdk::trace::TracerProviderImpl provider(std::move(processor));
    auto tracer = provider.GetTracer("test");
    auto span = tracer->StartSpan("test-span");
    span->End();

    provider.Shutdown();
}

TEST_F(ProcessorTest, BatchSpanProcessor) {
    // BatchSpanProcessor with default options
    sdk::trace::BatchSpanProcessorOptions options;
    options.max_queue_size = 100;
    options.schedule_delay = std::chrono::milliseconds(100);

    // We'd need a mock exporter here for complete testing
    // For now, just verify construction
    // sdk::trace::BatchSpanProcessor processor(nullptr, options);
}

// ============================================================================
// Integration Tests
// ============================================================================

class TraceIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        provider_ = std::make_shared<sdk::trace::TracerProviderImpl>();
        tracer_ = provider_->GetTracer("integration-test", "1.0.0");
    }

    std::shared_ptr<sdk::trace::TracerProviderImpl> provider_;
    nostd::shared_ptr<api::trace::Tracer> tracer_;
};

TEST_F(TraceIntegrationTest, CreateNestedSpans) {
    auto parent = tracer_->StartSpan("parent-operation");

    {
        auto child = tracer_->StartSpan("child-operation");
        child->SetAttribute("child_attr", common::AttributeValue(std::string("child_value")));
        child->End();
    }

    parent->SetAttribute("parent_attr", common::AttributeValue(std::string("parent_value")));
    parent->End();

    provider_->Shutdown();
}

TEST_F(TraceIntegrationTest, SpanWithEvents) {
    auto span = tracer_->StartSpan("operation-with-events");

    span->AddEvent("started-processing");
    span->AddEvent("validation-complete", common::Timestamp::Now());

    common::AttributeMap attrs;
    attrs["records_processed"] = common::AttributeValue(100);
    span->AddEvent("batch-complete", attrs);

    span->SetStatus(api::trace::StatusCode::kOk);
    span->End();
}

TEST_F(TraceIntegrationTest, SpanWithError) {
    auto span = tracer_->StartSpan("failing-operation");

    try {
        throw std::runtime_error("Simulated error");
    } catch (const std::exception& e) {
        span->RecordException("std::runtime_error", e.what());
        span->SetStatus(api::trace::StatusCode::kError, e.what());
    }

    span->End();
}

TEST_F(TraceIntegrationTest, MultipleSpansInSequence) {
    for (int i = 0; i < 5; ++i) {
        auto span = tracer_->StartSpan("operation-" + std::to_string(i));
        span->SetAttribute("iteration", common::AttributeValue(i));
        span->End();
    }

    provider_->ForceFlush();
    provider_->Shutdown();
}