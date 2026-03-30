#ifndef AISF_TRACE_SDK_METRICS_METER_PROVIDER_H
#define AISF_TRACE_SDK_METRICS_METER_PROVIDER_H

#include <atomic>
#include <chrono>
#include <map>
#include <memory>
#include <mutex>
#include <string>

#include "aisf_trace/api/metrics/meter_provider.h"
#include "aisf_trace/common/nostd.h"
#include "aisf_trace/common/spin_lock_mutex.h"
#include "aisf_trace/sdk/resource.h"

namespace aisf_trace {
namespace sdk {
namespace metrics {

// Forward declarations
class MetricReader;

/// MeterProviderOptions - Options for creating a MeterProvider
struct MeterProviderOptions {
    Resource resource;
};

/// MeterProviderImpl - SDK implementation of MeterProvider
class MeterProviderImpl : public api::metrics::MeterProvider {
public:
    MeterProviderImpl();
    explicit MeterProviderImpl(const MeterProviderOptions& options);
    explicit MeterProviderImpl(std::unique_ptr<MetricReader> reader);
    ~MeterProviderImpl() override;

    nostd::shared_ptr<api::metrics::Meter> GetMeter(
        const std::string& name,
        const std::string& version = "",
        const std::string& schema_url = "") override;

    void AddReader(std::unique_ptr<MetricReader> reader);

    const Resource& GetResource() const { return resource_; }

    bool ForceFlush(std::chrono::microseconds timeout = std::chrono::microseconds::max()) override;
    bool Shutdown(std::chrono::microseconds timeout = std::chrono::microseconds::max()) override;

private:
    Resource resource_;
    std::vector<std::unique_ptr<MetricReader>> readers_;
    std::map<std::string, nostd::shared_ptr<api::metrics::Meter>> meters_;
    mutable common::SpinLockMutex lock_;
    std::atomic<bool> shutdown_{false};
};

}  // namespace metrics
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_METRICS_METER_PROVIDER_H