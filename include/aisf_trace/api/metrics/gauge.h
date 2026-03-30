#ifndef AISF_TRACE_API_METRICS_GAUGE_H
#define AISF_TRACE_API_METRICS_GAUGE_H

#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/key_value_iterable.h"

namespace aisf_trace {
namespace api {
namespace metrics {

/// Gauge - A measurement of a value at a point in time
/// Use for things like temperature, memory usage, etc.
template<typename T>
class Gauge {
public:
    virtual ~Gauge() = default;

    /// Record a measurement
    /// @param value The value to record
    /// @param attributes Optional attributes to associate with this measurement
    virtual void Record(T value, const common::AttributeMap& attributes = {}) = 0;

    /// Record with iterable attributes
    virtual void Record(T value, const common::KeyValueIterable& attributes) = 0;
};

}  // namespace metrics
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_METRICS_GAUGE_H