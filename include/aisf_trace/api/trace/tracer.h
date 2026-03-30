#ifndef AISF_TRACE_API_TRACE_TRACER_H
#define AISF_TRACE_API_TRACE_TRACER_H

#include <string>

#include "aisf_trace/api/trace/span.h"
#include "aisf_trace/api/trace/start_span_options.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace api {
namespace trace {

/// Tracer - Interface for creating spans
/// A tracer is associated with a specific instrumentation library (name + version)
class Tracer {
public:
    virtual ~Tracer() = default;

    /// Start a new span
    /// @param name The name of the span
    /// @param options Options for the span (parent, links, attributes, etc.)
    /// @return A shared pointer to the created span
    virtual nostd::shared_ptr<Span> StartSpan(
        const std::string& name,
        const StartSpanOptions& options = StartSpanOptions()) = 0;

    /// Start a root span (no parent)
    /// @param name The name of the span
    /// @param options Options for the span
    /// @return A shared pointer to the created span
    virtual nostd::shared_ptr<Span> StartRootSpan(
        const std::string& name,
        const StartSpanOptions& options = StartSpanOptions()) {
        StartSpanOptions root_options = options;
        root_options.root_span = true;
        return StartSpan(name, root_options);
    }

    /// Get the instrumentation library name
    /// @return The name of the instrumentation library
    virtual const std::string& GetName() const = 0;

    /// Get the instrumentation library version
    /// @return The version of the instrumentation library
    virtual const std::string& GetVersion() const = 0;

    /// Get the schema URL
    /// @return The schema URL for this tracer's spans
    virtual const std::string& GetSchemaUrl() const = 0;
};

}  // namespace trace
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_TRACE_TRACER_H