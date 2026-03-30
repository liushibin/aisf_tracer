#include "aisf_trace/sdk/metrics/meter_provider.h"
#include "aisf_trace/sdk/metrics/meter.h"
#include "aisf_trace/sdk/metrics/reader.h"

namespace aisf_trace {
namespace sdk {
namespace metrics {

MeterProviderImpl::MeterProviderImpl()
    : resource_(Resource::CreateDefault()) {}

MeterProviderImpl::MeterProviderImpl(const MeterProviderOptions& options)
    : resource_(options.resource) {}

MeterProviderImpl::MeterProviderImpl(std::unique_ptr<MetricReader> reader) {
    if (reader) {
        readers_.push_back(std::move(reader));
    }
}

MeterProviderImpl::~MeterProviderImpl() {
    Shutdown();
}

nostd::shared_ptr<api::metrics::Meter> MeterProviderImpl::GetMeter(
    const std::string& name,
    const std::string& version,
    const std::string& schema_url) {

    std::string key = name + ":" + version + ":" + schema_url;

    common::SpinLockGuard guard(lock_);

    auto it = meters_.find(key);
    if (it != meters_.end()) {
        return it->second;
    }

    auto meter = std::make_shared<MeterImpl>(
        std::weak_ptr<MeterProviderImpl>(),
        name, version, schema_url);

    meters_[key] = meter;
    return meter;
}

void MeterProviderImpl::AddReader(std::unique_ptr<MetricReader> reader) {
    common::SpinLockGuard guard(lock_);
    if (reader) {
        readers_.push_back(std::move(reader));
    }
}

bool MeterProviderImpl::ForceFlush(std::chrono::microseconds timeout) {
    if (shutdown_.load()) {
        return false;
    }

    bool success = true;
    for (auto& reader : readers_) {
        if (!reader->ForceFlush(timeout)) {
            success = false;
        }
    }
    return success;
}

bool MeterProviderImpl::Shutdown(std::chrono::microseconds timeout) {
    if (shutdown_.exchange(true)) {
        return true;
    }

    bool success = true;
    for (auto& reader : readers_) {
        if (!reader->Shutdown(timeout)) {
            success = false;
        }
    }
    return success;
}

}  // namespace metrics
}  // namespace sdk
}  // namespace aisf_trace