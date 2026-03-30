#include "aisf_trace/api/trace/trace_id.h"
#include "aisf_trace/common/platform.h"

namespace aisf_trace {
namespace api {
namespace trace {

TraceId TraceId::GenerateRandom() {
    uint64_t msb = common::Random::GenerateUInt64();
    uint64_t lsb = common::Random::GenerateUInt64();
    return TraceId(msb, lsb);
}

}  // namespace trace
}  // namespace api
}  // namespace aisf_trace