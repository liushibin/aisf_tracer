#include "aisf_trace/sdk/metrics/meter.h"
#include "aisf_trace/sdk/metrics/instrument.h"

namespace aisf_trace {
namespace sdk {
namespace metrics {

MeterImpl::MeterImpl(std::weak_ptr<MeterProviderImpl> provider,
                     const std::string& name,
                     const std::string& version,
                     const std::string& schema_url)
    : provider_(provider),
      name_(name),
      version_(version),
      schema_url_(schema_url) {}

nostd::shared_ptr<api::metrics::Counter<int64_t>> MeterImpl::CreateInt64Counter(
    const std::string& name,
    const api::metrics::InstrumentDescriptor& descriptor) {
    return nostd::shared_ptr<api::metrics::Counter<int64_t>>(
        new CounterImpl<int64_t>(name, descriptor.description, descriptor.unit));
}

nostd::shared_ptr<api::metrics::Counter<double>> MeterImpl::CreateDoubleCounter(
    const std::string& name,
    const api::metrics::InstrumentDescriptor& descriptor) {
    return nostd::shared_ptr<api::metrics::Counter<double>>(
        new CounterImpl<double>(name, descriptor.description, descriptor.unit));
}

nostd::shared_ptr<api::metrics::Gauge<int64_t>> MeterImpl::CreateInt64Gauge(
    const std::string& name,
    const api::metrics::InstrumentDescriptor& descriptor) {
    return nostd::shared_ptr<api::metrics::Gauge<int64_t>>(
        new GaugeImpl<int64_t>(name, descriptor.description, descriptor.unit));
}

nostd::shared_ptr<api::metrics::Gauge<double>> MeterImpl::CreateDoubleGauge(
    const std::string& name,
    const api::metrics::InstrumentDescriptor& descriptor) {
    return nostd::shared_ptr<api::metrics::Gauge<double>>(
        new GaugeImpl<double>(name, descriptor.description, descriptor.unit));
}

nostd::shared_ptr<api::metrics::Histogram<int64_t>> MeterImpl::CreateInt64Histogram(
    const std::string& name,
    const api::metrics::InstrumentDescriptor& descriptor) {
    return nostd::shared_ptr<api::metrics::Histogram<int64_t>>(
        new HistogramImpl<int64_t>(name, descriptor.description, descriptor.unit));
}

nostd::shared_ptr<api::metrics::Histogram<double>> MeterImpl::CreateDoubleHistogram(
    const std::string& name,
    const api::metrics::InstrumentDescriptor& descriptor) {
    return nostd::shared_ptr<api::metrics::Histogram<double>>(
        new HistogramImpl<double>(name, descriptor.description, descriptor.unit));
}

nostd::shared_ptr<api::metrics::UpDownCounter<int64_t>> MeterImpl::CreateInt64UpDownCounter(
    const std::string& name,
    const api::metrics::InstrumentDescriptor& descriptor) {
    return nostd::shared_ptr<api::metrics::UpDownCounter<int64_t>>(
        new UpDownCounterImpl<int64_t>(name, descriptor.description, descriptor.unit));
}

nostd::shared_ptr<api::metrics::UpDownCounter<double>> MeterImpl::CreateDoubleUpDownCounter(
    const std::string& name,
    const api::metrics::InstrumentDescriptor& descriptor) {
    return nostd::shared_ptr<api::metrics::UpDownCounter<double>>(
        new UpDownCounterImpl<double>(name, descriptor.description, descriptor.unit));
}

}  // namespace metrics
}  // namespace sdk
}  // namespace aisf_trace