#ifndef AISF_TRACE_API_TRACE_TRACE_FLAGS_H
#define AISF_TRACE_API_TRACE_TRACE_FLAGS_H

#include <cstdint>
#include <cstring>
#include <string>

namespace aisf_trace {
namespace api {
namespace trace {

/// TraceFlags - 8-bit flags for a trace
/// Currently only the least significant bit is defined (sampled flag)
class TraceFlags {
public:
    /// The size in bytes of the trace flags
    static constexpr size_t kSize = 1;

    /// Flag indicating the trace is sampled
    static constexpr uint8_t kIsSampled = 1;

    /// Default constructor creates flags with no bits set
    TraceFlags() : flags_(0) {}

    /// Construct from a byte value
    explicit TraceFlags(uint8_t flags) : flags_(flags) {}

    /// Construct from a byte array
    explicit TraceFlags(const uint8_t* flags) : flags_(flags != nullptr ? flags[0] : 0) {}

    /// Check if the sampled flag is set
    bool IsSampled() const {
        return (flags_ & kIsSampled) != 0;
    }

    /// Get the underlying byte value
    uint8_t Value() const { return flags_; }

    /// Get the underlying bytes (for compatibility with TraceId/SpanId interface)
    const uint8_t* Data() const { return &flags_; }

    /// Convert to lowercase hexadecimal string
    std::string ToLowerBase16() const {
        static const char hex[] = "0123456789abcdef";
        std::string result(2, '0');
        result[0] = hex[flags_ >> 4];
        result[1] = hex[flags_ & 0xf];
        return result;
    }

    /// Create from a hex string
    static TraceFlags FromHex(const char* hex_str) {
        if (hex_str == nullptr) {
            return TraceFlags();
        }

        uint8_t byte = 0;
        for (int i = 0; i < 2 && hex_str[i] != '\0'; ++i) {
            byte <<= 4;
            char c = hex_str[i];
            if (c >= '0' && c <= '9') {
                byte |= (c - '0');
            } else if (c >= 'a' && c <= 'f') {
                byte |= (c - 'a' + 10);
            } else if (c >= 'A' && c <= 'F') {
                byte |= (c - 'A' + 10);
            }
        }
        return TraceFlags(byte);
    }

    /// With the sampled flag set
    TraceFlags WithSampled(bool sampled = true) const {
        return TraceFlags(sampled ? (flags_ | kIsSampled) : (flags_ & ~kIsSampled));
    }

    /// Comparison operators
    bool operator==(const TraceFlags& other) const {
        return flags_ == other.flags_;
    }

    bool operator!=(const TraceFlags& other) const {
        return flags_ != other.flags_;
    }

    bool operator<(const TraceFlags& other) const {
        return flags_ < other.flags_;
    }

    bool operator<=(const TraceFlags& other) const {
        return flags_ <= other.flags_;
    }

    bool operator>(const TraceFlags& other) const {
        return flags_ > other.flags_;
    }

    bool operator>=(const TraceFlags& other) const {
        return flags_ >= other.flags_;
    }

private:
    uint8_t flags_;
};

}  // namespace trace
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_TRACE_TRACE_FLAGS_H