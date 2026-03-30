#ifndef AISF_TRACE_PROPAGATION_HTTP_TRACE_CONTEXT_H
#define AISF_TRACE_PROPAGATION_HTTP_TRACE_CONTEXT_H

#include <map>
#include <string>

#include "aisf_trace/propagation/text_map_propagator.h"

namespace aisf_trace {
namespace propagation {

/// HttpHeadersCarrier - TextMapCarrier implementation for HTTP headers
class HttpHeadersCarrier : public TextMapCarrier {
public:
    HttpHeadersCarrier() = default;
    explicit HttpHeadersCarrier(std::map<std::string, std::string>& headers)
        : headers_(&headers), owns_headers_(false) {}
    explicit HttpHeadersCarrier(const std::map<std::string, std::string>& headers)
        : const_headers_(&headers), owns_headers_(false) {}

    std::string Get(const std::string& key) const override {
        // Case-insensitive lookup
        std::string lower_key = ToLower(key);

        if (headers_) {
            for (const auto& header : *headers_) {
                if (ToLower(header.first) == lower_key) {
                    return header.second;
                }
            }
        } else if (const_headers_) {
            for (const auto& header : *const_headers_) {
                if (ToLower(header.first) == lower_key) {
                    return header.second;
                }
            }
        }
        return "";
    }

    void Set(const std::string& key, const std::string& value) override {
        if (headers_) {
            (*headers_)[key] = value;
        } else if (owns_headers_) {
            owned_headers_[key] = value;
        }
    }

    void ForEachKey(
        bool (*callback)(const std::string& key, const std::string& value, void* context),
        void* context) const override {

        if (headers_) {
            for (const auto& header : *headers_) {
                if (!callback(header.first, header.second, context)) {
                    break;
                }
            }
        } else if (const_headers_) {
            for (const auto& header : *const_headers_) {
                if (!callback(header.first, header.second, context)) {
                    break;
                }
            }
        }
    }

    void Remove(const std::string& key) override {
        if (headers_) {
            headers_->erase(key);
        }
    }

    /// Get all headers
    const std::map<std::string, std::string>& GetAll() const {
        static std::map<std::string, std::string> empty;
        if (headers_) return *headers_;
        if (const_headers_) return *const_headers_;
        return empty;
    }

private:
    static std::string ToLower(const std::string& str) {
        std::string result = str;
        for (char& c : result) {
            if (c >= 'A' && c <= 'Z') {
                c = c - 'A' + 'a';
            }
        }
        return result;
    }

    std::map<std::string, std::string>* headers_ = nullptr;
    const std::map<std::string, std::string>* const_headers_ = nullptr;
    std::map<std::string, std::string> owned_headers_;
    bool owns_headers_ = true;
};

/// HttpHeadersTextMapReader - Read-only adapter for HTTP headers
class HttpHeadersTextMapReader {
public:
    explicit HttpHeadersTextMapReader(const std::map<std::string, std::string>& headers)
        : carrier_(headers) {}

    const TextMapCarrier& GetCarrier() const { return carrier_; }

private:
    HttpHeadersCarrier carrier_;
};

/// HttpHeadersTextMapWriter - Write adapter for HTTP headers
class HttpHeadersTextMapWriter {
public:
    explicit HttpHeadersTextMapWriter(std::map<std::string, std::string>& headers)
        : carrier_(headers) {}

    TextMapCarrier& GetCarrier() { return carrier_; }

private:
    HttpHeadersCarrier carrier_;
};

/// Inject trace context into HTTP headers
/// @param context The context to inject
/// @param headers The headers to inject into
/// @param propagator The propagator to use (default: W3C TraceContext)
void InjectHttpHeaders(const context::Context& context,
                       std::map<std::string, std::string>& headers,
                       TextMapPropagator* propagator = nullptr);

/// Extract trace context from HTTP headers
/// @param context The base context
/// @param headers The headers to extract from
/// @param propagator The propagator to use (default: W3C TraceContext)
/// @return A new context with extracted values
context::Context ExtractHttpHeaders(const context::Context& context,
                                    const std::map<std::string, std::string>& headers,
                                    TextMapPropagator* propagator = nullptr);

}  // namespace propagation
}  // namespace aisf_trace

#endif  // AISF_TRACE_PROPAGATION_HTTP_TRACE_CONTEXT_H