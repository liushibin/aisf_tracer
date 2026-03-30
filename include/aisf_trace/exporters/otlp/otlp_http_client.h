#ifndef AISF_TRACE_EXPORTERS_OTLP_OTLP_HTTP_CLIENT_H
#define AISF_TRACE_EXPORTERS_OTLP_OTLP_HTTP_CLIENT_H

#include <chrono>
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace exporter {
namespace otlp {

/// Http response structure
struct HttpResponse {
    int status_code = 0;
    std::string body;
    std::map<std::string, std::string> headers;
    std::string error_message;

    bool IsSuccess() const {
        return status_code >= 200 && status_code < 300;
    }
};

/// HTTP client configuration
struct HttpClientOptions {
    std::string url;
    std::map<std::string, std::string> headers;
    std::chrono::milliseconds timeout{10000};
    bool use_ssl = false;
    std::string ssl_cert_path;

    // Content type
    enum class ContentType {
        kProtobuf,
        kJson
    } content_type = ContentType::kProtobuf;

    std::string ContentTypeString() const {
        switch (content_type) {
            case ContentType::kProtobuf:
                return "application/x-protobuf";
            case ContentType::kJson:
                return "application/json";
            default:
                return "application/x-protobuf";
        }
    }
};

/// Simple HTTP client for OTLP exporter
/// Uses libcurl for HTTP communication
class OtlpHttpClient {
public:
    explicit OtlpHttpClient(const HttpClientOptions& options);
    ~OtlpHttpClient();

    /// POST data to the configured URL
    /// @param body The request body
    /// @param response The response structure to fill
    /// @return true if the request succeeded
    bool Post(const std::vector<uint8_t>& body, HttpResponse& response);

    /// POST JSON data
    bool PostJson(const std::string& json_body, HttpResponse& response);

    /// POST Protobuf data
    bool PostProtobuf(const std::vector<uint8_t>& protobuf_data, HttpResponse& response);

    /// Check if the client is properly initialized
    bool IsInitialized() const { return initialized_; }

    /// Get the last error message
    const std::string& GetLastError() const { return last_error_; }

    /// URL encode a string
    static std::string UrlEncode(const std::string& str);

private:
    bool Initialize();
    void Cleanup();

    HttpClientOptions options_;
    bool initialized_ = false;
    std::string last_error_;

    // libcurl handle (void* to avoid exposing curl types in header)
    void* curl_handle_ = nullptr;
};

}  // namespace otlp
}  // namespace exporter
}  // namespace aisf_trace

#endif  // AISF_TRACE_EXPORTERS_OTLP_OTLP_HTTP_CLIENT_H