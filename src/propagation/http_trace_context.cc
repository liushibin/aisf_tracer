#include "aisf_trace/propagation/http_trace_context.h"
#include "aisf_trace/propagation/w3c_trace_context.h"

namespace aisf_trace {
namespace propagation {

void InjectHttpHeaders(const context::Context& context,
                       std::map<std::string, std::string>& headers,
                       TextMapPropagator* propagator) {
    static W3CTraceContextPropagator default_propagator;

    if (propagator == nullptr) {
        propagator = &default_propagator;
    }

    HttpHeadersTextMapWriter writer(headers);
    propagator->Inject(context, writer.GetCarrier());
}

context::Context ExtractHttpHeaders(const context::Context& context,
                                    const std::map<std::string, std::string>& headers,
                                    TextMapPropagator* propagator) {
    static W3CTraceContextPropagator default_propagator;

    if (propagator == nullptr) {
        propagator = &default_propagator;
    }

    HttpHeadersTextMapReader reader(headers);
    return propagator->Extract(context, reader.GetCarrier());
}

}  // namespace propagation
}  // namespace aisf_trace