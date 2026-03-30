#include "aisf_trace/exporters/otlp/otlp_http_client.h"

#include <cstring>

#ifdef AISF_TRACE_WITH_OTLP_HTTP
#include <curl/curl.h>
#endif

namespace aisf_trace {
namespace exporter {
namespace otlp {

// Callback for writing response data
#ifdef AISF_TRACE_WITH_OTLP_HTTP
static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t total_size = size * nmemb;
    std::string* response = static_cast<std::string*>(userp);
    response->append(static_cast<char*>(contents), total_size);
    return total_size;
}

static size_t HeaderCallback(char* buffer, size_t size, size_t nitems, void* userdata) {
    size_t total_size = size * nitems;
    auto* headers = static_cast<std::map<std::string, std::string>*>(userdata);

    std::string header(buffer, total_size);
    size_t colon_pos = header.find(':');
    if (colon_pos != std::string::npos) {
        std::string key = header.substr(0, colon_pos);
        std::string value = header.substr(colon_pos + 1);

        // Trim whitespace
        size_t start = value.find_first_not_of(" \t\r\n");
        size_t end = value.find_last_not_of(" \t\r\n");
        if (start != std::string::npos && end != std::string::npos) {
            value = value.substr(start, end - start + 1);
        }

        (*headers)[key] = value;
    }

    return total_size;
}
#endif

OtlpHttpClient::OtlpHttpClient(const HttpClientOptions& options)
    : options_(options) {
    Initialize();
}

OtlpHttpClient::~OtlpHttpClient() {
    Cleanup();
}

bool OtlpHttpClient::Initialize() {
#ifdef AISF_TRACE_WITH_OTLP_HTTP
    // Initialize libcurl globally (should be done once)
    static bool curl_initialized = false;
    if (!curl_initialized) {
        curl_global_init(CURL_GLOBAL_DEFAULT);
        curl_initialized = true;
    }

    // Create easy handle
    curl_handle_ = curl_easy_init();
    if (!curl_handle_) {
        last_error_ = "Failed to initialize libcurl easy handle";
        return false;
    }

    initialized_ = true;
    return true;
#else
    last_error_ = "OTLP HTTP exporter not available (libcurl not found)";
    return false;
#endif
}

void OtlpHttpClient::Cleanup() {
#ifdef AISF_TRACE_WITH_OTLP_HTTP
    if (curl_handle_) {
        curl_easy_cleanup(curl_handle_);
        curl_handle_ = nullptr;
    }
#endif
}

bool OtlpHttpClient::Post(const std::vector<uint8_t>& body, HttpResponse& response) {
#ifdef AISF_TRACE_WITH_OTLP_HTTP
    if (!initialized_ || !curl_handle_) {
        response.error_message = "HTTP client not initialized";
        return false;
    }

    // Reset handle for new request
    curl_easy_reset(curl_handle_);

    // Set URL
    curl_easy_setopt(curl_handle_, CURLOPT_URL, options_.url.c_str());

    // Set method to POST
    curl_easy_setopt(curl_handle_, CURLOPT_POST, 1L);

    // Set request body
    curl_easy_setopt(curl_handle_, CURLOPT_POSTFIELDS, body.data());
    curl_easy_setopt(curl_handle_, CURLOPT_POSTFIELDSIZE, body.size());

    // Set content type header
    struct curl_slist* headers = nullptr;
    std::string content_type_header = "Content-Type: " + options_.ContentTypeString();
    headers = curl_slist_append(headers, content_type_header.c_str());

    // Add custom headers
    for (const auto& header : options_.headers) {
        std::string header_line = header.first + ": " + header.second;
        headers = curl_slist_append(headers, header_line.c_str());
    }

    curl_easy_setopt(curl_handle_, CURLOPT_HTTPHEADER, headers);

    // Set timeout
    curl_easy_setopt(curl_handle_, CURLOPT_TIMEOUT_MS, options_.timeout.count());

    // Set response callbacks
    curl_easy_setopt(curl_handle_, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl_handle_, CURLOPT_WRITEDATA, &response.body);

    curl_easy_setopt(curl_handle_, CURLOPT_HEADERFUNCTION, HeaderCallback);
    curl_easy_setopt(curl_handle_, CURLOPT_HEADERDATA, &response.headers);

    // SSL options
    if (options_.use_ssl) {
        curl_easy_setopt(curl_handle_, CURLOPT_SSL_VERIFYPEER, 1L);
        curl_easy_setopt(curl_handle_, CURLOPT_SSL_VERIFYHOST, 2L);
        if (!options_.ssl_cert_path.empty()) {
            curl_easy_setopt(curl_handle_, CURLOPT_CAINFO, options_.ssl_cert_path.c_str());
        }
    } else {
        // Allow non-SSL connections
        curl_easy_setopt(curl_handle_, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl_handle_, CURLOPT_SSL_VERIFYHOST, 0L);
    }

    // Perform the request
    CURLcode res = curl_easy_perform(curl_handle_);

    // Clean up headers
    curl_slist_free_all(headers);

    if (res != CURLE_OK) {
        response.error_message = curl_easy_strerror(res);
        last_error_ = response.error_message;
        return false;
    }

    // Get HTTP status code
    long http_code = 0;
    curl_easy_getinfo(curl_handle_, CURLINFO_RESPONSE_CODE, &http_code);
    response.status_code = static_cast<int>(http_code);

    return response.IsSuccess();
#else
    (void)body;
    (void)response;
    last_error_ = "OTLP HTTP exporter not available";
    return false;
#endif
}

bool OtlpHttpClient::PostJson(const std::string& json_body, HttpResponse& response) {
    std::vector<uint8_t> body(json_body.begin(), json_body.end());
    return Post(body, response);
}

bool OtlpHttpClient::PostProtobuf(const std::vector<uint8_t>& protobuf_data, HttpResponse& response) {
    return Post(protobuf_data, response);
}

std::string OtlpHttpClient::UrlEncode(const std::string& str) {
#ifdef AISF_TRACE_WITH_OTLP_HTTP
    char* encoded = curl_easy_escape(nullptr, str.c_str(), static_cast<int>(str.length()));
    if (encoded) {
        std::string result(encoded);
        curl_free(encoded);
        return result;
    }
#endif
    // Fallback: simple encoding
    std::string result;
    const char hex[] = "0123456789ABCDEF";
    for (unsigned char c : str) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            result += c;
        } else {
            result += '%';
            result += hex[c >> 4];
            result += hex[c & 15];
        }
    }
    return result;
}

}  // namespace otlp
}  // namespace exporter
}  // namespace aisf_trace