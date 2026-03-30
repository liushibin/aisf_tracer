#ifndef AISF_TRACE_SDK_LOGS_PROCESSOR_H
#define AISF_TRACE_SDK_LOGS_PROCESSOR_H

#include <atomic>
#include <chrono>
#include <memory>

#include "aisf_trace/api/logs/log_record.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace sdk {
namespace logs {

// Forward declarations
class LogRecordExporter;

/// LogRecordProcessor - Interface for processing log records
class LogRecordProcessor {
public:
    virtual ~LogRecordProcessor() = default;

    /// Called when a log record is emitted
    virtual void OnEmit(const api::logs::LogRecord& record) = 0;

    /// Force flush
    virtual bool ForceFlush(std::chrono::microseconds timeout = std::chrono::microseconds::max()) = 0;

    /// Shutdown
    virtual bool Shutdown(std::chrono::microseconds timeout = std::chrono::microseconds::max()) = 0;
};

/// SimpleLogRecordProcessor - A processor that exports logs synchronously
class SimpleLogRecordProcessor : public LogRecordProcessor {
public:
    explicit SimpleLogRecordProcessor(std::unique_ptr<LogRecordExporter> exporter);
    ~SimpleLogRecordProcessor() override;

    void OnEmit(const api::logs::LogRecord& record) override;
    bool ForceFlush(std::chrono::microseconds timeout = std::chrono::microseconds::max()) override;
    bool Shutdown(std::chrono::microseconds timeout = std::chrono::microseconds::max()) override;

private:
    std::unique_ptr<LogRecordExporter> exporter_;
    std::atomic<bool> shutdown_{false};
};

/// BatchLogRecordProcessorOptions - Options for batch processor
struct BatchLogRecordProcessorOptions {
    size_t max_queue_size = 2048;
    std::chrono::milliseconds schedule_delay{1000};
    size_t max_export_batch_size = 512;
    std::chrono::milliseconds export_timeout{30000};
};

/// BatchLogRecordProcessor - A processor that exports logs in batches
class BatchLogRecordProcessor : public LogRecordProcessor {
public:
    explicit BatchLogRecordProcessor(std::unique_ptr<LogRecordExporter> exporter);
    BatchLogRecordProcessor(std::unique_ptr<LogRecordExporter> exporter,
                            const BatchLogRecordProcessorOptions& options);
    ~BatchLogRecordProcessor() override;

    void OnEmit(const api::logs::LogRecord& record) override;
    bool ForceFlush(std::chrono::microseconds timeout = std::chrono::microseconds::max()) override;
    bool Shutdown(std::chrono::microseconds timeout = std::chrono::microseconds::max()) override;

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

}  // namespace logs
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_LOGS_PROCESSOR_H