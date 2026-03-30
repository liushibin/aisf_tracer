#ifndef AISF_TRACE_API_METRICS_METER_H
#define AISF_TRACE_API_METRICS_METER_H

#include <string>

#include "aisf_trace/api/metrics/counter.h"
#include "aisf_trace/api/metrics/gauge.h"
#include "aisf_trace/api/metrics/histogram.h"
#include "aisf_trace/api/metrics/up_down_counter.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace api {
namespace metrics {

/// InstrumentDescriptor - Describes a metric instrument
struct InstrumentDescriptor {
    std::string name;
    std::string description;
    std::string unit;

    InstrumentDescriptor() = default;
    explicit InstrumentDescriptor(const std::string& n) : name(n) {}
    InstrumentDescriptor(const std::string& n, const std::string& d, const std::string& u)
        : name(n), description(d), unit(u) {}
    // Constructor for brace initialization with description and unit only (name passed separately)
    InstrumentDescriptor(const std::string& d, const std::string& u)
        : description(d), unit(u) {}
};

/// Meter - Interface for creating metric instruments
/// A meter is associated with a specific instrumentation library
class Meter {
public:
    virtual ~Meter() = default;

    /// Create an int64 counter
    /// @param name The name of the counter
    /// @param descriptor Optional description and unit
    /// @return A shared pointer to the counter
    virtual nostd::shared_ptr<Counter<int64_t>> CreateInt64Counter(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) = 0;

    /// Create a double counter
    virtual nostd::shared_ptr<Counter<double>> CreateDoubleCounter(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) = 0;

    /// Create an int64 gauge (observable)
    virtual nostd::shared_ptr<Gauge<int64_t>> CreateInt64Gauge(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) = 0;

    /// Create a double gauge (observable)
    virtual nostd::shared_ptr<Gauge<double>> CreateDoubleGauge(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) = 0;

    /// Create an int64 histogram
    virtual nostd::shared_ptr<Histogram<int64_t>> CreateInt64Histogram(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) = 0;

    /// Create a double histogram
    virtual nostd::shared_ptr<Histogram<double>> CreateDoubleHistogram(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) = 0;

    /// Create an int64 up-down counter
    virtual nostd::shared_ptr<UpDownCounter<int64_t>> CreateInt64UpDownCounter(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) = 0;

    /// Create a double up-down counter
    virtual nostd::shared_ptr<UpDownCounter<double>> CreateDoubleUpDownCounter(
        const std::string& name,
        const InstrumentDescriptor& descriptor = InstrumentDescriptor()) = 0;

    /// Get the instrumentation library name
    virtual const std::string& GetName() const = 0;

    /// Get the instrumentation library version
    virtual const std::string& GetVersion() const = 0;
};

}  // namespace metrics
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_METRICS_METER_H