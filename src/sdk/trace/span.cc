#include "aisf_trace/sdk/trace/span.h"
#include "aisf_trace/common/platform.h"
#include "aisf_trace/api/context.h"
#include "aisf_trace/sdk/trace/tracer.h"

namespace aisf_trace {
namespace sdk {
namespace trace {

// Static thread-local storage for current span
namespace {
AISF_TRACE_THREAD_LOCAL api::trace::Span* current_span = nullptr;
}

SpanImpl::SpanImpl(const std::string& name,
                   const api::trace::SpanContext& context,
                   const api::trace::SpanContext& parent_context,
                   const std::shared_ptr<TracerImpl>& tracer,
                   const api::trace::StartSpanOptions& options)
    : name_(name),
      context_(context),
      parent_context_(parent_context),
      tracer_(tracer),
      start_time_(options.start_time.IsValid() ? options.start_time : common::Timestamp::Now()),
      status_(),
      span_kind_(options.kind),
      recording_(true),
      has_ended_(false) {}

SpanImpl::SpanImpl(const SpanImpl& other)
    : name_(other.name_),
      context_(other.context_),
      parent_context_(other.parent_context_),
      tracer_(),  // Don't copy tracer for clones
      start_time_(other.start_time_),
      end_time_(other.end_time_),
      status_(other.status_),
      span_kind_(other.span_kind_),
      attributes_(other.attributes_),
      events_(other.events_),
      links_(other.links_),
      resource_(other.resource_),
      instrumentation_scope_name_(other.instrumentation_scope_name_),
      instrumentation_scope_version_(other.instrumentation_scope_version_),
      instrumentation_scope_schema_url_(other.instrumentation_scope_schema_url_),
      recording_(false),
      has_ended_(true) {}

SpanImpl::~SpanImpl() {
    if (!has_ended_.load()) {
        End();
    }
}

void SpanImpl::SetAttribute(const std::string& key,
                            const common::AttributeValue& value) {
    if (has_ended_.load()) {
        return;
    }

    common::SpinLockGuard guard(lock_);
    attributes_[key] = value;
}

void SpanImpl::AddEvent(const std::string& name) {
    AddEvent(name, common::Timestamp::Now(), common::AttributeMap());
}

void SpanImpl::AddEvent(const std::string& name,
                        const common::Timestamp& timestamp) {
    AddEvent(name, timestamp, common::AttributeMap());
}

void SpanImpl::AddEvent(const std::string& name,
                        const common::AttributeMap& attributes) {
    AddEvent(name, common::Timestamp::Now(), attributes);
}

void SpanImpl::AddEvent(const std::string& name,
                        const common::Timestamp& timestamp,
                        const common::AttributeMap& attributes) {
    if (has_ended_.load()) {
        return;
    }

    common::SpinLockGuard guard(lock_);
    events_.push_back(api::trace::Event(name, timestamp, attributes));
}

void SpanImpl::SetStatus(api::trace::StatusCode code, const std::string& description) {
    SetStatus(api::trace::Status(code, description));
}

void SpanImpl::SetStatus(const api::trace::Status& status) {
    if (has_ended_.load()) {
        return;
    }

    common::SpinLockGuard guard(lock_);
    status_ = status;
}

void SpanImpl::SetName(const std::string& name) {
    if (has_ended_.load()) {
        return;
    }

    common::SpinLockGuard guard(lock_);
    name_ = name;
}

void SpanImpl::End(const api::trace::EndSpanOptions& options) {
    if (has_ended_.exchange(true)) {
        return;  // Already ended
    }

    end_time_ = options.end_time.IsValid() ? options.end_time : common::Timestamp::Now();
    recording_.store(false);

    // Notify the tracer that this span has ended
    auto tracer = tracer_.lock();
    if (tracer) {
        // Create a clone of this span for the processor
        auto clone = std::make_shared<SpanImpl>(*this);
        tracer->OnSpanEnd(clone);
    }
}

void SpanImpl::SetSpanKind(api::trace::StartSpanOptions::SpanKind kind) {
    span_kind_ = kind;
}

void SpanImpl::AddLink(const api::trace::Link& link) {
    if (has_ended_.load()) {
        return;
    }

    common::SpinLockGuard guard(lock_);
    links_.push_back(link);
}

void SpanImpl::RecordException(const std::string& exception_type,
                               const std::string& exception_message) {
    RecordException(exception_type, exception_message, "");
}

void SpanImpl::RecordException(const std::string& exception_type,
                               const std::string& exception_message,
                               const std::string& stack_trace) {
    common::AttributeMap attrs;
    attrs["exception.type"] = common::AttributeValue(exception_type);
    attrs["exception.message"] = common::AttributeValue(exception_message);
    if (!stack_trace.empty()) {
        attrs["exception.stacktrace"] = common::AttributeValue(stack_trace);
    }
    AddEvent("exception", common::Timestamp::Now(), attrs);
}

// Recordable interface implementation
void SpanImpl::SetIdentity(const api::trace::SpanContext& span_context,
                           const api::trace::SpanId& parent_span_id) {
    context_ = span_context;
    // Parent span ID is stored in parent_context_
}

void SpanImpl::SetStartTime(const common::Timestamp& start_time) {
    start_time_ = start_time;
}

void SpanImpl::SetEndTime(const common::Timestamp& end_time) {
    end_time_ = end_time;
}

void SpanImpl::SetAttributes(const common::AttributeMap& attributes) {
    attributes_ = attributes;
}

void SpanImpl::SetTraceFlags(const api::trace::TraceFlags& flags) {
    context_ = api::trace::SpanContext(
        context_.GetTraceId(),
        context_.GetSpanId(),
        flags,
        context_.GetTraceState(),
        context_.IsRemote());
}

void SpanImpl::SetResource(const Resource& resource) {
    resource_ = resource;
}

void SpanImpl::SetInstrumentationScope(const std::string& name,
                                       const std::string& version,
                                       const std::string& schema_url) {
    instrumentation_scope_name_ = name;
    instrumentation_scope_version_ = version;
    instrumentation_scope_schema_url_ = schema_url;
}

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace