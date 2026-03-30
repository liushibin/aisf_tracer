#ifndef AISF_TRACE_SDK_METRICS_METER_H
#define AISF_TRACE_SDK_METRICS_METER_H

#include <memory>
#include <string>

#include "aisf_trace/api/metrics/meter.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace sdk {
namespace metrics {

class MeterProviderImpl;

/// MeterImpl - SDK implementation of Meter
class MeterImpl : public api::metrics::Meter {
public:
    MeterImpl(std::weak_ptr<MeterProviderImpl> provider,
              const std::string& name,
              const std::string& version = "",
              const std::string& schema_url = "");

    nostd::shared_ptr<api::metrics::Counter<int64_t>> CreateInt64Counter(
        const std::string& name,
        const api::metrics::InstrumentDescriptor& descriptor = api::metrics::InstrumentDescriptor()) override;

    nostd::shared_ptr<api::metrics::Counter<double>> CreateDoubleCounter(
        const std::string& name,
        const api::metrics::InstrumentDescriptor& descriptor = api::metrics::InstrumentDescriptor()) override;

    nostd::shared_ptr<api::metrics::Gauge<int64_t>> CreateInt64Gauge(
        const std::string& name,
        const api::metrics::InstrumentDescriptor& descriptor = api::metrics::InstrumentDescriptor()) override;

    nostd::shared_ptr<api::metrics::Gauge<double>> CreateDoubleGauge(
        const std::string& name,
        const api::metrics::InstrumentDescriptor& descriptor = api::metrics::InstrumentDescriptor()) override;

    nostd::shared_ptr<api::metrics::Histogram<int64_t>> CreateInt64Histogram(
        const std::string& name,
        const api::metrics::InstrumentDescriptor& descriptor = api::metrics::InstrumentDescriptor()) override;

    nostd::shared_ptr<api::metrics::Histogram<double>> CreateDoubleHistogram(
        const std::string& name,
        const api::metrics::InstrumentDescriptor& descriptor = api::metrics::InstrumentDescriptor()) override;

    nostd::shared_ptr<api::metrics::UpDownCounter<int64_t>> CreateInt64UpDownCounter(
        const std::string& name,
        const api::metrics::InstrumentDescriptor& descriptor = api::metrics::InstrumentDescriptor()) override;

    nostd::shared_ptr<api::metrics::UpDownCounter<double>> CreateDoubleUpDownCounter(
        const std::string& name,
        const api::metrics::InstrumentDescriptor& descriptor = api::metrics::InstrumentDescriptor()) override;

    const std::string& GetName() const override { return name_; }
    const std::string& GetVersion() const override { return version_; }

private:
    std::weak_ptr<MeterProviderImpl> provider_;
    std::string name_;
    std::string version_;
    std::string schema_url_;
};

}  // namespace metrics
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_METRICS_METER_H