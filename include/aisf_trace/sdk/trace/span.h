#ifndef AISF_TRACE_SDK_TRACE_SPAN_H
#define AISF_TRACE_SDK_TRACE_SPAN_H

#include <atomic>
#include <chrono>
#include <memory>
#include <string>
#include <vector>

#include "aisf_trace/api/trace/span.h"
#include "aisf_trace/api/trace/span_context.h"
#include "aisf_trace/api/trace/status_code.h"
#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/nostd.h"
#include "aisf_trace/common/spin_lock_mutex.h"
#include "aisf_trace/common/timestamp.h"
#include "aisf_trace/sdk/resource.h"
#include "aisf_trace/sdk/trace/recordable.h"

namespace aisf_trace {
namespace sdk {
namespace trace {

class TracerImpl;

/// SpanImpl - SDK implementation of Span
class SpanImpl : public api::trace::Span, public Recordable {
public:
    /// Construct a span
    SpanImpl(const std::string& name,
             const api::trace::SpanContext& context,
             const api::trace::SpanContext& parent_context,
             const std::shared_ptr<TracerImpl>& tracer,
             const api::trace::StartSpanOptions& options);

    /// Copy constructor for creating clones for export
    SpanImpl(const SpanImpl& other);

    /// Destructor
    ~SpanImpl() override;

    // Span interface implementation
    void SetAttribute(const std::string& key,
                      const common::AttributeValue& value) override;

    void AddEvent(const std::string& name) override;
    void AddEvent(const std::string& name,
                  const common::Timestamp& timestamp) override;
    void AddEvent(const std::string& name,
                  const common::AttributeMap& attributes) override;
    void AddEvent(const std::string& name,
                  const common::Timestamp& timestamp,
                  const common::AttributeMap& attributes) override;

    void SetStatus(api::trace::StatusCode code, const std::string& description = "") override;
    void SetStatus(const api::trace::Status& status) override;

    void SetName(const std::string& name) override;

    api::trace::SpanContext GetContext() const override { return context_; }

    bool IsRecording() const override { return recording_.load(); }

    void End(const api::trace::EndSpanOptions& options = api::trace::EndSpanOptions()) override;

    void SetSpanKind(api::trace::StartSpanOptions::SpanKind kind) override;
    void AddLink(const api::trace::Link& link) override;

    void RecordException(const std::string& exception_type,
                         const std::string& exception_message) override;
    void RecordException(const std::string& exception_type,
                         const std::string& exception_message,
                         const std::string& stack_trace) override;

    // Recordable interface implementation
    void SetIdentity(const api::trace::SpanContext& span_context,
                     const api::trace::SpanId& parent_span_id) override;
    void SetStartTime(const common::Timestamp& start_time) override;
    void SetEndTime(const common::Timestamp& end_time) override;
    void SetAttributes(const common::AttributeMap& attributes) override;
    void SetTraceFlags(const api::trace::TraceFlags& flags) override;
    void SetResource(const Resource& resource) override;
    void SetInstrumentationScope(const std::string& name,
                                 const std::string& version,
                                 const std::string& schema_url) override;

    /// Get the span name
    const std::string& GetName() const { return name_; }

    /// Get the parent span context
    const api::trace::SpanContext& GetParentContext() const { return parent_context_; }

    /// Get the start time
    common::Timestamp GetStartTime() const { return start_time_; }

    /// Get the end time
    common::Timestamp GetEndTime() const { return end_time_; }

    /// Get the status
    const api::trace::Status& GetStatus() const { return status_; }

    /// Get the span kind
    api::trace::StartSpanOptions::SpanKind GetSpanKind() const { return span_kind_; }

    /// Get the events
    const std::vector<api::trace::Event>& GetEvents() const { return events_; }

    /// Get the links
    const std::vector<api::trace::Link>& GetLinks() const { return links_; }

    /// Get the attributes
    const common::AttributeMap& GetAttributes() const { return attributes_; }

    /// Get the resource
    const Resource& GetResource() const { return resource_; }

    /// Get the instrumentation scope
    const std::string& GetInstrumentationScopeName() const { return instrumentation_scope_name_; }
    const std::string& GetInstrumentationScopeVersion() const { return instrumentation_scope_version_; }
    const std::string& GetInstrumentationScopeSchemaUrl() const { return instrumentation_scope_schema_url_; }

    /// Check if the span has ended
    bool HasEnded() const { return has_ended_.load(); }

    /// Get SpanImpl for serialization
    const SpanImpl* GetSpanImpl() const override { return this; }

private:
    std::string name_;
    api::trace::SpanContext context_;
    api::trace::SpanContext parent_context_;
    std::weak_ptr<TracerImpl> tracer_;

    common::Timestamp start_time_;
    common::Timestamp end_time_;
    api::trace::Status status_;
    api::trace::StartSpanOptions::SpanKind span_kind_;

    common::AttributeMap attributes_;
    std::vector<api::trace::Event> events_;
    std::vector<api::trace::Link> links_;

    Resource resource_;
    std::string instrumentation_scope_name_;
    std::string instrumentation_scope_version_;
    std::string instrumentation_scope_schema_url_;

    std::atomic<bool> recording_;
    std::atomic<bool> has_ended_;
    mutable common::SpinLockMutex lock_;
};

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_TRACE_SPAN_H