#ifndef AISF_TRACE_API_TRACE_START_SPAN_OPTIONS_H
#define AISF_TRACE_API_TRACE_START_SPAN_OPTIONS_H

#include "aisf_trace/api/trace/span_context.h"
#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/timestamp.h"

#include <vector>

namespace aisf_trace {
namespace api {
namespace trace {

/// Forward declarations
class Span;

/// Link - A link from one span to another
struct Link {
    SpanContext context;
    common::AttributeMap attributes;

    Link() = default;
    explicit Link(const SpanContext& ctx) : context(ctx) {}
    Link(const SpanContext& ctx, const common::AttributeMap& attrs)
        : context(ctx), attributes(attrs) {}
};

/// StartSpanOptions - Options for starting a new span
struct StartSpanOptions {
    /// The start time of the span (default: current time)
    common::Timestamp start_time;

    /// The parent span context (if any)
    /// If not set and there's a current span, that will be used as parent
    SpanContext parent;

    /// Links to other spans
    std::vector<Link> links;

    /// Attributes to set on span creation
    common::AttributeMap attributes;

    /// Whether this span should be a root span (ignore current span)
    bool root_span = false;

    /// Kind of span (server, client, producer, consumer, internal)
    enum class SpanKind {
        kInternal,  // Internal span (default)
        kServer,    // Server span (receiving a request)
        kClient,    // Client span (making a request)
        kProducer,  // Producer span (producing a message)
        kConsumer   // Consumer span (consuming a message)
    } kind = SpanKind::kInternal;

    StartSpanOptions() = default;
};

}  // namespace trace
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_TRACE_START_SPAN_OPTIONS_H