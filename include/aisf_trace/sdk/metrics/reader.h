#ifndef AISF_TRACE_SDK_METRICS_READER_H
#define AISF_TRACE_SDK_METRICS_READER_H

#include <chrono>
#include <memory>

#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace sdk {
namespace metrics {

// Forward declarations
class MetricData;

/// MetricReader - Interface for reading metrics from the SDK
class MetricReader {
public:
    virtual ~MetricReader() = default;

    /// Called when a metric is produced
    /// @param data The metric data
    virtual void OnMetricData(const MetricData& data) = 0;

    /// Force flush
    virtual bool ForceFlush(std::chrono::microseconds timeout = std::chrono::microseconds::max()) = 0;

    /// Shutdown
    virtual bool Shutdown(std::chrono::microseconds timeout = std::chrono::microseconds::max()) = 0;
};

/// PeriodicExportingMetricReaderOptions - Options for periodic exporting reader
struct PeriodicExportingMetricReaderOptions {
    std::chrono::milliseconds export_interval{60000};  // 1 minute
    std::chrono::milliseconds export_timeout{30000};   // 30 seconds
};

}  // namespace metrics
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_METRICS_READER_H