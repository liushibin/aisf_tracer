#include "aisf_trace/propagation/w3c_trace_context.h"
#include "aisf_trace/api/context.h"
#include "aisf_trace/api/trace/span.h"

#include <sstream>

namespace aisf_trace {
namespace propagation {

void W3CTraceContextPropagator::Inject(const context::Context& context,
                                        TextMapCarrier& carrier) {
    // Get the current span from context
    auto span = context.GetValue<api::trace::Span>(context::Context::kSpanKey);
    if (!span) {
        return;
    }

    auto span_context = span->GetContext();
    if (!span_context.IsValid()) {
        return;
    }

    // Create traceparent header
    std::string traceparent = CreateTraceParent(
        span_context.GetTraceId(),
        span_context.GetSpanId(),
        span_context.GetTraceFlags());

    carrier.Set(kTraceParentHeader, traceparent);

    // Create tracestate header if not empty
    std::string tracestate = CreateTraceState(span_context.GetTraceState());
    if (!tracestate.empty()) {
        carrier.Set(kTraceStateHeader, tracestate);
    }
}

context::Context W3CTraceContextPropagator::Extract(const context::Context& context,
                                                     const TextMapCarrier& carrier) {
    std::string traceparent = carrier.Get(kTraceParentHeader);
    if (traceparent.empty()) {
        return context;
    }

    api::trace::TraceId trace_id;
    api::trace::SpanId span_id;
    api::trace::TraceFlags trace_flags;

    if (!ParseTraceParent(traceparent, trace_id, span_id, trace_flags)) {
        return context;
    }

    // Parse tracestate
    std::string tracestate = carrier.Get(kTraceStateHeader);
    auto ts = ParseTraceState(tracestate);

    // Create span context with is_remote = true
    api::trace::SpanContext span_context(trace_id, span_id, trace_flags, ts, true);

    // Store the span context in context
    // Note: We store the SpanContext directly, not a Span
    return context.WithValue<api::trace::SpanContext>(
        context::Context::kSpanKey,
        std::make_shared<api::trace::SpanContext>(span_context));
}

bool W3CTraceContextPropagator::ParseTraceParent(const std::string& traceparent,
                                                   api::trace::TraceId& trace_id,
                                                   api::trace::SpanId& span_id,
                                                   api::trace::TraceFlags& trace_flags) {
    // Expected format: version-traceid-spanid-flags
    // Example: 00-0af7651916cd43dd8448eb211c80319c-b7ad6b7169203331-01

    if (traceparent.length() != 55) {
        return false;
    }

    // Check version
    if (traceparent[0] != '0' || traceparent[1] != '0') {
        return false;
    }

    if (traceparent[2] != '-') {
        return false;
    }

    // Extract trace ID (32 hex chars)
    std::string trace_id_hex = traceparent.substr(3, 32);
    if (traceparent[35] != '-') {
        return false;
    }

    // Extract span ID (16 hex chars)
    std::string span_id_hex = traceparent.substr(36, 16);
    if (traceparent[52] != '-') {
        return false;
    }

    // Extract flags (2 hex chars)
    std::string flags_hex = traceparent.substr(53, 2);

    // Parse trace ID
    trace_id = api::trace::TraceId::FromHex(trace_id_hex);
    if (!trace_id.IsValid()) {
        return false;
    }

    // Parse span ID
    span_id = api::trace::SpanId::FromHex(span_id_hex);
    if (!span_id.IsValid()) {
        return false;
    }

    // Parse flags
    unsigned int flags_val = 0;
    for (char c : flags_hex) {
        flags_val <<= 4;
        if (c >= '0' && c <= '9') {
            flags_val |= (c - '0');
        } else if (c >= 'a' && c <= 'f') {
            flags_val |= (c - 'a' + 10);
        } else if (c >= 'A' && c <= 'F') {
            flags_val |= (c - 'A' + 10);
        } else {
            return false;
        }
    }

    trace_flags = api::trace::TraceFlags(static_cast<uint8_t>(flags_val));
    return true;
}

std::string W3CTraceContextPropagator::CreateTraceParent(
    const api::trace::TraceId& trace_id,
    const api::trace::SpanId& span_id,
    const api::trace::TraceFlags& trace_flags) {

    return std::string(kVersion) + "-" +
           trace_id.ToLowerBase16() + "-" +
           span_id.ToLowerBase16() + "-" +
           trace_flags.ToLowerBase16();
}

api::trace::TraceState W3CTraceContextPropagator::ParseTraceState(const std::string& tracestate) {
    return api::trace::TraceState::FromHeader(tracestate);
}

std::string W3CTraceContextPropagator::CreateTraceState(const api::trace::TraceState& trace_state) {
    return trace_state.ToHeader();
}

}  // namespace propagation
}  // namespace aisf_trace