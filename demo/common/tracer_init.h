// Common utilities for AISF Tracer demos
// tracer_init.h - TracerProvider initialization helper

#ifndef DEMO_COMMON_TRACER_INIT_H
#define DEMO_COMMON_TRACER_INIT_H

#include <memory>
#include <string>

#include "aisf_trace/api/trace/tracer_provider.h"
#include "aisf_trace/api/trace/tracer.h"
#include "aisf_trace/sdk/trace/tracer_provider.h"
#include "aisf_trace/sdk/trace/batch_span_processor.h"
#include "aisf_trace/sdk/resource.h"
#include "aisf_trace/exporters/otlp/otlp_http_exporter.h"

namespace demo {

/// CreateTracerProvider - Creates a TracerProvider with OTLP HTTP exporter
/// @param service_name The name of the service
/// @param otlp_endpoint The OTLP endpoint URL (default: localhost:4318)
/// @return A shared pointer to the TracerProvider
std::shared_ptr<aisf_trace::api::trace::TracerProvider> CreateTracerProvider(
    const std::string& service_name,
    const std::string& otlp_endpoint = "http://localhost:4318/v1/traces");

/// CreateTracer - Creates a Tracer from a TracerProvider
/// @param provider The TracerProvider to use
/// @param tracer_name The name of the tracer
/// @return A shared pointer to the Tracer
aisf_trace::nostd::shared_ptr<aisf_trace::api::trace::Tracer> CreateTracer(
    std::shared_ptr<aisf_trace::api::trace::TracerProvider> provider,
    const std::string& tracer_name);

/// CleanupTracerProvider - Force flush and shutdown the TracerProvider
/// @param provider The TracerProvider to cleanup
void CleanupTracerProvider(
    std::shared_ptr<aisf_trace::api::trace::TracerProvider> provider);

}  // namespace demo

#endif  // DEMO_COMMON_TRACER_INIT_H