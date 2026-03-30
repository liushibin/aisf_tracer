#ifndef AISF_TRACE_SDK_METRICS_EXPORTER_H
#define AISF_TRACE_SDK_METRICS_EXPORTER_H

#include <chrono>
#include <memory>
#include <vector>

#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace sdk {
namespace metrics {

// Forward declarations
class MetricData;

/// ExportResult - Result of a metric export operation
enum class MetricExportResult {
    kSuccess = 0,
    kFailure = 1,
    kTimeout = 2,
    kShutdown = 3
};

/// MetricExporter - Interface for exporting metrics
class MetricExporter {
public:
    virtual ~MetricExporter() = default;

    /// Export a batch of metrics
    /// @param metrics The metrics to export
    /// @return The result of the export
    virtual MetricExportResult Export(
        const nostd::span<MetricData>& metrics) = 0;

    /// Force flush
    virtual bool ForceFlush(std::chrono::microseconds timeout = std::chrono::microseconds::max()) = 0;

    /// Shutdown
    virtual bool Shutdown(std::chrono::microseconds timeout = std::chrono::microseconds::max()) = 0;
};

}  // namespace metrics
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_METRICS_EXPORTER_H