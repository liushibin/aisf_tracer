#ifndef AISF_TRACE_EXPORTERS_OTLP_OTLP_HTTP_EXPORTER_H
#define AISF_TRACE_EXPORTERS_OTLP_OTLP_HTTP_EXPORTER_H

#include <atomic>
#include <chrono>
#include <memory>
#include <string>

#include "aisf_trace/exporters/otlp/otlp_http_client.h"
#include "aisf_trace/sdk/trace/exporter.h"
#include "aisf_trace/sdk/trace/recordable.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace exporter {
namespace otlp {

/// OTLP HTTP Exporter options
struct OtlpHttpExporterOptions {
    /// The OTLP endpoint URL (default: http://localhost:4318/v1/traces)
    std::string url = "http://localhost:4318/v1/traces";

    /// Additional headers to send with each request
    std::map<std::string, std::string> headers;

    /// Request timeout in milliseconds (default: 10 seconds)
    std::chrono::milliseconds timeout{10000};

    /// Content type (protobuf or JSON)
    HttpClientOptions::ContentType content_type = HttpClientOptions::ContentType::kProtobuf;

    /// Whether to use SSL
    bool use_ssl = false;

    /// Path to SSL certificate (optional)
    std::string ssl_cert_path;
};

/// OTLP HTTP Span Exporter
/// Exports spans to an OpenTelemetry Collector via OTLP HTTP
class OtlpHttpSpanExporter : public sdk::trace::SpanExporter {
public:
    /// Construct with default options
    OtlpHttpSpanExporter();

    /// Construct with options
    explicit OtlpHttpSpanExporter(const OtlpHttpExporterOptions& options);

    /// Destructor
    ~OtlpHttpSpanExporter() override;

    /// Create a new recordable
    std::unique_ptr<sdk::trace::Recordable> MakeRecordable() override;

    /// Export a batch of spans
    sdk::trace::ExportResult Export(
        const nostd::span<std::unique_ptr<sdk::trace::Recordable>>& spans) override;

    /// Force flush (no-op for HTTP exporter)
    bool ForceFlush(std::chrono::microseconds timeout =
                    std::chrono::microseconds::max()) override;

    /// Shutdown the exporter
    bool Shutdown(std::chrono::microseconds timeout =
                  std::chrono::microseconds::max()) override;

    /// Check if the exporter is properly initialized
    bool IsInitialized() const;

private:
    /// Serialize spans to protobuf format
    std::vector<uint8_t> SerializeProtobuf(
        const nostd::span<std::unique_ptr<sdk::trace::Recordable>>& spans);

    /// Serialize spans to JSON format
    std::string SerializeJson(
        const nostd::span<std::unique_ptr<sdk::trace::Recordable>>& spans);

    OtlpHttpExporterOptions options_;
    std::unique_ptr<OtlpHttpClient> http_client_;
    std::atomic<bool> shutdown_{false};
};

}  // namespace otlp
}  // namespace exporter
}  // namespace aisf_trace

#endif  // AISF_TRACE_EXPORTERS_OTLP_OTLP_HTTP_EXPORTER_H