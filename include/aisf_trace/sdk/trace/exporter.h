#ifndef AISF_TRACE_SDK_TRACE_EXPORTER_H
#define AISF_TRACE_SDK_TRACE_EXPORTER_H

#include <chrono>
#include <memory>
#include <vector>

#include "aisf_trace/sdk/trace/recordable.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace sdk {
namespace trace {

/// ExportResult - Result of an export operation
enum class ExportResult {
    kSuccess = 0,
    kFailure = 1,
    kTimeout = 2,
    kShutdown = 3
};

/// SpanExporter - Interface for exporting spans
/// Implementations send span data to a backend (e.g., OTLP collector)
class SpanExporter {
public:
    virtual ~SpanExporter() = default;

    /// Create a new recordable
    /// @return A unique pointer to a new Recordable instance
    virtual std::unique_ptr<Recordable> MakeRecordable() = 0;

    /// Export a batch of spans
    /// @param spans The spans to export
    /// @return The result of the export operation
    virtual ExportResult Export(
        const nostd::span<std::unique_ptr<Recordable>>& spans) = 0;

    /// Force flush any buffered spans
    /// @param timeout Maximum time to wait
    /// @return true if flush succeeded
    virtual bool ForceFlush(std::chrono::microseconds timeout =
                            std::chrono::microseconds::max()) = 0;

    /// Shutdown the exporter
    /// @param timeout Maximum time to wait
    /// @return true if shutdown succeeded
    virtual bool Shutdown(std::chrono::microseconds timeout =
                          std::chrono::microseconds::max()) = 0;
};

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_TRACE_EXPORTER_H