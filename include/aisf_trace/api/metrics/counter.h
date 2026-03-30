#ifndef AISF_TRACE_API_METRICS_COUNTER_H
#define AISF_TRACE_API_METRICS_COUNTER_H

#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/key_value_iterable.h"

namespace aisf_trace {
namespace api {
namespace metrics {

/// Counter - A monotonic counter that can only increase
/// Use for things like number of requests, bytes processed, etc.
template<typename T>
class Counter {
public:
    virtual ~Counter() = default;

    /// Add a value to the counter
    /// @param value The value to add (must be non-negative)
    /// @param attributes Optional attributes to associate with this measurement
    virtual void Add(T value, const common::AttributeMap& attributes = {}) = 0;

    /// Add with iterable attributes
    virtual void Add(T value, const common::KeyValueIterable& attributes) = 0;
};

}  // namespace metrics
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_METRICS_COUNTER_H