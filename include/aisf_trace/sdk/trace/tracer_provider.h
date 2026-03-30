#ifndef AISF_TRACE_SDK_TRACE_TRACER_PROVIDER_H
#define AISF_TRACE_SDK_TRACE_TRACER_PROVIDER_H

#include <atomic>
#include <chrono>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "aisf_trace/api/trace/tracer_provider.h"
#include "aisf_trace/common/nostd.h"
#include "aisf_trace/common/spin_lock_mutex.h"
#include "aisf_trace/sdk/resource.h"
#include "aisf_trace/sdk/trace/processor.h"
#include "aisf_trace/sdk/trace/sampler.h"

namespace aisf_trace {
namespace sdk {
namespace trace {

/// TracerProviderOptions - Options for creating a TracerProvider
struct TracerProviderOptions {
    /// The resource to use for all spans
    Resource resource;

    /// The sampler to use for sampling decisions
    std::unique_ptr<Sampler> sampler;

    /// Whether to limit the number of spans in flight
    size_t max_span_count = 2048;

    /// TracerProviderOptions default constructor
    TracerProviderOptions() : resource(Resource::CreateDefault()) {
        sampler.reset(new AlwaysOnSampler());
    }
};

/// TracerProviderImpl - SDK implementation of TracerProvider
class TracerProviderImpl : public api::trace::TracerProvider,
                           public std::enable_shared_from_this<TracerProviderImpl> {
public:
    /// Construct with default options
    TracerProviderImpl();

    /// Construct with options
    explicit TracerProviderImpl(const TracerProviderOptions& options);

    /// Construct with a single processor
    explicit TracerProviderImpl(std::unique_ptr<SpanProcessor> processor);

    /// Construct with processors and options
    TracerProviderImpl(std::vector<std::unique_ptr<SpanProcessor>> processors,
                       const TracerProviderOptions& options);

    /// Destructor
    ~TracerProviderImpl() override;

    /// Get or create a tracer
    nostd::shared_ptr<api::trace::Tracer> GetTracer(
        const std::string& name,
        const std::string& version = "",
        const std::string& schema_url = "") override;

    /// Add a processor
    void AddProcessor(std::unique_ptr<SpanProcessor> processor);

    /// Get the resource
    const Resource& GetResource() const { return resource_; }

    /// Get the sampler
    const Sampler& GetSampler() const { return *sampler_; }

    /// Get the processors
    const std::vector<std::unique_ptr<SpanProcessor>>& GetProcessors() const { return processors_; }

    /// Force flush all processors
    bool ForceFlush(std::chrono::microseconds timeout = std::chrono::microseconds::max()) override;

    /// Shutdown all processors
    bool Shutdown(std::chrono::microseconds timeout = std::chrono::microseconds::max()) override;

private:
    Resource resource_;
    std::unique_ptr<Sampler> sampler_;
    std::vector<std::unique_ptr<SpanProcessor>> processors_;
    std::map<std::string, nostd::shared_ptr<api::trace::Tracer>> tracers_;
    mutable common::SpinLockMutex lock_;
    std::atomic<bool> shutdown_{false};
};

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_TRACE_TRACER_PROVIDER_H