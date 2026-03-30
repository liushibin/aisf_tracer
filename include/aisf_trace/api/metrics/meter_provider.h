#ifndef AISF_TRACE_API_METRICS_METER_PROVIDER_H
#define AISF_TRACE_API_METRICS_METER_PROVIDER_H

#include <chrono>
#include <string>

#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace api {
namespace metrics {

// Forward declarations
class Meter;

/// MeterProvider - Factory for creating Meter instances
/// This is the main entry point for the metrics API
class MeterProvider {
public:
    virtual ~MeterProvider() = default;

    /// Get or create a meter
    /// @param name The name of the instrumentation library
    /// @param version The version of the instrumentation library (optional)
    /// @param schema_url The schema URL (optional)
    /// @return A shared pointer to a Meter instance
    virtual nostd::shared_ptr<Meter> GetMeter(
        const std::string& name,
        const std::string& version = "",
        const std::string& schema_url = "") = 0;

    /// Force flush all pending metrics
    /// @param timeout Maximum time to wait for flush to complete
    /// @return true if flush succeeded, false on timeout or error
    virtual bool ForceFlush(std::chrono::microseconds timeout = std::chrono::microseconds::max()) = 0;

    /// Shutdown the provider
    /// @param timeout Maximum time to wait for shutdown to complete
    /// @return true if shutdown succeeded, false on timeout or error
    virtual bool Shutdown(std::chrono::microseconds timeout = std::chrono::microseconds::max()) = 0;
};

}  // namespace metrics
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_METRICS_METER_PROVIDER_H