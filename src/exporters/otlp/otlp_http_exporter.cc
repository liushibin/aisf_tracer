#include "aisf_trace/exporters/otlp/otlp_http_exporter.h"

#include "aisf_trace/sdk/trace/span.h"

#include <sstream>
#include <iomanip>
#include <cstdint>

namespace aisf_trace {
namespace exporter {
namespace otlp {

// Helper function to convert bytes to hex string
static std::string ToHexString(const uint8_t* data, size_t size) {
    std::ostringstream oss;
    for (size_t i = 0; i < size; ++i) {
        oss << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(data[i]);
    }
    return oss.str();
}

// Helper function to escape JSON string
static std::string JsonEscape(const std::string& str) {
    std::ostringstream oss;
    for (char c : str) {
        switch (c) {
            case '"': oss << "\\\""; break;
            case '\\': oss << "\\\\"; break;
            case '\b': oss << "\\b"; break;
            case '\f': oss << "\\f"; break;
            case '\n': oss << "\\n"; break;
            case '\r': oss << "\\r"; break;
            case '\t': oss << "\\t"; break;
            default:
                if ('\x00' <= c && c <= '\x1f') {
                    oss << "\\u" << std::hex << std::setfill('0') << std::setw(4) << static_cast<int>(c);
                } else {
                    oss << c;
                }
        }
    }
    return oss.str();
}

// Helper to convert AttributeValue to JSON
static std::string AttributeToJson(const common::AttributeValue& value) {
    std::ostringstream oss;
    switch (value.GetType()) {
        case common::AttributeValueType::kString:
            oss << "{\"stringValue\":\"" << JsonEscape(value.GetString()) << "\"}";
            break;
        case common::AttributeValueType::kInt:
        case common::AttributeValueType::kInt64:
            oss << "{\"intValue\":\"" << value.GetInt64() << "\"}";
            break;
        case common::AttributeValueType::kDouble:
            oss << "{\"doubleValue\":" << value.GetDouble() << "}";
            break;
        case common::AttributeValueType::kBool:
            oss << "{\"boolValue\":" << (value.GetBool() ? "true" : "false") << "}";
            break;
        default:
            oss << "{}";
    }
    return oss.str();
}

OtlpHttpSpanExporter::OtlpHttpSpanExporter()
    : OtlpHttpSpanExporter(OtlpHttpExporterOptions()) {}

OtlpHttpSpanExporter::OtlpHttpSpanExporter(const OtlpHttpExporterOptions& options)
    : options_(options) {

    // Create HTTP client
    HttpClientOptions client_options;
    client_options.url = options_.url;
    client_options.headers = options_.headers;
    client_options.timeout = options_.timeout;
    client_options.content_type = options_.content_type;
    client_options.use_ssl = options_.use_ssl;
    client_options.ssl_cert_path = options_.ssl_cert_path;

    http_client_.reset(new OtlpHttpClient(client_options));
}

OtlpHttpSpanExporter::~OtlpHttpSpanExporter() {
    Shutdown();
}

std::unique_ptr<sdk::trace::Recordable> OtlpHttpSpanExporter::MakeRecordable() {
    // Create a new span that can be recorded
    // In a full implementation, this would create a SpanImpl with the proper configuration
    return nullptr;  // Placeholder
}

sdk::trace::ExportResult OtlpHttpSpanExporter::Export(
    const nostd::span<std::unique_ptr<sdk::trace::Recordable>>& spans) {

    if (shutdown_.load()) {
        return sdk::trace::ExportResult::kShutdown;
    }

    if (!http_client_ || !http_client_->IsInitialized()) {
        return sdk::trace::ExportResult::kFailure;
    }

    if (spans.empty()) {
        return sdk::trace::ExportResult::kSuccess;
    }

    HttpResponse response;

    bool success = false;
    if (options_.content_type == HttpClientOptions::ContentType::kJson) {
        std::string json = SerializeJson(spans);
        success = http_client_->PostJson(json, response);
    } else {
        std::vector<uint8_t> protobuf = SerializeProtobuf(spans);
        success = http_client_->PostProtobuf(protobuf, response);
    }

    if (!success) {
        return sdk::trace::ExportResult::kFailure;
    }

    if (!response.IsSuccess()) {
        return sdk::trace::ExportResult::kFailure;
    }

    return sdk::trace::ExportResult::kSuccess;
}

bool OtlpHttpSpanExporter::ForceFlush(std::chrono::microseconds timeout) {
    (void)timeout;
    // HTTP exporter doesn't buffer, so nothing to flush
    return true;
}

bool OtlpHttpSpanExporter::Shutdown(std::chrono::microseconds timeout) {
    if (shutdown_.exchange(true)) {
        return true;  // Already shutdown
    }

    (void)timeout;
    return true;
}

bool OtlpHttpSpanExporter::IsInitialized() const {
    return http_client_ && http_client_->IsInitialized();
}

std::vector<uint8_t> OtlpHttpSpanExporter::SerializeProtobuf(
    const nostd::span<std::unique_ptr<sdk::trace::Recordable>>& spans) {

    // In a full implementation, this would use protobuf to serialize the spans
    // according to the OTLP protobuf specification

    // Placeholder: return empty buffer
    (void)spans;
    return std::vector<uint8_t>();
}

std::string OtlpHttpSpanExporter::SerializeJson(
    const nostd::span<std::unique_ptr<sdk::trace::Recordable>>& spans) {

    std::ostringstream oss;

    // Get resource from first span (all spans should have same resource)
    const sdk::Resource* resource = nullptr;
    for (const auto& recordable : spans) {
        if (recordable) {
            const sdk::trace::SpanImpl* span = recordable->GetSpanImpl();
            if (span) {
                resource = &span->GetResource();
                break;
            }
        }
    }

    oss << "{\"resourceSpans\":[{\"resource\":{";

    // Add resource attributes
    if (resource) {
        const auto& attrs = resource->GetAttributes();
        if (!attrs.empty()) {
            oss << "\"attributes\":[";
            bool first_attr = true;
            for (const auto& attr : attrs) {
                if (!first_attr) oss << ",";
                first_attr = false;
                oss << "{\"key\":\"" << JsonEscape(attr.first) << "\",\"value\":" << AttributeToJson(attr.second) << "}";
            }
            oss << "]";
        }
    } else {
        oss << "\"attributes\":[]";
    }

    oss << "},\"scopeSpans\":[{\"scope\":{\"name\":\"aisf-tracer\"},\"spans\":[";

    bool first_span = true;
    for (const auto& recordable : spans) {
        if (!recordable) continue;

        const sdk::trace::SpanImpl* span = recordable->GetSpanImpl();
        if (!span) continue;

        if (!first_span) {
            oss << ",";
        }
        first_span = false;

        // Span data
        oss << "{\"traceId\":\"" << ToHexString(span->GetContext().GetTraceId().Data(), 16) << "\"";
        oss << ",\"spanId\":\"" << ToHexString(span->GetContext().GetSpanId().Data(), 8) << "\"";

        // Parent span ID
        if (span->GetParentContext().IsValid()) {
            oss << ",\"parentSpanId\":\"" << ToHexString(span->GetParentContext().GetSpanId().Data(), 8) << "\"";
        }

        // Name
        oss << ",\"name\":\"" << JsonEscape(span->GetName()) << "\"";

        // Kind (1=internal, 2=server, 3=client, 4=producer, 5=consumer)
        int kind = 1;  // Default to internal
        switch (span->GetSpanKind()) {
            case api::trace::StartSpanOptions::SpanKind::kInternal: kind = 1; break;
            case api::trace::StartSpanOptions::SpanKind::kServer: kind = 2; break;
            case api::trace::StartSpanOptions::SpanKind::kClient: kind = 3; break;
            case api::trace::StartSpanOptions::SpanKind::kProducer: kind = 4; break;
            case api::trace::StartSpanOptions::SpanKind::kConsumer: kind = 5; break;
        }
        oss << ",\"kind\":" << kind;

        // Start time (nanoseconds since epoch)
        auto start_ns = span->GetStartTime().NanosecondsSinceEpoch();
        oss << ",\"startTimeUnixNano\":\"" << start_ns << "\"";

        // End time
        auto end_ns = span->GetEndTime().NanosecondsSinceEpoch();
        oss << ",\"endTimeUnixNano\":\"" << end_ns << "\"";

        // Attributes
        const auto& attrs = span->GetAttributes();
        if (!attrs.empty()) {
            oss << ",\"attributes\":[";
            bool first_attr = true;
            for (const auto& attr : attrs) {
                if (!first_attr) oss << ",";
                first_attr = false;
                oss << "{\"key\":\"" << JsonEscape(attr.first) << "\",\"value\":" << AttributeToJson(attr.second) << "}";
            }
            oss << "]";
        }

        // Events
        const auto& events = span->GetEvents();
        if (!events.empty()) {
            oss << ",\"events\":[";
            bool first_event = true;
            for (const auto& event : events) {
                if (!first_event) oss << ",";
                first_event = false;
                oss << "{\"timeUnixNano\":\"" << event.timestamp.NanosecondsSinceEpoch() << "\"";
                oss << ",\"name\":\"" << JsonEscape(event.name) << "\"";
                if (!event.attributes.empty()) {
                    oss << ",\"attributes\":[";
                    bool first_ea = true;
                    for (const auto& ea : event.attributes) {
                        if (!first_ea) oss << ",";
                        first_ea = false;
                        oss << "{\"key\":\"" << JsonEscape(ea.first) << "\",\"value\":" << AttributeToJson(ea.second) << "}";
                    }
                    oss << "]";
                }
                oss << "}";
            }
            oss << "]";
        }

        // Status
        const auto& status = span->GetStatus();
        int status_code = 0;  // Unset
        switch (status.Code()) {
            case api::trace::StatusCode::kUnset: status_code = 0; break;
            case api::trace::StatusCode::kOk: status_code = 1; break;
            case api::trace::StatusCode::kError: status_code = 2; break;
        }
        if (status_code != 0) {
            oss << ",\"status\":{\"code\":" << status_code;
            if (!status.Description().empty()) {
                oss << ",\"message\":\"" << JsonEscape(status.Description()) << "\"";
            }
            oss << "}";
        }

        oss << "}";
    }

    oss << "]}]}]}";

    return oss.str();
}

}  // namespace otlp
}  // namespace exporter
}  // namespace aisf_trace