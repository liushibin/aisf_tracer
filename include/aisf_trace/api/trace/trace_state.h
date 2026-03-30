#ifndef AISF_TRACE_API_TRACE_TRACE_STATE_H
#define AISF_TRACE_API_TRACE_TRACE_STATE_H

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace api {
namespace trace {

/// TraceState - A list of key-value pairs for vendor-specific trace propagation
/// Maximum of 32 key-value pairs, total size max 512 characters
class TraceState {
public:
    /// Maximum number of key-value pairs
    static constexpr size_t kMaxKeyValuePairs = 32;

    /// Maximum total size in characters
    static constexpr size_t kMaxTraceStateSize = 512;

    /// Default constructor creates an empty trace state
    TraceState() = default;

    /// Check if trace state is empty
    bool Empty() const { return entries_.empty(); }

    /// Get the number of entries
    size_t Size() const { return entries_.size(); }

    /// Get a value by key
    /// @param key The key to look up
    /// @param value Output parameter for the value
    /// @return true if the key was found, false otherwise
    bool Get(const nostd::string_view& key, std::string* value) const {
        std::string key_str(key.data(), key.size());
        auto it = entries_.find(key_str);
        if (it != entries_.end()) {
            if (value != nullptr) {
                *value = it->second;
            }
            return true;
        }
        return false;
    }

    /// Set a key-value pair
    /// @param key The key (max 256 characters, valid format: [a-z0-9_-]+ or vendor@vendor)
    /// @param value The value (max 256 characters)
    /// @return true if the entry was added, false if limits were exceeded
    bool Set(const nostd::string_view& key, const nostd::string_view& value) {
        if (entries_.size() >= kMaxKeyValuePairs) {
            return false;
        }

        std::string key_str(key.data(), key.size());
        std::string value_str(value.data(), value.size());

        // Calculate total size
        size_t new_size = CalculateTotalSize() + key_str.size() + value_str.size() + 1;  // +1 for '='
        if (new_size > kMaxTraceStateSize) {
            return false;
        }

        entries_[key_str] = value_str;
        return true;
    }

    /// Delete a key
    /// @param key The key to delete
    /// @return true if the key was found and deleted, false otherwise
    bool Delete(const nostd::string_view& key) {
        std::string key_str(key.data(), key.size());
        return entries_.erase(key_str) > 0;
    }

    /// Iterate over all entries
    /// @param callback Function to call for each entry
    /// @return true if iteration completed, false if stopped early
    bool ForEachEntry(
        bool (*callback)(const std::string& key, const std::string& value, void* context),
        void* context) const {
        for (const auto& entry : entries_) {
            if (!callback(entry.first, entry.second, context)) {
                return false;
            }
        }
        return true;
    }

    /// Encode to W3C tracestate header format
    /// @return The encoded tracestate string
    std::string ToHeader() const {
        std::string result;
        bool first = true;
        for (const auto& entry : entries_) {
            if (!first) {
                result += ',';
            }
            result += entry.first;
            result += '=';
            result += entry.second;
            first = false;
        }
        return result;
    }

    /// Parse from W3C tracestate header format
    /// @param header The tracestate header value
    /// @return The parsed TraceState
    static TraceState FromHeader(const nostd::string_view& header) {
        TraceState state;

        if (header.empty()) {
            return state;
        }

        // Split by comma
        size_t start = 0;
        size_t end = 0;
        std::string header_str(header.data(), header.size());

        while (end != std::string::npos && state.Size() < kMaxKeyValuePairs) {
            end = header_str.find(',', start);
            std::string entry = header_str.substr(start, end - start);

            // Trim whitespace
            size_t entry_start = entry.find_first_not_of(" \t");
            size_t entry_end = entry.find_last_not_of(" \t");
            if (entry_start != std::string::npos && entry_end != std::string::npos) {
                entry = entry.substr(entry_start, entry_end - entry_start + 1);
            }

            // Split by '='
            size_t eq_pos = entry.find('=');
            if (eq_pos != std::string::npos) {
                std::string key = entry.substr(0, eq_pos);
                std::string value = entry.substr(eq_pos + 1);
                state.Set(key, value);
            }

            start = end + 1;
        }

        return state;
    }

    /// Create an empty trace state
    static TraceState GetDefault() {
        return TraceState();
    }

    /// Comparison operators
    bool operator==(const TraceState& other) const {
        return entries_ == other.entries_;
    }

    bool operator!=(const TraceState& other) const {
        return entries_ != other.entries_;
    }

private:
    size_t CalculateTotalSize() const {
        size_t total = 0;
        bool first = true;
        for (const auto& entry : entries_) {
            if (!first) {
                total += 1;  // for '='
            }
            total += entry.first.size() + entry.second.size() + 1;  // +1 for '='
            first = false;
        }
        return total;
    }

    std::map<std::string, std::string> entries_;
};

}  // namespace trace
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_TRACE_TRACE_STATE_H