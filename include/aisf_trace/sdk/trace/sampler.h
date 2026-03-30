#ifndef AISF_TRACE_SDK_TRACE_SAMPLER_H
#define AISF_TRACE_SDK_TRACE_SAMPLER_H

#include <string>

#include "aisf_trace/api/trace/span_context.h"
#include "aisf_trace/api/trace/trace_id.h"
#include "aisf_trace/api/trace/start_span_options.h"
#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace sdk {
namespace trace {

/// SamplingResult - Result of a sampling decision
struct SamplingResult {
    /// Decision enumeration
    enum class Decision {
        kDrop,        // Don't record the span
        kRecordOnly,  // Record the span but don't sample
        kRecordAndSample  // Record and sample the span
    };

    Decision decision = Decision::kDrop;
    common::AttributeMap attributes;  // Additional attributes to add to the span

    SamplingResult() = default;
    SamplingResult(Decision d, common::AttributeMap attrs = {})
        : decision(d), attributes(std::move(attrs)) {}
};

/// Sampler - Interface for making sampling decisions
class Sampler {
public:
    virtual ~Sampler() = default;

    /// Make a sampling decision
    /// @param parent_context The parent span context (invalid if root)
    /// @param trace_id The trace ID
    /// @param name The span name
    /// @param span_kind The span kind
    /// @param attributes The initial attributes
    /// @param links Links to other spans
    /// @return The sampling result
    virtual SamplingResult ShouldSample(
        const api::trace::SpanContext& parent_context,
        const api::trace::TraceId& trace_id,
        const std::string& name,
        api::trace::StartSpanOptions::SpanKind span_kind,
        const common::AttributeMap& attributes,
        const std::vector<api::trace::Link>& links) const = 0;

    /// Get the sampler description
    /// @return A description of this sampler
    virtual std::string GetDescription() const = 0;
};

/// AlwaysOnSampler - Sampler that always samples
class AlwaysOnSampler : public Sampler {
public:
    SamplingResult ShouldSample(
        const api::trace::SpanContext& parent_context,
        const api::trace::TraceId& trace_id,
        const std::string& name,
        api::trace::StartSpanOptions::SpanKind span_kind,
        const common::AttributeMap& attributes,
        const std::vector<api::trace::Link>& links) const override {
        (void)parent_context;
        (void)trace_id;
        (void)name;
        (void)span_kind;
        (void)attributes;
        (void)links;
        return SamplingResult{SamplingResult::Decision::kRecordAndSample, {}};
    }

    std::string GetDescription() const override {
        return "AlwaysOnSampler";
    }
};

/// AlwaysOffSampler - Sampler that never samples
class AlwaysOffSampler : public Sampler {
public:
    SamplingResult ShouldSample(
        const api::trace::SpanContext& parent_context,
        const api::trace::TraceId& trace_id,
        const std::string& name,
        api::trace::StartSpanOptions::SpanKind span_kind,
        const common::AttributeMap& attributes,
        const std::vector<api::trace::Link>& links) const override {
        (void)parent_context;
        (void)trace_id;
        (void)name;
        (void)span_kind;
        (void)attributes;
        (void)links;
        return SamplingResult{SamplingResult::Decision::kDrop, {}};
    }

    std::string GetDescription() const override {
        return "AlwaysOffSampler";
    }
};

/// TraceIdRatioBasedSampler - Probability sampler based on trace ID
class TraceIdRatioBasedSampler : public Sampler {
public:
    /// Construct with a probability (0.0 to 1.0)
    explicit TraceIdRatioBasedSampler(double probability);

    SamplingResult ShouldSample(
        const api::trace::SpanContext& parent_context,
        const api::trace::TraceId& trace_id,
        const std::string& name,
        api::trace::StartSpanOptions::SpanKind span_kind,
        const common::AttributeMap& attributes,
        const std::vector<api::trace::Link>& links) const override;

    std::string GetDescription() const override;

    /// Get the probability
    double GetProbability() const { return probability_; }

private:
    double probability_;
    uint64_t threshold_;
};

/// ParentBasedSampler - Sampler that delegates to parent's sampling decision
class ParentBasedSampler : public Sampler {
public:
    /// Construct with root sampler and optional samplers for different parent states
    explicit ParentBasedSampler(
        std::unique_ptr<Sampler> root_sampler,
        std::unique_ptr<Sampler> remote_parent_sampled = nullptr,
        std::unique_ptr<Sampler> remote_parent_not_sampled = nullptr,
        std::unique_ptr<Sampler> local_parent_sampled = nullptr,
        std::unique_ptr<Sampler> local_parent_not_sampled = nullptr);

    SamplingResult ShouldSample(
        const api::trace::SpanContext& parent_context,
        const api::trace::TraceId& trace_id,
        const std::string& name,
        api::trace::StartSpanOptions::SpanKind span_kind,
        const common::AttributeMap& attributes,
        const std::vector<api::trace::Link>& links) const override;

    std::string GetDescription() const override;

private:
    std::unique_ptr<Sampler> root_sampler_;
    std::unique_ptr<Sampler> remote_parent_sampled_;
    std::unique_ptr<Sampler> remote_parent_not_sampled_;
    std::unique_ptr<Sampler> local_parent_sampled_;
    std::unique_ptr<Sampler> local_parent_not_sampled_;
};

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_TRACE_SAMPLER_H