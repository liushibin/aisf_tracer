#ifndef AISF_TRACE_SDK_TRACE_PROCESSOR_H
#define AISF_TRACE_SDK_TRACE_PROCESSOR_H

#include <chrono>
#include <memory>

#include "aisf_trace/api/trace/span.h"
#include "aisf_trace/api/trace/span_context.h"
#include "aisf_trace/api/trace/start_span_options.h"
#include "aisf_trace/common/nostd.h"
#include "aisf_trace/sdk/trace/recordable.h"

namespace aisf_trace {
namespace sdk {
namespace trace {

// Forward declaration
class SpanExporter;

/// SpanProcessor - Interface for processing spans
/// Processors are called when spans start and end
class SpanProcessor {
public:
    virtual ~SpanProcessor() = default;

    /// Called when a span starts
    /// @param span The span that started
    /// @param parent_context The parent span context
    virtual void OnStart(const api::trace::Span& span,
                         const api::trace::SpanContext& parent_context) = 0;

    /// Called when a span ends
    /// @param span The span that ended (ownership is transferred to processor)
    virtual void OnEnd(std::unique_ptr<Recordable> span) = 0;

    /// Called when a span is sampled
    /// @param span The span that was sampled
    /// @param parent_context The parent span context
    /// @param links Links associated with the span
    /// @return true if the span should be recorded
    virtual bool IsSampled(const api::trace::Span& span,
                           const api::trace::SpanContext& parent_context,
                           const std::vector<api::trace::Link>& links) {
        (void)span;
        (void)parent_context;
        (void)links;
        return true;
    }

    /// Force flush any buffered spans
    /// @param timeout Maximum time to wait
    /// @return true if flush succeeded
    virtual bool ForceFlush(std::chrono::microseconds timeout =
                            std::chrono::microseconds::max()) = 0;

    /// Shutdown the processor
    /// @param timeout Maximum time to wait
    /// @return true if shutdown succeeded
    virtual bool Shutdown(std::chrono::microseconds timeout =
                          std::chrono::microseconds::max()) = 0;

    /// Set the exporter
    /// @param exporter The exporter to use
    virtual void SetExporter(std::unique_ptr<SpanExporter> exporter) {
        (void)exporter;
    }
};

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_TRACE_PROCESSOR_H