#include "aisf_trace/sdk/trace/sampler.h"

#include <sstream>

namespace aisf_trace {
namespace sdk {
namespace trace {

TraceIdRatioBasedSampler::TraceIdRatioBasedSampler(double probability)
    : probability_(probability) {
    // Ensure probability is in range [0.0, 1.0]
    if (probability_ < 0.0) probability_ = 0.0;
    if (probability_ > 1.0) probability_ = 1.0;

    // Calculate threshold for trace ID comparison
    // We use the upper 64 bits of the trace ID for sampling
    // A trace is sampled if trace_id_upper < threshold
    // threshold = probability * 2^64
    threshold_ = static_cast<uint64_t>(probability_ * static_cast<double>(UINT64_MAX));
}

SamplingResult TraceIdRatioBasedSampler::ShouldSample(
    const api::trace::SpanContext& parent_context,
    const api::trace::TraceId& trace_id,
    const std::string& name,
    api::trace::StartSpanOptions::SpanKind span_kind,
    const common::AttributeMap& attributes,
    const std::vector<api::trace::Link>& links) const {

    (void)parent_context;
    (void)name;
    (void)span_kind;
    (void)attributes;
    (void)links;

    // Use the lower 64 bits of trace ID for sampling decision
    uint64_t trace_id_lower = trace_id.Lower();

    if (trace_id_lower < threshold_) {
        return SamplingResult{SamplingResult::Decision::kRecordAndSample, {}};
    }
    return SamplingResult{SamplingResult::Decision::kDrop, {}};
}

std::string TraceIdRatioBasedSampler::GetDescription() const {
    std::ostringstream oss;
    oss << "TraceIdRatioBasedSampler{" << probability_ << "}";
    return oss.str();
}

ParentBasedSampler::ParentBasedSampler(
    std::unique_ptr<Sampler> root_sampler,
    std::unique_ptr<Sampler> remote_parent_sampled,
    std::unique_ptr<Sampler> remote_parent_not_sampled,
    std::unique_ptr<Sampler> local_parent_sampled,
    std::unique_ptr<Sampler> local_parent_not_sampled)
    : root_sampler_(std::move(root_sampler)),
      remote_parent_sampled_(std::move(remote_parent_sampled)),
      remote_parent_not_sampled_(std::move(remote_parent_not_sampled)),
      local_parent_sampled_(std::move(local_parent_sampled)),
      local_parent_not_sampled_(std::move(local_parent_not_sampled)) {

    // Set defaults if not provided
    if (!root_sampler_) {
        root_sampler_.reset(new AlwaysOnSampler());
    }
    if (!remote_parent_sampled_) {
        remote_parent_sampled_.reset(new AlwaysOnSampler());
    }
    if (!remote_parent_not_sampled_) {
        remote_parent_not_sampled_.reset(new AlwaysOffSampler());
    }
    if (!local_parent_sampled_) {
        local_parent_sampled_.reset(new AlwaysOnSampler());
    }
    if (!local_parent_not_sampled_) {
        local_parent_not_sampled_.reset(new AlwaysOffSampler());
    }
}

SamplingResult ParentBasedSampler::ShouldSample(
    const api::trace::SpanContext& parent_context,
    const api::trace::TraceId& trace_id,
    const std::string& name,
    api::trace::StartSpanOptions::SpanKind span_kind,
    const common::AttributeMap& attributes,
    const std::vector<api::trace::Link>& links) const {

    if (!parent_context.IsValid()) {
        // No parent - use root sampler
        return root_sampler_->ShouldSample(
            parent_context, trace_id, name, span_kind, attributes, links);
    }

    // Determine which sampler to use based on parent
    Sampler* sampler = nullptr;

    if (parent_context.IsRemote()) {
        if (parent_context.IsSampled()) {
            sampler = remote_parent_sampled_.get();
        } else {
            sampler = remote_parent_not_sampled_.get();
        }
    } else {
        if (parent_context.IsSampled()) {
            sampler = local_parent_sampled_.get();
        } else {
            sampler = local_parent_not_sampled_.get();
        }
    }

    return sampler->ShouldSample(
        parent_context, trace_id, name, span_kind, attributes, links);
}

std::string ParentBasedSampler::GetDescription() const {
    return "ParentBasedSampler";
}

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace