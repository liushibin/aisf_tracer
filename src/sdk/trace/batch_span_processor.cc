#include "aisf_trace/sdk/trace/batch_span_processor.h"

#include <algorithm>

namespace aisf_trace {
namespace sdk {
namespace trace {

BatchSpanProcessor::BatchSpanProcessor(std::unique_ptr<SpanExporter> exporter)
    : BatchSpanProcessor(std::move(exporter), BatchSpanProcessorOptions()) {}

BatchSpanProcessor::BatchSpanProcessor(std::unique_ptr<SpanExporter> exporter,
                                       const BatchSpanProcessorOptions& options)
    : exporter_(std::move(exporter)),
      options_(options),
      buffer_(options.max_queue_size) {
    // Start the background worker thread
    worker_thread_ = std::thread(&BatchSpanProcessor::DoBackgroundWork, this);
}

BatchSpanProcessor::~BatchSpanProcessor() {
    Shutdown();
}

void BatchSpanProcessor::OnEnd(std::unique_ptr<Recordable> span) {
    if (shutdown_.load()) {
        return;
    }

    // Add the span to the buffer
    if (span) {
        buffer_.Push(std::move(span));
    }

    // Signal that we have data
    cv_.notify_one();
}

void BatchSpanProcessor::DoBackgroundWork() {
    while (!IsShutdown()) {
        std::unique_lock<std::mutex> lock(cv_mutex_);

        // Wait for data or timeout
        cv_.wait_for(lock, options_.schedule_delay, [this] {
            return force_flush_.load() || IsShutdown() || !buffer_.IsEmpty();
        });

        if (IsShutdown() && buffer_.IsEmpty()) {
            break;
        }

        lock.unlock();
        ExportBatch();

        if (force_flush_.load()) {
            // Notify that flush is complete
            force_flush_.store(false);
            flush_cv_.notify_all();
        }
    }
}

void BatchSpanProcessor::ExportBatch() {
    std::vector<std::unique_ptr<Recordable>> spans;

    // Extract spans from buffer
    size_t count = buffer_.Extract(spans, options_.max_export_batch_size);

    if (count == 0) {
        return;
    }

    if (exporter_) {
        // Convert to span for export
        nostd::span<std::unique_ptr<Recordable>> span_view(spans.data(), spans.size());
        auto result = exporter_->Export(span_view);

        // Handle export result
        if (result != ExportResult::kSuccess) {
            // Log error or retry
        }
    }
}

bool BatchSpanProcessor::ForceFlush(std::chrono::microseconds timeout) {
    if (shutdown_.load()) {
        return false;
    }

    // Signal flush
    force_flush_.store(true);
    cv_.notify_one();

    // Wait for flush to complete
    std::unique_lock<std::mutex> lock(flush_mutex_);
    return flush_cv_.wait_for(lock, timeout, [this] {
        return !force_flush_.load();
    });
}

bool BatchSpanProcessor::Shutdown(std::chrono::microseconds timeout) {
    if (shutdown_.exchange(true)) {
        return true;  // Already shutdown
    }

    // Signal worker to stop
    cv_.notify_one();

    // Wait for worker thread to finish
    if (worker_thread_.joinable()) {
        worker_thread_.join();
    }

    // Final export
    ExportBatch();

    if (exporter_) {
        return exporter_->Shutdown(timeout);
    }
    return true;
}

bool BatchSpanProcessor::IsShutdown() const {
    return shutdown_.load();
}

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace