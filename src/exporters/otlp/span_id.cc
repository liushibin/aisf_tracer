#include "aisf_trace/api/trace/span_id.h"
#include "aisf_trace/common/platform.h"

namespace aisf_trace {
namespace api {
namespace trace {

SpanId SpanId::GenerateRandom() {
    return SpanId(common::Random::GenerateUInt64());
}

}  // namespace trace
}  // namespace api
}  // namespace aisf_trace