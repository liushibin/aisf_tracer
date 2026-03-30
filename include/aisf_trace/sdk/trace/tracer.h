#ifndef AISF_TRACE_SDK_TRACE_TRACER_H
#define AISF_TRACE_SDK_TRACE_TRACER_H

#include <memory>
#include <string>
#include <vector>

#include "aisf_trace/api/trace/tracer.h"
#include "aisf_trace/common/nostd.h"
#include "aisf_trace/sdk/trace/processor.h"
#include "aisf_trace/sdk/resource.h"
#include "aisf_trace/sdk/trace/sampler.h"

namespace aisf_trace {
namespace sdk {
namespace trace {

// Forward declaration
class TracerProviderImpl;
class SpanImpl;

/// TracerImpl - SDK implementation of Tracer
class TracerImpl : public api::trace::Tracer {
public:
    /// Construct a tracer
    /// @param provider The tracer provider that owns this tracer
    /// @param name The instrumentation library name
    /// @param version The instrumentation library version
    /// @param schema_url The schema URL
    TracerImpl(std::weak_ptr<TracerProviderImpl> provider,
               const std::string& name,
               const std::string& version = "",
               const std::string& schema_url = "");

    /// Start a new span
    nostd::shared_ptr<api::trace::Span> StartSpan(
        const std::string& name,
        const api::trace::StartSpanOptions& options = api::trace::StartSpanOptions()) override;

    /// Get the instrumentation library name
    const std::string& GetName() const override { return name_; }

    /// Get the instrumentation library version
    const std::string& GetVersion() const override { return version_; }

    /// Get the schema URL
    const std::string& GetSchemaUrl() const override { return schema_url_; }

    /// Get the processors from the provider
    std::vector<SpanProcessor*> GetProcessors() const;

    /// Called when a span ends - notify processors
    void OnSpanEnd(const std::shared_ptr<SpanImpl>& span);

private:
    std::weak_ptr<TracerProviderImpl> provider_;
    std::string name_;
    std::string version_;
    std::string schema_url_;
};

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_TRACE_TRACER_H