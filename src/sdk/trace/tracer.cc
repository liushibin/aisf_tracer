#include "aisf_trace/sdk/trace/tracer.h"

#include <memory>

#include "aisf_trace/api/context.h"
#include "aisf_trace/api/trace/noop_tracer.h"
#include "aisf_trace/sdk/trace/span.h"
#include "aisf_trace/sdk/trace/tracer_provider.h"

namespace aisf_trace {
namespace sdk {
namespace trace {

/// SpanImplWrapper - A Recordable wrapper that holds a shared_ptr to SpanImpl
/// This allows the processor to receive span data without taking ownership
class SpanImplWrapper : public Recordable {
public:
    explicit SpanImplWrapper(std::shared_ptr<SpanImpl> span) : span_(span) {}

    void SetIdentity(const api::trace::SpanContext& span_context,
                     const api::trace::SpanId& parent_span_id) override {
        span_->SetIdentity(span_context, parent_span_id);
    }

    void SetName(const std::string& name) override {
        span_->SetName(name);
    }

    void SetSpanKind(api::trace::StartSpanOptions::SpanKind span_kind) override {
        span_->SetSpanKind(span_kind);
    }

    void SetStartTime(const common::Timestamp& start_time) override {
        span_->SetStartTime(start_time);
    }

    void SetEndTime(const common::Timestamp& end_time) override {
        span_->SetEndTime(end_time);
    }

    void SetAttribute(const std::string& key,
                      const common::AttributeValue& value) override {
        span_->SetAttribute(key, value);
    }

    void SetAttributes(const common::AttributeMap& attributes) override {
        span_->SetAttributes(attributes);
    }

    void AddEvent(const std::string& name,
                  const common::Timestamp& timestamp,
                  const common::AttributeMap& attributes) override {
        span_->AddEvent(name, timestamp, attributes);
    }

    void AddLink(const api::trace::Link& link) override {
        span_->AddLink(link);
    }

    void SetStatus(const api::trace::Status& status) override {
        span_->SetStatus(status);
    }

    void SetTraceFlags(const api::trace::TraceFlags& flags) override {
        span_->SetTraceFlags(flags);
    }

    void SetResource(const Resource& resource) override {
        span_->SetResource(resource);
    }

    void SetInstrumentationScope(const std::string& name,
                                 const std::string& version,
                                 const std::string& schema_url) override {
        span_->SetInstrumentationScope(name, version, schema_url);
    }

    /// Get the underlying span (for serialization)
    std::shared_ptr<SpanImpl> GetSpan() const { return span_; }

    /// Get SpanImpl for serialization
    const SpanImpl* GetSpanImpl() const override { return span_.get(); }

private:
    std::shared_ptr<SpanImpl> span_;
};

TracerImpl::TracerImpl(std::weak_ptr<TracerProviderImpl> provider,
                       const std::string& name,
                       const std::string& version,
                       const std::string& schema_url)
    : provider_(provider),
      name_(name),
      version_(version),
      schema_url_(schema_url) {}

nostd::shared_ptr<api::trace::Span> TracerImpl::StartSpan(
    const std::string& name,
    const api::trace::StartSpanOptions& options) {

    auto provider = provider_.lock();
    if (!provider) {
        // Provider has been destroyed, return a noop span
        return nostd::shared_ptr<api::trace::Span>(new api::trace::NoopSpan());
    }

    // Determine parent context
    api::trace::SpanContext parent_context = options.parent;
    bool is_root = options.root_span;

    if (!is_root && !parent_context.IsValid()) {
        // Try to get current span as parent
        auto current_span = context::GetCurrentSpan();
        if (current_span) {
            parent_context = current_span->GetContext();
        }
    }

    // Generate trace ID and span ID
    api::trace::TraceId trace_id;
    api::trace::SpanId span_id = api::trace::SpanId::GenerateRandom();
    api::trace::SpanId parent_span_id;

    if (parent_context.IsValid()) {
        // Use parent's trace ID
        trace_id = parent_context.GetTraceId();
        parent_span_id = parent_context.GetSpanId();
    } else {
        // New root span - generate new trace ID
        trace_id = api::trace::TraceId::GenerateRandom();
    }

    // Create span context
    api::trace::SpanContext context(
        trace_id,
        span_id,
        api::trace::TraceFlags(),  // Will be set by sampler
        false);

    // Make sampling decision
    auto& sampler = provider->GetSampler();
    auto sampling_result = sampler.ShouldSample(
        parent_context,
        trace_id,
        name,
        options.kind,
        options.attributes,
        options.links);

    // Create the span
    auto span = std::make_shared<SpanImpl>(
        name,
        context,
        parent_context,
        std::shared_ptr<TracerImpl>(provider, this),
        options);

    // Set the resource
    span->SetResource(provider->GetResource());

    // Apply sampling result
    if (sampling_result.decision == SamplingResult::Decision::kDrop) {
        // Not recording - return noop span
        return nostd::shared_ptr<api::trace::Span>(new api::trace::NoopSpan(context));
    }

    // Add attributes from sampling result
    for (const auto& attr : sampling_result.attributes) {
        span->SetAttribute(attr.first, attr.second);
    }

    // Add initial attributes from options
    for (const auto& attr : options.attributes) {
        span->SetAttribute(attr.first, attr.second);
    }

    // Add links from options
    for (const auto& link : options.links) {
        span->AddLink(link);
    }

    // Notify processors of span start
    // (This would typically iterate through processors and call OnStart)

    return span;
}

std::vector<SpanProcessor*> TracerImpl::GetProcessors() const {
    auto provider = provider_.lock();
    if (!provider) {
        return {};
    }

    std::vector<SpanProcessor*> result;
    for (const auto& processor : provider->GetProcessors()) {
        result.push_back(processor.get());
    }
    return result;
}

void TracerImpl::OnSpanEnd(const std::shared_ptr<SpanImpl>& span) {
    auto processors = GetProcessors();
    for (auto* processor : processors) {
        // Create a unique_ptr wrapper for the span
        auto recordable = std::unique_ptr<Recordable>(new SpanImplWrapper(span));
        processor->OnEnd(std::move(recordable));
    }
}

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace