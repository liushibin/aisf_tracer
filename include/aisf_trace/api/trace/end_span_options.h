#ifndef AISF_TRACE_API_TRACE_END_SPAN_OPTIONS_H
#define AISF_TRACE_API_TRACE_END_SPAN_OPTIONS_H

#include "aisf_trace/common/timestamp.h"

namespace aisf_trace {
namespace api {
namespace trace {

/// EndSpanOptions - Options for ending a span
struct EndSpanOptions {
    /// The end time of the span (default: current time)
    common::Timestamp end_time;

    EndSpanOptions() = default;
    explicit EndSpanOptions(const common::Timestamp& time) : end_time(time) {}
};

}  // namespace trace
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_TRACE_END_SPAN_OPTIONS_H