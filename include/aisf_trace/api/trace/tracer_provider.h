#ifndef AISF_TRACE_API_TRACE_TRACER_PROVIDER_H
#define AISF_TRACE_API_TRACE_TRACER_PROVIDER_H

#include <string>

#include "aisf_trace/api/trace/tracer.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace api {
namespace trace {

/// TracerProvider - Factory for creating Tracer instances
/// This is the main entry point for the tracing API
class TracerProvider {
public:
    virtual ~TracerProvider() = default;

    /// Get or create a tracer
    /// @param name The name of the instrumentation library
    /// @param version The version of the instrumentation library (optional)
    /// @param schema_url The schema URL (optional)
    /// @return A shared pointer to a Tracer instance
    virtual nostd::shared_ptr<Tracer> GetTracer(
        const std::string& name,
        const std::string& version = "",
        const std::string& schema_url = "") = 0;

    /// Force flush all pending spans
    /// @param timeout Maximum time to wait for flush to complete
    /// @return true if flush succeeded, false on timeout or error
    virtual bool ForceFlush(std::chrono::microseconds timeout = std::chrono::microseconds::max()) = 0;

    /// Shutdown the provider
    /// @param timeout Maximum time to wait for shutdown to complete
    /// @return true if shutdown succeeded, false on timeout or error
    virtual bool Shutdown(std::chrono::microseconds timeout = std::chrono::microseconds::max()) = 0;
};

}  // namespace trace
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_TRACE_TRACER_PROVIDER_H