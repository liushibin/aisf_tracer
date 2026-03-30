#ifndef AISF_TRACE_SDK_TRACE_BATCH_SPAN_PROCESSOR_H
#define AISF_TRACE_SDK_TRACE_BATCH_SPAN_PROCESSOR_H

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

#include "aisf_trace/sdk/trace/exporter.h"
#include "aisf_trace/sdk/trace/processor.h"
#include "aisf_trace/common/circular_buffer.h"

namespace aisf_trace {
namespace sdk {
namespace trace {

/// BatchSpanProcessorOptions - Configuration options for BatchSpanProcessor
struct BatchSpanProcessorOptions {
    /// Maximum number of spans to buffer
    size_t max_queue_size = 2048;

    /// Maximum time to wait before exporting (milliseconds)
    std::chrono::milliseconds schedule_delay{5000};

    /// Maximum batch size for exports
    size_t max_export_batch_size = 512;

    /// Export timeout (milliseconds)
    std::chrono::milliseconds export_timeout{30000};
};

/// BatchSpanProcessor - A processor that exports spans in batches
/// This processor buffers spans and exports them periodically or when
/// the buffer reaches a certain size. Use for production deployments.
class BatchSpanProcessor : public SpanProcessor {
public:
    /// Construct with an exporter and default options
    explicit BatchSpanProcessor(std::unique_ptr<SpanExporter> exporter);

    /// Construct with an exporter and custom options
    BatchSpanProcessor(std::unique_ptr<SpanExporter> exporter,
                       const BatchSpanProcessorOptions& options);

    /// Destructor
    ~BatchSpanProcessor() override;

    /// Called when a span starts (no-op for this processor)
    void OnStart(const api::trace::Span& span,
                 const api::trace::SpanContext& parent_context) override {
        (void)span;
        (void)parent_context;
    }

    /// Called when a span ends - adds to the buffer
    void OnEnd(std::unique_ptr<Recordable> span) override;

    /// Force flush all buffered spans
    bool ForceFlush(std::chrono::microseconds timeout =
                    std::chrono::microseconds::max()) override;

    /// Shutdown the processor
    bool Shutdown(std::chrono::microseconds timeout =
                  std::chrono::microseconds::max()) override;

private:
    /// Worker thread function
    void DoBackgroundWork();

    /// Export a batch of spans
    void ExportBatch();

    /// Check if shutdown was requested
    bool IsShutdown() const;

    std::unique_ptr<SpanExporter> exporter_;
    BatchSpanProcessorOptions options_;

    // Buffer for spans
    common::CircularBuffer<std::unique_ptr<Recordable>> buffer_;

    // Synchronization
    std::mutex cv_mutex_;
    std::condition_variable cv_;
    std::atomic<bool> shutdown_{false};
    std::atomic<bool> force_flush_{false};
    std::thread worker_thread_;

    // Condition variable for flush completion
    std::mutex flush_mutex_;
    std::condition_variable flush_cv_;
};

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_TRACE_BATCH_SPAN_PROCESSOR_H