#ifndef AISF_TRACE_SDK_LOGS_EXPORTER_H
#define AISF_TRACE_SDK_LOGS_EXPORTER_H

#include <chrono>
#include <memory>
#include <vector>

#include "aisf_trace/api/logs/log_record.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace sdk {
namespace logs {

/// ExportResult - Result of a log export operation
enum class LogExportResult {
    kSuccess = 0,
    kFailure = 1,
    kTimeout = 2,
    kShutdown = 3
};

/// LogRecordExporter - Interface for exporting log records
class LogRecordExporter {
public:
    virtual ~LogRecordExporter() = default;

    /// Export a batch of log records
    virtual LogExportResult Export(
        const nostd::span<api::logs::LogRecord>& records) = 0;

    /// Force flush
    virtual bool ForceFlush(std::chrono::microseconds timeout = std::chrono::microseconds::max()) = 0;

    /// Shutdown
    virtual bool Shutdown(std::chrono::microseconds timeout = std::chrono::microseconds::max()) = 0;
};

}  // namespace logs
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_LOGS_EXPORTER_H