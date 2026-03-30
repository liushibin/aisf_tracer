#ifndef AISF_TRACE_API_TRACE_SPAN_ID_H
#define AISF_TRACE_API_TRACE_SPAN_ID_H

#include <cstdint>
#include <cstring>
#include <string>

#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace api {
namespace trace {

/// SpanId - An 8-byte (64-bit) identifier for a span within a trace
/// This is an immutable value type
class SpanId {
public:
    /// The size in bytes of the span ID (8 bytes = 64 bits)
    static constexpr size_t kSize = 8;

    /// Default constructor creates an invalid (all-zero) span ID
    SpanId() : rep_{} {}

    /// Construct from an 8-byte array
    explicit SpanId(const uint8_t* id) {
        if (id != nullptr) {
            std::memcpy(rep_, id, kSize);
        } else {
            std::memset(rep_, 0, kSize);
        }
    }

    /// Construct from a uint64_t
    explicit SpanId(uint64_t value) {
        // Store in big-endian format
        rep_[0] = static_cast<uint8_t>(value >> 56);
        rep_[1] = static_cast<uint8_t>(value >> 48);
        rep_[2] = static_cast<uint8_t>(value >> 40);
        rep_[3] = static_cast<uint8_t>(value >> 32);
        rep_[4] = static_cast<uint8_t>(value >> 24);
        rep_[5] = static_cast<uint8_t>(value >> 16);
        rep_[6] = static_cast<uint8_t>(value >> 8);
        rep_[7] = static_cast<uint8_t>(value);
    }

    /// Copy constructor
    SpanId(const SpanId& other) {
        std::memcpy(rep_, other.rep_, kSize);
    }

    /// Copy assignment
    SpanId& operator=(const SpanId& other) {
        if (this != &other) {
            std::memcpy(rep_, other.rep_, kSize);
        }
        return *this;
    }

    /// Check if this span ID is valid (not all zeros)
    bool IsValid() const {
        for (size_t i = 0; i < kSize; ++i) {
            if (rep_[i] != 0) {
                return true;
            }
        }
        return false;
    }

    /// Check if this is the invalid (all-zero) span ID
    bool IsInvalid() const {
        return !IsValid();
    }

    /// Get the underlying bytes
    const uint8_t* Data() const { return rep_; }

    /// Get as uint64_t
    uint64_t Value() const {
        uint64_t result = 0;
        for (size_t i = 0; i < kSize; ++i) {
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
    static SpanId FromHex(const nostd::string_view& hex_str) {
        SpanId result;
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

    /// Create a random span ID
    static SpanId GenerateRandom();

    /// Comparison operators
    bool operator==(const SpanId& other) const {
        return std::memcmp(rep_, other.rep_, kSize) == 0;
    }

    bool operator!=(const SpanId& other) const {
        return std::memcmp(rep_, other.rep_, kSize) != 0;
    }

    bool operator<(const SpanId& other) const {
        return std::memcmp(rep_, other.rep_, kSize) < 0;
    }

    bool operator<=(const SpanId& other) const {
        return std::memcmp(rep_, other.rep_, kSize) <= 0;
    }

    bool operator>(const SpanId& other) const {
        return std::memcmp(rep_, other.rep_, kSize) > 0;
    }

    bool operator>=(const SpanId& other) const {
        return std::memcmp(rep_, other.rep_, kSize) >= 0;
    }

private:
    uint8_t rep_[kSize];
};

}  // namespace trace
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_TRACE_SPAN_ID_H