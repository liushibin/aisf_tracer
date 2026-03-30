// Copyright AISF Tracer Authors
// SPDX-License-Identifier: Apache-2.0

#include <gtest/gtest.h>

#include <map>
#include <string>

#include "aisf_trace/propagation/w3c_trace_context.h"
#include "aisf_trace/propagation/baggage_propagator.h"
#include "aisf_trace/propagation/http_trace_context.h"
#include "aisf_trace/api/trace/span_context.h"
#include "aisf_trace/common/attribute.h"

using namespace aisf_trace;

// ============================================================================
// W3C TraceContext Tests
// ============================================================================

class W3CTraceContextTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(W3CTraceContextTest, ParseTraceParent) {
    std::string traceparent = "00-0af7651916cd43dd8448eb211c80319c-b7ad6b7169203331-01";

    api::trace::TraceId trace_id;
    api::trace::SpanId span_id;
    api::trace::TraceFlags flags;

    bool result = propagation::W3CTraceContextPropagator::ParseTraceParent(
        traceparent, trace_id, span_id, flags);

    EXPECT_TRUE(result);
    EXPECT_TRUE(trace_id.IsValid());
    EXPECT_TRUE(span_id.IsValid());
}

TEST_F(W3CTraceContextTest, ParseInvalidTraceParent) {
    // Too short
    std::string traceparent = "00-0af7651916cd43dd8448eb211c80319c-b7ad6b7169203331";

    api::trace::TraceId trace_id;
    api::trace::SpanId span_id;
    api::trace::TraceFlags flags;

    bool result = propagation::W3CTraceContextPropagator::ParseTraceParent(
        traceparent, trace_id, span_id, flags);

    EXPECT_FALSE(result);
}

TEST_F(W3CTraceContextTest, CreateTraceParent) {
    api::trace::TraceId trace_id(1, 2);
    api::trace::SpanId span_id(3);
    api::trace::TraceFlags flags(0x01);

    std::string traceparent = propagation::W3CTraceContextPropagator::CreateTraceParent(
        trace_id, span_id, flags);

    EXPECT_EQ(55u, traceparent.length());
    EXPECT_EQ("00-", traceparent.substr(0, 3));
}

TEST_F(W3CTraceContextTest, TraceIdConversion) {
    api::trace::TraceId trace_id(0x0af7651916cd43dd, 0x8448eb211c80319c);
    std::string hex = trace_id.ToLowerBase16();

    EXPECT_EQ(32u, hex.length());
    EXPECT_EQ("0af7651916cd43dd8448eb211c80319c", hex);
}

TEST_F(W3CTraceContextTest, SpanIdConversion) {
    api::trace::SpanId span_id(0xb7ad6b7169203331);
    std::string hex = span_id.ToLowerBase16();

    EXPECT_EQ(16u, hex.length());
    EXPECT_EQ("b7ad6b7169203331", hex);
}

// ============================================================================
// Baggage Tests
// ============================================================================

class BaggageTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(BaggageTest, SetAndGet) {
    propagation::Baggage baggage;
    baggage.Set("key1", "value1");
    baggage.Set("key2", "value2");

    std::string value;
    EXPECT_TRUE(baggage.Get("key1", &value));
    EXPECT_EQ("value1", value);
    EXPECT_TRUE(baggage.Get("key2", &value));
    EXPECT_EQ("value2", value);
}

TEST_F(BaggageTest, Remove) {
    propagation::Baggage baggage;
    baggage.Set("key1", "value1");

    std::string value;
    EXPECT_TRUE(baggage.Get("key1", &value));

    baggage.Remove("key1");
    EXPECT_FALSE(baggage.Get("key1", &value));
}

TEST_F(BaggageTest, Empty) {
    propagation::Baggage baggage;
    EXPECT_TRUE(baggage.Empty());
    EXPECT_EQ(0u, baggage.Size());

    baggage.Set("key", "value");
    EXPECT_FALSE(baggage.Empty());
    EXPECT_EQ(1u, baggage.Size());
}

TEST_F(BaggageTest, ToHeader) {
    propagation::Baggage baggage;
    baggage.Set("key1", "value1");
    baggage.Set("key2", "value2");

    std::string header = baggage.ToHeader();
    EXPECT_FALSE(header.empty());
    // Header format: key1=value1,key2=value2
    EXPECT_TRUE(header.find("key1=value1") != std::string::npos);
    EXPECT_TRUE(header.find("key2=value2") != std::string::npos);
}

TEST_F(BaggageTest, FromHeader) {
    std::string header = "key1=value1,key2=value2";
    propagation::Baggage baggage = propagation::Baggage::FromHeader(header);

    std::string value;
    EXPECT_TRUE(baggage.Get("key1", &value));
    EXPECT_EQ("value1", value);
    EXPECT_TRUE(baggage.Get("key2", &value));
    EXPECT_EQ("value2", value);
}

TEST_F(BaggageTest, FromEmptyHeader) {
    propagation::Baggage baggage = propagation::Baggage::FromHeader("");
    EXPECT_TRUE(baggage.Empty());
}

// ============================================================================
// Baggage Propagator Tests
// ============================================================================

class BaggagePropagatorTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

// Simple test carrier
class TestCarrier : public propagation::TextMapCarrier {
public:
    void Set(const std::string& key, const std::string& value) override {
        headers_[key] = value;
    }

    std::string Get(const std::string& key) const override {
        auto it = headers_.find(key);
        if (it != headers_.end()) {
            return it->second;
        }
        return "";
    }

    void ForEachKey(
        bool (*callback)(const std::string& key, const std::string& value, void* context),
        void* context) const override {
        for (const auto& pair : headers_) {
            if (!callback(pair.first, pair.second, context)) {
                break;
            }
        }
    }

    std::map<std::string, std::string> headers_;
};

TEST_F(BaggagePropagatorTest, InjectExtract) {
    propagation::BaggagePropagator propagator;
    propagation::Baggage baggage;
    baggage.Set("userId", "12345");
    baggage.Set("tenantId", "acme");

    context::Context ctx = context::Context::GetCurrent();
    ctx = propagation::SetBaggage(ctx, baggage);

    TestCarrier carrier;
    propagator.Inject(ctx, carrier);

    // Verify baggage header was set
    std::string baggage_header = carrier.Get("baggage");
    EXPECT_FALSE(baggage_header.empty());
    EXPECT_TRUE(baggage_header.find("userId=12345") != std::string::npos);
    EXPECT_TRUE(baggage_header.find("tenantId=acme") != std::string::npos);
}

TEST_F(BaggagePropagatorTest, ExtractFromCarrier) {
    propagation::BaggagePropagator propagator;

    TestCarrier carrier;
    carrier.Set("baggage", "sessionId=abc123,region=us-west");

    context::Context ctx;
    ctx = propagator.Extract(ctx, carrier);

    propagation::Baggage extracted = propagation::GetBaggage(ctx);

    std::string value;
    EXPECT_TRUE(extracted.Get("sessionId", &value));
    EXPECT_EQ("abc123", value);
    EXPECT_TRUE(extracted.Get("region", &value));
    EXPECT_EQ("us-west", value);
}

TEST_F(BaggagePropagatorTest, ExtractEmpty) {
    propagation::BaggagePropagator propagator;

    TestCarrier carrier;
    // No baggage header set

    context::Context ctx;
    ctx = propagator.Extract(ctx, carrier);

    propagation::Baggage extracted = propagation::GetBaggage(ctx);
    EXPECT_TRUE(extracted.Empty());
}

// ============================================================================
// HTTP Headers Carrier Tests
// ============================================================================

class HttpHeadersCarrierTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(HttpHeadersCarrierTest, SetAndGet) {
    std::map<std::string, std::string> headers;
    propagation::HttpHeadersCarrier carrier(headers);

    carrier.Set("Content-Type", "application/json");
    carrier.Set("Authorization", "Bearer token123");

    EXPECT_EQ("application/json", carrier.Get("Content-Type"));
    EXPECT_EQ("Bearer token123", carrier.Get("Authorization"));
}

TEST_F(HttpHeadersCarrierTest, CaseInsensitiveGet) {
    std::map<std::string, std::string> headers;
    headers["content-type"] = "application/json";

    propagation::HttpHeadersCarrier carrier(headers);

    // Should find it regardless of case
    EXPECT_EQ("application/json", carrier.Get("Content-Type"));
    EXPECT_EQ("application/json", carrier.Get("content-type"));
    EXPECT_EQ("application/json", carrier.Get("CONTENT-TYPE"));
}

// ============================================================================
// TraceId/SpanId Tests
// ============================================================================

class TraceIdSpanIdTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(TraceIdSpanIdTest, TraceIdValidity) {
    api::trace::TraceId valid_id(1, 2);
    EXPECT_TRUE(valid_id.IsValid());

    api::trace::TraceId invalid_id;
    EXPECT_FALSE(invalid_id.IsValid());
}

TEST_F(TraceIdSpanIdTest, SpanIdValidity) {
    api::trace::SpanId valid_id(1);
    EXPECT_TRUE(valid_id.IsValid());

    api::trace::SpanId invalid_id;
    EXPECT_FALSE(invalid_id.IsValid());
}

TEST_F(TraceIdSpanIdTest, TraceIdHexRoundtrip) {
    api::trace::TraceId original(0x123456789abcdef0, 0xfedcba9876543210);
    std::string hex = original.ToLowerBase16();

    api::trace::TraceId parsed = api::trace::TraceId::FromHex(hex);

    EXPECT_EQ(original, parsed);
}

TEST_F(TraceIdSpanIdTest, SpanIdHexRoundtrip) {
    api::trace::SpanId original(0x123456789abcdef0);
    std::string hex = original.ToLowerBase16();

    api::trace::SpanId parsed = api::trace::SpanId::FromHex(hex);

    EXPECT_EQ(original, parsed);
}

TEST_F(TraceIdSpanIdTest, RandomGeneration) {
    api::trace::TraceId id1 = api::trace::TraceId::GenerateRandom();
    api::trace::TraceId id2 = api::trace::TraceId::GenerateRandom();

    EXPECT_TRUE(id1.IsValid());
    EXPECT_TRUE(id2.IsValid());
    EXPECT_NE(id1, id2);  // Should be different (statistically)
}

TEST_F(TraceIdSpanIdTest, SpanIdRandomGeneration) {
    api::trace::SpanId id1 = api::trace::SpanId::GenerateRandom();
    api::trace::SpanId id2 = api::trace::SpanId::GenerateRandom();

    EXPECT_TRUE(id1.IsValid());
    EXPECT_TRUE(id2.IsValid());
    EXPECT_NE(id1, id2);  // Should be different (statistically)
}

// ============================================================================
// Trace Flags Tests
// ============================================================================

class TraceFlagsTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(TraceFlagsTest, DefaultFlags) {
    api::trace::TraceFlags flags;
    EXPECT_FALSE(flags.IsSampled());
}

TEST_F(TraceFlagsTest, SampledFlag) {
    api::trace::TraceFlags flags(0x01);
    EXPECT_TRUE(flags.IsSampled());
}

TEST_F(TraceFlagsTest, HexConversion) {
    api::trace::TraceFlags flags(0x01);
    std::string hex = flags.ToLowerBase16();
    EXPECT_EQ("01", hex);
}

// ============================================================================
// Span Context Tests
// ============================================================================

class SpanContextTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(SpanContextTest, ValidSpanContext) {
    api::trace::TraceId trace_id(1, 2);
    api::trace::SpanId span_id(1);
    api::trace::TraceFlags flags(0x01);

    api::trace::SpanContext ctx(trace_id, span_id, flags, false);

    EXPECT_TRUE(ctx.IsValid());
    EXPECT_TRUE(ctx.IsSampled());
    EXPECT_FALSE(ctx.IsRemote());
}

TEST_F(SpanContextTest, InvalidSpanContext) {
    api::trace::SpanContext ctx;
    EXPECT_FALSE(ctx.IsValid());
}

TEST_F(SpanContextTest, RemoteSpanContext) {
    api::trace::TraceId trace_id(1, 2);
    api::trace::SpanId span_id(1);

    api::trace::SpanContext local_ctx(trace_id, span_id, api::trace::TraceFlags(), false);
    EXPECT_FALSE(local_ctx.IsRemote());

    api::trace::SpanContext remote_ctx(trace_id, span_id, api::trace::TraceFlags(), true);
    EXPECT_TRUE(remote_ctx.IsRemote());
}

TEST_F(SpanContextTest, GetTraceIdSpanId) {
    api::trace::TraceId trace_id(1, 2);
    api::trace::SpanId span_id(3);

    api::trace::SpanContext ctx(trace_id, span_id, api::trace::TraceFlags(), false);

    EXPECT_EQ(trace_id, ctx.GetTraceId());
    EXPECT_EQ(span_id, ctx.GetSpanId());
}

// ============================================================================
// Composite Propagator Tests
// ============================================================================

class CompositePropagatorTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(CompositePropagatorTest, EmptyComposite) {
    std::vector<std::unique_ptr<propagation::TextMapPropagator>> propagators;
    propagation::CompositePropagator composite(std::move(propagators));

    TestCarrier carrier;
    context::Context ctx;

    // Should work without crashing
    composite.Inject(ctx, carrier);
    context::Context extracted = composite.Extract(ctx, carrier);
}

// ============================================================================
// Noop Propagator Tests
// ============================================================================

class NoopPropagatorTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(NoopPropagatorTest, NoInjection) {
    propagation::NoopPropagator noop;

    TestCarrier carrier;
    context::Context ctx;

    noop.Inject(ctx, carrier);

    // Nothing should be injected
    EXPECT_TRUE(carrier.Get("traceparent").empty());
    EXPECT_TRUE(carrier.Get("baggage").empty());
}

TEST_F(NoopPropagatorTest, NoExtraction) {
    propagation::NoopPropagator noop;

    TestCarrier carrier;
    carrier.Set("traceparent", "00-0af7651916cd43dd8448eb211c80319c-b7ad6b7169203331-01");

    context::Context ctx;
    context::Context extracted = noop.Extract(ctx, carrier);

    // Context should remain unchanged
    // (We can't easily verify this without more context introspection)
}