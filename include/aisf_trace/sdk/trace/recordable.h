#ifndef AISF_TRACE_SDK_TRACE_RECORDABLE_H
#define AISF_TRACE_SDK_TRACE_RECORDABLE_H

#include "aisf_trace/api/trace/span.h"
#include "aisf_trace/api/trace/span_context.h"
#include "aisf_trace/api/trace/status_code.h"
#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/timestamp.h"

namespace aisf_trace {
namespace sdk {

// Forward declaration
class Resource;

namespace trace {

// Forward declaration
class SpanImpl;

/// Recordable - Interface for recording span data
/// This is the interface that exporters use to access span data
class Recordable {
public:
    virtual ~Recordable() = default;

    /// Set the span context
    virtual void SetIdentity(const api::trace::SpanContext& span_context,
                             const api::trace::SpanId& parent_span_id) = 0;

    /// Set the span name
    virtual void SetName(const std::string& name) = 0;

    /// Set the span kind
    virtual void SetSpanKind(api::trace::StartSpanOptions::SpanKind span_kind) = 0;

    /// Set the start timestamp
    virtual void SetStartTime(const common::Timestamp& start_time) = 0;

    /// Set the end timestamp
    virtual void SetEndTime(const common::Timestamp& end_time) = 0;

    /// Set a single attribute
    virtual void SetAttribute(const std::string& key,
                              const common::AttributeValue& value) = 0;

    /// Set multiple attributes
    virtual void SetAttributes(const common::AttributeMap& attributes) = 0;

    /// Add an event
    virtual void AddEvent(const std::string& name,
                          const common::Timestamp& timestamp,
                          const common::AttributeMap& attributes) = 0;

    /// Add a link
    virtual void AddLink(const api::trace::Link& link) = 0;

    /// Set the status
    virtual void SetStatus(const api::trace::Status& status) = 0;

    /// Set the trace flags
    virtual void SetTraceFlags(const api::trace::TraceFlags& flags) = 0;

    /// Set the resource
    virtual void SetResource(const sdk::Resource& resource) = 0;

    /// Set the instrumentation scope
    virtual void SetInstrumentationScope(const std::string& name,
                                         const std::string& version,
                                         const std::string& schema_url) = 0;

    /// Get the span data for serialization (returns nullptr if not a SpanImpl)
    virtual const sdk::trace::SpanImpl* GetSpanImpl() const { return nullptr; }
};

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_TRACE_RECORDABLE_H