#ifndef AISF_TRACE_API_METRICS_UP_DOWN_COUNTER_H
#define AISF_TRACE_API_METRICS_UP_DOWN_COUNTER_H

#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/key_value_iterable.h"

namespace aisf_trace {
namespace api {
namespace metrics {

/// UpDownCounter - A counter that can increase or decrease
/// Use for things like number of active connections, queue size, etc.
template<typename T>
class UpDownCounter {
public:
    virtual ~UpDownCounter() = default;

    /// Add a value to the counter (can be negative or positive)
    /// @param value The value to add
    /// @param attributes Optional attributes to associate with this measurement
    virtual void Add(T value, const common::AttributeMap& attributes = {}) = 0;

    /// Add with iterable attributes
    virtual void Add(T value, const common::KeyValueIterable& attributes) = 0;
};

}  // namespace metrics
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_METRICS_UP_DOWN_COUNTER_H