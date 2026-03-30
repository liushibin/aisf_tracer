#ifndef AISF_TRACE_API_METRICS_NOOP_METER_H
#define AISF_TRACE_API_METRICS_NOOP_METER_H

#include <string>

#include "aisf_trace/api/metrics/counter.h"
#include "aisf_trace/api/metrics/gauge.h"
#include "aisf_trace/api/metrics/histogram.h"
#include "aisf_trace/api/metrics/meter.h"
#include "aisf_trace/api/metrics/meter_provider.h"
#include "aisf_trace/api/metrics/up_down_counter.h"
#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace api {
namespace metrics {

/// NoopCounter - A counter that does nothing
template<typename T>
class NoopCounter : public Counter<T> {
public:
    void Add(T value, const common::AttributeMap& attributes = {}) override {
        (void)value;
        (void)attributes;
    }

    void Add(T value, const common::KeyValueIterable& attributes) override {
        (void)value;
        (void)attributes;
    }
};

/// NoopGauge - A gauge that does nothing
template<typename T>
class NoopGauge : public Gauge<T> {
public:
    void Record(T value, const common::AttributeMap& attributes = {}) override {
        (void)value;
        (void)attributes;
    }

    void Record(T value, const common::KeyValueIterable& attributes) override {
        (void)value;
        (void)attributes;
    }
};

/// NoopHistogram - A histogram that does nothing
template<typename T>
class NoopHistogram : public Histogram<T> {
public:
    void Record(T value, const common::AttributeMap& attributes = {}) override {
        (void)value;
        (void)attributes;
    }

    void Record(T value, const common::KeyValueIterable& attributes) override {
        (void)value;
        (void)attributes;
    }
};

/// NoopUpDownCounter - An up-down counter that does nothing
template<typename T>
class NoopUpDownCounter : public UpDownCounter<T> {
public:
    void Add(T value, const common::AttributeMap& attributes = {}) override {
        (void)value;
        (void)attributes;
    }

    void Add(T value, const common::KeyValueIterable& attributes) override {
        (void)value;
        (void)attributes;
    }
};

/// NoopMeter - A meter that creates noop instruments
class NoopMeter : public Meter {
public:
    NoopMeter(const std::string& name, const std::string& version = "")
        : name_(name), version_(version) {}

    nostd::shared_ptr<Counter<int64_t>> CreateInt64Counter(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) override {
        (void)name;
        (void)descriptor;
        return nostd::shared_ptr<Counter<int64_t>>(new NoopCounter<int64_t>());
    }

    nostd::shared_ptr<Counter<double>> CreateDoubleCounter(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) override {
        (void)name;
        (void)descriptor;
        return nostd::shared_ptr<Counter<double>>(new NoopCounter<double>());
    }

    nostd::shared_ptr<Gauge<int64_t>> CreateInt64Gauge(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) override {
        (void)name;
        (void)descriptor;
        return nostd::shared_ptr<Gauge<int64_t>>(new NoopGauge<int64_t>());
    }

    nostd::shared_ptr<Gauge<double>> CreateDoubleGauge(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) override {
        (void)name;
        (void)descriptor;
        return nostd::shared_ptr<Gauge<double>>(new NoopGauge<double>());
    }

    nostd::shared_ptr<Histogram<int64_t>> CreateInt64Histogram(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) override {
        (void)name;
        (void)descriptor;
        return nostd::shared_ptr<Histogram<int64_t>>(new NoopHistogram<int64_t>());
    }

    nostd::shared_ptr<Histogram<double>> CreateDoubleHistogram(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) override {
        (void)name;
        (void)descriptor;
        return nostd::shared_ptr<Histogram<double>>(new NoopHistogram<double>());
    }

    nostd::shared_ptr<UpDownCounter<int64_t>> CreateInt64UpDownCounter(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) override {
        (void)name;
        (void)descriptor;
        return nostd::shared_ptr<UpDownCounter<int64_t>>(new NoopUpDownCounter<int64_t>());
    }

    nostd::shared_ptr<UpDownCounter<double>> CreateDoubleUpDownCounter(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) override {
        (void)name;
        (void)descriptor;
        return nostd::shared_ptr<UpDownCounter<double>>(new NoopUpDownCounter<double>());
    }

    const std::string& GetName() const override { return name_; }
    const std::string& GetVersion() const override { return version_; }

private:
    std::string name_;
    std::string version_;
};

/// NoopMeterProvider - A meter provider that creates noop meters
class NoopMeterProvider : public MeterProvider {
public:
    NoopMeterProvider() = default;

    nostd::shared_ptr<Meter> GetMeter(
        const std::string& name,
        const std::string& version = "",
        const std::string& schema_url = "") override {
        (void)schema_url;
        return nostd::shared_ptr<Meter>(new NoopMeter(name, version));
    }

    bool ForceFlush(std::chrono::microseconds timeout = std::chrono::microseconds::max()) override {
        (void)timeout;
        return true;
    }

    bool Shutdown(std::chrono::microseconds timeout = std::chrono::microseconds::max()) override {
        (void)timeout;
        return true;
    }
};

}  // namespace metrics
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_METRICS_NOOP_METER_H