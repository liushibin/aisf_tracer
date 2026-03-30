#ifndef AISF_TRACE_PROPAGATION_W3C_TRACE_CONTEXT_H
#define AISF_TRACE_PROPAGATION_W3C_TRACE_CONTEXT_H

#include <memory>
#include <string>

#include "aisf_trace/api/trace/span_context.h"
#include "aisf_trace/api/trace/trace_flags.h"
#include "aisf_trace/api/trace/trace_id.h"
#include "aisf_trace/api/trace/trace_state.h"
#include "aisf_trace/propagation/text_map_propagator.h"

namespace aisf_trace {
namespace propagation {

/// W3CTraceContextPropagator - Implements W3C Trace Context propagation
/// See: https://www.w3.org/TR/trace-context/
class W3CTraceContextPropagator : public TextMapPropagator {
public:
    W3CTraceContextPropagator() = default;
    ~W3CTraceContextPropagator() override = default;

    /// Inject trace context into a carrier
    /// Sets the 'traceparent' and 'tracestate' headers
    void Inject(const context::Context& context,
                TextMapCarrier& carrier) override;

    /// Extract trace context from a carrier
    /// Reads the 'traceparent' and 'tracestate' headers
    context::Context Extract(const context::Context& context,
                             const TextMapCarrier& carrier) override;

    /// Get the fields this propagator uses
    std::string Fields() const override {
        return "traceparent,tracestate";
    }

    /// Parse a traceparent header value
    /// Format: version-trace-id-parent-id-trace-flags
    /// Example: 00-0af7651916cd43dd8448eb211c80319c-b7ad6b7169203331-01
    static bool ParseTraceParent(const std::string& traceparent,
                                 api::trace::TraceId& trace_id,
                                 api::trace::SpanId& span_id,
                                 api::trace::TraceFlags& trace_flags);

    /// Create a traceparent header value
    static std::string CreateTraceParent(const api::trace::TraceId& trace_id,
                                         const api::trace::SpanId& span_id,
                                         const api::trace::TraceFlags& trace_flags);

    /// Parse a tracestate header value
    static api::trace::TraceState ParseTraceState(const std::string& tracestate);

    /// Create a tracestate header value
    static std::string CreateTraceState(const api::trace::TraceState& trace_state);

private:
    static constexpr const char* kTraceParentHeader = "traceparent";
    static constexpr const char* kTraceStateHeader = "tracestate";
    static constexpr const char* kVersion = "00";
};

}  // namespace propagation
}  // namespace aisf_trace

#endif  // AISF_TRACE_PROPAGATION_W3C_TRACE_CONTEXT_H