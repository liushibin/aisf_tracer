#include "aisf_trace/sdk/trace/simple_span_processor.h"

namespace aisf_trace {
namespace sdk {
namespace trace {

SimpleSpanProcessor::SimpleSpanProcessor(std::unique_ptr<SpanExporter> exporter)
    : exporter_(std::move(exporter)) {}

SimpleSpanProcessor::~SimpleSpanProcessor() {
    Shutdown();
}

void SimpleSpanProcessor::OnEnd(std::unique_ptr<Recordable> span) {
    if (shutdown_.load() || !exporter_ || !span) {
        return;
    }

    // Create a vector with a single span and export synchronously
    std::vector<std::unique_ptr<Recordable>> spans;
    spans.push_back(std::move(span));

    nostd::span<std::unique_ptr<Recordable>> span_view(spans.data(), spans.size());
    exporter_->Export(span_view);
}

bool SimpleSpanProcessor::ForceFlush(std::chrono::microseconds timeout) {
    (void)timeout;
    // Simple processor doesn't buffer, so nothing to flush
    return true;
}

bool SimpleSpanProcessor::Shutdown(std::chrono::microseconds timeout) {
    if (shutdown_.exchange(true)) {
        return true;  // Already shutdown
    }

    if (exporter_) {
        return exporter_->Shutdown(timeout);
    }
    return true;
}

void SimpleSpanProcessor::SetExporter(std::unique_ptr<SpanExporter> exporter) {
    exporter_ = std::move(exporter);
}

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace