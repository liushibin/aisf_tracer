#include "aisf_trace/sdk/trace/tracer_provider.h"

#include <memory>

#include "aisf_trace/sdk/trace/tracer.h"

namespace aisf_trace {
namespace sdk {
namespace trace {

TracerProviderImpl::TracerProviderImpl()
    : resource_(Resource::CreateDefault()),
      sampler_(new AlwaysOnSampler()) {}

TracerProviderImpl::TracerProviderImpl(const TracerProviderOptions& options)
    : resource_(options.resource),
      sampler_(options.sampler ? options.sampler->GetDescription() == "AlwaysOnSampler" ?
               std::unique_ptr<Sampler>(new AlwaysOnSampler()) :
               std::unique_ptr<Sampler>(new AlwaysOnSampler()) :
               std::unique_ptr<Sampler>(new AlwaysOnSampler())) {}

TracerProviderImpl::TracerProviderImpl(std::unique_ptr<SpanProcessor> processor)
    : resource_(Resource::CreateDefault()),
      sampler_(new AlwaysOnSampler()) {
    if (processor) {
        processors_.push_back(std::move(processor));
    }
}

TracerProviderImpl::TracerProviderImpl(std::vector<std::unique_ptr<SpanProcessor>> processors,
                                       const TracerProviderOptions& options)
    : resource_(options.resource),
      sampler_(std::unique_ptr<Sampler>(new AlwaysOnSampler())),
      processors_(std::move(processors)) {}

TracerProviderImpl::~TracerProviderImpl() {
    Shutdown();
}

nostd::shared_ptr<api::trace::Tracer> TracerProviderImpl::GetTracer(
    const std::string& name,
    const std::string& version,
    const std::string& schema_url) {

    std::string key = name + ":" + version + ":" + schema_url;

    common::SpinLockGuard guard(lock_);

    auto it = tracers_.find(key);
    if (it != tracers_.end()) {
        return it->second;
    }

    auto tracer = std::make_shared<TracerImpl>(
        std::weak_ptr<TracerProviderImpl>(shared_from_this()),
        name, version, schema_url);

    tracers_[key] = tracer;
    return tracer;
}

void TracerProviderImpl::AddProcessor(std::unique_ptr<SpanProcessor> processor) {
    common::SpinLockGuard guard(lock_);
    if (processor) {
        processors_.push_back(std::move(processor));
    }
}

bool TracerProviderImpl::ForceFlush(std::chrono::microseconds timeout) {
    if (shutdown_.load()) {
        return false;
    }

    auto start = std::chrono::steady_clock::now();
    bool success = true;

    for (auto& processor : processors_) {
        auto remaining = timeout;
        if (timeout != std::chrono::microseconds::max()) {
            auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
                std::chrono::steady_clock::now() - start);
            if (elapsed >= timeout) {
                return false;
            }
            remaining = timeout - elapsed;
        }

        if (!processor->ForceFlush(remaining)) {
            success = false;
        }
    }

    return success;
}

bool TracerProviderImpl::Shutdown(std::chrono::microseconds timeout) {
    if (shutdown_.exchange(true)) {
        return true;  // Already shutdown
    }

    auto start = std::chrono::steady_clock::now();
    bool success = true;

    for (auto& processor : processors_) {
        auto remaining = timeout;
        if (timeout != std::chrono::microseconds::max()) {
            auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
                std::chrono::steady_clock::now() - start);
            if (elapsed >= timeout) {
                success = false;
                break;
            }
            remaining = timeout - elapsed;
        }

        if (!processor->Shutdown(remaining)) {
            success = false;
        }
    }

    return success;
}

}  // namespace trace
}  // namespace sdk
}  // namespace aisf_trace