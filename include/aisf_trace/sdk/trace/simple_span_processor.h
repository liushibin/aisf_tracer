#ifndef AISF_TRACE_SDK_TRACE_SIMPLE_SPAN_PROCESSOR_H
#define AISF_TRACE_SDK_TRACE_SIMPLE_SPAN_PROCESSOR_H

#include <atomic>
#include <chrono>
#include <memory>

#include "aisf_trace/sdk/trace/exporter.h"
#include "aisf_trace/sdk/trace/processor.h"

namespace aisf_trace {
namespace sdk {
namespace trace {

/// SimpleSpanProcessor - A processor that exports spans synchronously
/// This processor immediately exports each span when it ends.
/// Use for development/testing; use BatchSpanProcessor for production.
class SimpleSpanProcessor : public SpanProcessor {
public:
    /// Construct with an exporter
    explicit SimpleSpanProcessor(std::unique_ptr<SpanExporter> exporter);

    /// Destructor
    ~SimpleSpanProcessor() override;

    /// Called when a span starts (no-op for this processor)
    void OnStart(const api::trace::Span& span,
                 const api::trace::SpanContext& parent_context) override {
        (void)span;
        (void)parent_context;
    }

    /// Called when a span ends - exports the span immediately
    void OnEnd(std::unique_ptr<Recordable> span) override;

    /// Force flush (no-op - spans are already exported)
    bool ForceFlush(std::chrono::microseconds timeout =
                    std::chrono::microseconds::max()) override;

    /// Shutdown the exporter
    bool Shutdown(std::chrono::microseconds timeout =
                  std::chrono::microseconds::max()) override;

    /// Set a new exporter
    void SetExporter(std::unique_ptr<SpanExporter> exporter) override;

private:
    std::unique_ptr<SpanExporter> exporter_;
    std::atomic<bool> shutdown_{false};
};

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_TRACE_SIMPLE_SPAN_PROCESSOR_H