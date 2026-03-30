#ifndef AISF_TRACE_API_TRACE_TRACE_ID_H
#define AISF_TRACE_API_TRACE_TRACE_ID_H

#include <cstdint>
#include <cstring>
#include <string>

#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace api {
namespace trace {

/// TraceId - A 16-byte (128-bit) identifier for a trace
/// This is an immutable value type
class TraceId {
public:
    /// The size in bytes of the trace ID (16 bytes = 128 bits)
    static constexpr size_t kSize = 16;

    /// Default constructor creates an invalid (all-zero) trace ID
    TraceId() : rep_{} {}

    /// Construct from a 16-byte array
    explicit TraceId(const uint8_t* id) {
        if (id != nullptr) {
            std::memcpy(rep_, id, kSize);
        } else {
            std::memset(rep_, 0, kSize);
        }
    }

    /// Construct from two uint64_t values (most significant and least significant)
    TraceId(uint64_t msb, uint64_t lsb) {
        // Store in big-endian format
        rep_[0] = static_cast<uint8_t>(msb >> 56);
        rep_[1] = static_cast<uint8_t>(msb >> 48);
        rep_[2] = static_cast<uint8_t>(msb >> 40);
        rep_[3] = static_cast<uint8_t>(msb >> 32);
        rep_[4] = static_cast<uint8_t>(msb >> 24);
        rep_[5] = static_cast<uint8_t>(msb >> 16);
        rep_[6] = static_cast<uint8_t>(msb >> 8);
        rep_[7] = static_cast<uint8_t>(msb);
        rep_[8] = static_cast<uint8_t>(lsb >> 56);
        rep_[9] = static_cast<uint8_t>(lsb >> 48);
        rep_[10] = static_cast<uint8_t>(lsb >> 40);
        rep_[11] = static_cast<uint8_t>(lsb >> 32);
        rep_[12] = static_cast<uint8_t>(lsb >> 24);
        rep_[13] = static_cast<uint8_t>(lsb >> 16);
        rep_[14] = static_cast<uint8_t>(lsb >> 8);
        rep_[15] = static_cast<uint8_t>(lsb);
    }

    /// Copy constructor
    TraceId(const TraceId& other) {
        std::memcpy(rep_, other.rep_, kSize);
    }

    /// Copy assignment
    TraceId& operator=(const TraceId& other) {
        if (this != &other) {
            std::memcpy(rep_, other.rep_, kSize);
        }
        return *this;
    }

    /// Check if this trace ID is valid (not all zeros)
    bool IsValid() const {
        for (size_t i = 0; i < kSize; ++i) {
            if (rep_[i] != 0) {
                return true;
            }
        }
        return false;
    }

    /// Check if this is the invalid (all-zero) trace ID
    bool IsInvalid() const {
        return !IsValid();
    }

    /// Get the underlying bytes
    const uint8_t* Data() const { return rep_; }

    /// Get the lower 8 bytes as uint64_t (for W3C traceparent format)
    uint64_t Lower() const {
        uint64_t result = 0;
        for (size_t i = 8; i < kSize; ++i) {
            result = (result << 8) | rep_[i];
        }
        return result;
    }

    /// Get the upper 8 bytes as uint64_t
    uint64_t Upper() const {
        uint64_t result = 0;
        for (size_t i = 0; i < 8; ++i) {
            result = (result << 8) | rep_[i];
        }
        return result;
    }

    /// Convert to lowercase hexadecimal string
    std::string ToLowerBase16() const {
        static const char hex[] = "0123456789abcdef";
        std::string result(kSize * 2, '0');
        for (size_t i = 0; i < kSize; ++i) {
            result[i * 2] = hex[rep_[i] >> 4];
            result[i * 2 + 1] = hex[rep_[i] & 0xf];
        }
        return result;
    }

    /// Create from a hex string
    static TraceId FromHex(const nostd::string_view& hex_str) {
        TraceId result;
        if (hex_str.size() >= kSize * 2) {
            for (size_t i = 0; i < kSize; ++i) {
                uint8_t byte = 0;
                for (int j = 0; j < 2; ++j) {
                    char c = hex_str[i * 2 + j];
                    byte <<= 4;
                    if (c >= '0' && c <= '9') {
                        byte |= (c - '0');
                    } else if (c >= 'a' && c <= 'f') {
                        byte |= (c - 'a' + 10);
                    } else if (c >= 'A' && c <= 'F') {
                        byte |= (c - 'A' + 10);
                    }
                }
                result.rep_[i] = byte;
            }
        }
        return result;
    }

    /// Create a random trace ID
    static TraceId GenerateRandom();

    /// Comparison operators
    bool operator==(const TraceId& other) const {
        return std::memcmp(rep_, other.rep_, kSize) == 0;
    }

    bool operator!=(const TraceId& other) const {
        return std::memcmp(rep_, other.rep_, kSize) != 0;
    }

    bool operator<(const TraceId& other) const {
        return std::memcmp(rep_, other.rep_, kSize) < 0;
    }

    bool operator<=(const TraceId& other) const {
        return std::memcmp(rep_, other.rep_, kSize) <= 0;
    }

    bool operator>(const TraceId& other) const {
        return std::memcmp(rep_, other.rep_, kSize) > 0;
    }

    bool operator>=(const TraceId& other) const {
        return std::memcmp(rep_, other.rep_, kSize) >= 0;
    }

private:
    uint8_t rep_[kSize];
};

}  // namespace trace
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_TRACE_TRACE_ID_H