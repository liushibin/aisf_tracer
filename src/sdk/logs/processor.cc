#include "aisf_trace/sdk/logs/processor.h"
#include "aisf_trace/sdk/logs/exporter.h"

namespace aisf_trace {
namespace sdk {
namespace logs {

SimpleLogRecordProcessor::SimpleLogRecordProcessor(std::unique_ptr<LogRecordExporter> exporter)
    : exporter_(std::move(exporter)) {}

SimpleLogRecordProcessor::~SimpleLogRecordProcessor() {
    Shutdown();
}

void SimpleLogRecordProcessor::OnEmit(const api::logs::LogRecord& record) {
    if (shutdown_.load() || !exporter_) {
        return;
    }

    // Export synchronously
    // In a real implementation, we would convert record to the proper format
    (void)record;
}

bool SimpleLogRecordProcessor::ForceFlush(std::chrono::microseconds timeout) {
    (void)timeout;
    return true;
}

bool SimpleLogRecordProcessor::Shutdown(std::chrono::microseconds timeout) {
    if (shutdown_.exchange(true)) {
        return true;
    }

    if (exporter_) {
        return exporter_->Shutdown(timeout);
    }
    return true;
}

// BatchLogRecordProcessor implementation
class BatchLogRecordProcessor::Impl {
public:
    Impl(std::unique_ptr<LogRecordExporter> exporter, const BatchLogRecordProcessorOptions& options)
        : exporter_(std::move(exporter)), options_(options) {}

    std::unique_ptr<LogRecordExporter> exporter_;
    BatchLogRecordProcessorOptions options_;
    std::atomic<bool> shutdown_{false};
};

BatchLogRecordProcessor::BatchLogRecordProcessor(std::unique_ptr<LogRecordExporter> exporter)
    : BatchLogRecordProcessor(std::move(exporter), BatchLogRecordProcessorOptions()) {}

BatchLogRecordProcessor::BatchLogRecordProcessor(
    std::unique_ptr<LogRecordExporter> exporter,
    const BatchLogRecordProcessorOptions& options)
    : impl_(new Impl(std::move(exporter), options)) {}

BatchLogRecordProcessor::~BatchLogRecordProcessor() {
    Shutdown();
}

void BatchLogRecordProcessor::OnEmit(const api::logs::LogRecord& record) {
    if (impl_->shutdown_.load()) {
        return;
    }

    // Add to batch queue
    (void)record;
}

bool BatchLogRecordProcessor::ForceFlush(std::chrono::microseconds timeout) {
    (void)timeout;
    return true;
}

bool BatchLogRecordProcessor::Shutdown(std::chrono::microseconds timeout) {
    if (impl_->shutdown_.exchange(true)) {
        return true;
    }

    if (impl_->exporter_) {
        return impl_->exporter_->Shutdown(timeout);
    }
    return true;
}

}  // namespace logs
}  // namespace sdk
}  // namespace aisf_trace