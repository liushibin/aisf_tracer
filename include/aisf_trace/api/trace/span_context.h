#ifndef AISF_TRACE_API_TRACE_SPAN_CONTEXT_H
#define AISF_TRACE_API_TRACE_SPAN_CONTEXT_H

#include "aisf_trace/api/trace/span_id.h"
#include "aisf_trace/api/trace/trace_flags.h"
#include "aisf_trace/api/trace/trace_id.h"
#include "aisf_trace/api/trace/trace_state.h"

namespace aisf_trace {
namespace api {
namespace trace {

/// SpanContext - Immutable context that identifies a span
/// Contains: trace_id, span_id, trace_flags, trace_state, and is_remote flag
class SpanContext {
public:
    /// Default constructor creates an invalid span context
    SpanContext()
        : trace_id_(),
          span_id_(),
          trace_flags_(),
          trace_state_(),
          is_remote_(false) {}

    /// Construct a span context with the given values
    SpanContext(const TraceId& trace_id,
                const SpanId& span_id,
                const TraceFlags& trace_flags,
                bool is_remote = false)
        : trace_id_(trace_id),
          span_id_(span_id),
          trace_flags_(trace_flags),
          trace_state_(),
          is_remote_(is_remote) {}

    /// Construct a span context with trace state
    SpanContext(const TraceId& trace_id,
                const SpanId& span_id,
                const TraceFlags& trace_flags,
                const TraceState& trace_state,
                bool is_remote = false)
        : trace_id_(trace_id),
          span_id_(span_id),
          trace_flags_(trace_flags),
          trace_state_(trace_state),
          is_remote_(is_remote) {}

    /// Get the trace ID
    const TraceId& GetTraceId() const { return trace_id_; }

    /// Get the span ID
    const SpanId& GetSpanId() const { return span_id_; }

    /// Get the trace flags
    const TraceFlags& GetTraceFlags() const { return trace_flags_; }

    /// Get the trace state
    const TraceState& GetTraceState() const { return trace_state_; }

    /// Check if this context was propagated from a remote parent
    bool IsRemote() const { return is_remote_; }

    /// Check if this is a valid span context (has valid trace_id and span_id)
    bool IsValid() const {
        return trace_id_.IsValid() && span_id_.IsValid();
    }

    /// Check if the trace is sampled
    bool IsSampled() const {
        return trace_flags_.IsSampled();
    }

    /// Create a copy with is_remote flag set
    SpanContext WithRemote(bool is_remote) const {
        return SpanContext(trace_id_, span_id_, trace_flags_, trace_state_, is_remote);
    }

    /// Comparison operators
    bool operator==(const SpanContext& other) const {
        return trace_id_ == other.trace_id_ &&
               span_id_ == other.span_id_ &&
               trace_flags_ == other.trace_flags_;
    }

    bool operator!=(const SpanContext& other) const {
        return !(*this == other);
    }

    /// Create an invalid (empty) span context
    static SpanContext GetInvalid() {
        return SpanContext();
    }

private:
    class trace::TraceId trace_id_;
    class trace::SpanId span_id_;
    class trace::TraceFlags trace_flags_;
    class trace::TraceState trace_state_;
    bool is_remote_;
};

}  // namespace trace
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_TRACE_SPAN_CONTEXT_H