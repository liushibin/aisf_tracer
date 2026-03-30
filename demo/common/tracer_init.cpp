// Common utilities for AISF Tracer demos
// tracer_init.cpp - TracerProvider initialization implementation

#include "tracer_init.h"

#include <iostream>
#include <chrono>

namespace demo {

std::shared_ptr<aisf_trace::api::trace::TracerProvider> CreateTracerProvider(
    const std::string& service_name,
    const std::string& otlp_endpoint) {

    // Create resource with service information
    auto resource = aisf_trace::sdk::Resource::CreateServiceResource(service_name, "1.0.0");

    // Configure OTLP HTTP exporter
    aisf_trace::exporter::otlp::OtlpHttpExporterOptions exporter_options;
    exporter_options.url = otlp_endpoint;
    exporter_options.content_type = aisf_trace::exporter::otlp::HttpClientOptions::ContentType::kJson;

    auto exporter = std::unique_ptr<aisf_trace::exporter::otlp::OtlpHttpSpanExporter>(
        new aisf_trace::exporter::otlp::OtlpHttpSpanExporter(exporter_options));

    // Configure batch span processor
    aisf_trace::sdk::trace::BatchSpanProcessorOptions processor_options;
    processor_options.max_queue_size = 2048;
    processor_options.schedule_delay = std::chrono::milliseconds(1000);
    processor_options.max_export_batch_size = 512;

    auto processor = std::unique_ptr<aisf_trace::sdk::trace::BatchSpanProcessor>(
        new aisf_trace::sdk::trace::BatchSpanProcessor(std::move(exporter), processor_options));

    // Create TracerProvider
    aisf_trace::sdk::trace::TracerProviderOptions provider_options;
    provider_options.resource = resource;

    auto provider = std::make_shared<aisf_trace::sdk::trace::TracerProviderImpl>(
        std::vector<std::unique_ptr<aisf_trace::sdk::trace::SpanProcessor>>(),
        provider_options);

    // Add processor
    provider->AddProcessor(std::move(processor));

    std::cout << "[TracerInit] Created TracerProvider for service: " << service_name << std::endl;
    std::cout << "[TracerInit] OTLP endpoint: " << otlp_endpoint << std::endl;

    return provider;
}

aisf_trace::nostd::shared_ptr<aisf_trace::api::trace::Tracer> CreateTracer(
    std::shared_ptr<aisf_trace::api::trace::TracerProvider> provider,
    const std::string& tracer_name) {

    auto tracer = provider->GetTracer(tracer_name, "1.0.0");
    std::cout << "[TracerInit] Created Tracer: " << tracer_name << std::endl;

    return tracer;
}

void CleanupTracerProvider(
    std::shared_ptr<aisf_trace::api::trace::TracerProvider> provider) {

    std::cout << "[TracerInit] Force flushing traces..." << std::endl;
    provider->ForceFlush(std::chrono::seconds(5));

    std::cout << "[TracerInit] Shutting down TracerProvider..." << std::endl;
    provider->Shutdown();

    std::cout << "[TracerInit] Cleanup complete" << std::endl;
}

}  // namespace demo