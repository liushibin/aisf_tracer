#ifndef AISF_TRACE_COMMON_TIMESTAMP_H
#define AISF_TRACE_COMMON_TIMESTAMP_H

#include <cinttypes>
#include <chrono>
#include <cstdint>
#include <ctime>
#include <string>

namespace aisf_trace {
namespace common {

/// Represents a point in time with nanosecond precision
class Timestamp {
public:
    /// Default constructor creates an invalid timestamp
    Timestamp() : nanoseconds_(0) {}

    /// Construct from nanoseconds since epoch
    explicit Timestamp(uint64_t nanoseconds) : nanoseconds_(nanoseconds) {}

    /// Construct from a time_point
    template<typename Clock, typename Duration>
    explicit Timestamp(const std::chrono::time_point<Clock, Duration>& time_point) {
        auto duration = time_point.time_since_epoch();
        nanoseconds_ = static_cast<uint64_t>(
            std::chrono::duration_cast<std::chrono::nanoseconds>(duration).count());
    }

    /// Get nanoseconds since Unix epoch
    uint64_t NanosecondsSinceEpoch() const { return nanoseconds_; }

    /// Get seconds since Unix epoch
    uint64_t SecondsSinceEpoch() const { return nanoseconds_ / 1000000000ULL; }

    /// Get milliseconds since Unix epoch
    uint64_t MillisecondsSinceEpoch() const { return nanoseconds_ / 1000000ULL; }

    /// Get microseconds since Unix epoch
    uint64_t MicrosecondsSinceEpoch() const { return nanoseconds_ / 1000ULL; }

    /// Check if timestamp is valid (non-zero)
    bool IsValid() const { return nanoseconds_ != 0; }

    /// Check if timestamp is zero
    bool IsZero() const { return nanoseconds_ == 0; }

    /// Convert to ISO 8601 string format
    std::string ToISO8601() const {
        if (IsZero()) {
            return "";
        }

        time_t seconds = static_cast<time_t>(SecondsSinceEpoch());
        uint64_t nanos = nanoseconds_ % 1000000000ULL;

        struct tm tm_result;
#ifdef _WIN32
        gmtime_s(&tm_result, &seconds);
#else
        gmtime_r(&seconds, &tm_result);
#endif

        char buffer[64];
        strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%S", &tm_result);

        char result[80];
        snprintf(result, sizeof(result), "%s.%09" PRIu64 "Z", buffer, nanos);
        return std::string(result);
    }

    /// Convert to time_point
    template<typename Clock = std::chrono::system_clock>
    std::chrono::time_point<Clock> ToTimePoint() const {
        auto duration = std::chrono::nanoseconds(nanoseconds_);
        return std::chrono::time_point<Clock>(duration);
    }

    /// Arithmetic operators
    Timestamp operator+(const std::chrono::nanoseconds& duration) const {
        return Timestamp(nanoseconds_ + static_cast<uint64_t>(duration.count()));
    }

    Timestamp operator-(const std::chrono::nanoseconds& duration) const {
        if (static_cast<uint64_t>(duration.count()) > nanoseconds_) {
            return Timestamp(0);
        }
        return Timestamp(nanoseconds_ - static_cast<uint64_t>(duration.count()));
    }

    std::chrono::nanoseconds operator-(const Timestamp& other) const {
        return std::chrono::nanoseconds(static_cast<int64_t>(nanoseconds_ - other.nanoseconds_));
    }

    /// Comparison operators
    bool operator==(const Timestamp& other) const { return nanoseconds_ == other.nanoseconds_; }
    bool operator!=(const Timestamp& other) const { return nanoseconds_ != other.nanoseconds_; }
    bool operator<(const Timestamp& other) const { return nanoseconds_ < other.nanoseconds_; }
    bool operator<=(const Timestamp& other) const { return nanoseconds_ <= other.nanoseconds_; }
    bool operator>(const Timestamp& other) const { return nanoseconds_ > other.nanoseconds_; }
    bool operator>=(const Timestamp& other) const { return nanoseconds_ >= other.nanoseconds_; }

    /// Factory: Create timestamp from time_point
    template<typename Clock, typename Duration>
    static Timestamp FromTimePoint(const std::chrono::time_point<Clock, Duration>& time_point) {
        return Timestamp(time_point);
    }

    /// Factory: Get current time as timestamp
    static Timestamp Now() {
        return Timestamp(std::chrono::system_clock::now());
    }

    /// Factory: Create timestamp from Unix time (seconds since epoch)
    static Timestamp FromUnixTime(uint64_t seconds, uint64_t nanoseconds = 0) {
        return Timestamp(seconds * 1000000000ULL + nanoseconds);
    }

    /// Factory: Create timestamp from milliseconds since epoch
    static Timestamp FromMilliseconds(uint64_t milliseconds) {
        return Timestamp(milliseconds * 1000000ULL);
    }

    /// Factory: Create timestamp from microseconds since epoch
    static Timestamp FromMicroseconds(uint64_t microseconds) {
        return Timestamp(microseconds * 1000ULL);
    }

    /// Factory: Create timestamp from nanoseconds since epoch
    static Timestamp FromNanoseconds(uint64_t nanoseconds) {
        return Timestamp(nanoseconds);
    }

private:
    uint64_t nanoseconds_;
};

/// Duration class for measuring time intervals
class Duration {
public:
    Duration() : nanoseconds_(0) {}
    explicit Duration(int64_t nanoseconds) : nanoseconds_(nanoseconds) {}
    explicit Duration(std::chrono::nanoseconds ns) : nanoseconds_(ns.count()) {}

    int64_t Nanoseconds() const { return nanoseconds_; }
    int64_t Microseconds() const { return nanoseconds_ / 1000; }
    int64_t Milliseconds() const { return nanoseconds_ / 1000000; }
    int64_t Seconds() const { return nanoseconds_ / 1000000000; }

    bool IsZero() const { return nanoseconds_ == 0; }
    bool IsPositive() const { return nanoseconds_ > 0; }
    bool IsNegative() const { return nanoseconds_ < 0; }

    /// Factory methods
    static Duration Zero() { return Duration(0); }
    static Duration Nanoseconds(int64_t ns) { return Duration(ns); }
    static Duration Microseconds(int64_t us) { return Duration(us * 1000); }
    static Duration Milliseconds(int64_t ms) { return Duration(ms * 1000000); }
    static Duration Seconds(int64_t s) { return Duration(s * 1000000000); }
    static Duration Minutes(int64_t m) { return Duration(m * 60000000000LL); }
    static Duration Hours(int64_t h) { return Duration(h * 3600000000000LL); }

    /// Arithmetic operators
    Duration operator+(const Duration& other) const {
        return Duration(nanoseconds_ + other.nanoseconds_);
    }

    Duration operator-(const Duration& other) const {
        return Duration(nanoseconds_ - other.nanoseconds_);
    }

    Duration operator*(int64_t multiplier) const {
        return Duration(nanoseconds_ * multiplier);
    }

    Duration operator/(int64_t divisor) const {
        return Duration(nanoseconds_ / divisor);
    }

    Duration operator-() const {
        return Duration(-nanoseconds_);
    }

    Duration& operator+=(const Duration& other) {
        nanoseconds_ += other.nanoseconds_;
        return *this;
    }

    Duration& operator-=(const Duration& other) {
        nanoseconds_ -= other.nanoseconds_;
        return *this;
    }

    /// Comparison operators
    bool operator==(const Duration& other) const { return nanoseconds_ == other.nanoseconds_; }
    bool operator!=(const Duration& other) const { return nanoseconds_ != other.nanoseconds_; }
    bool operator<(const Duration& other) const { return nanoseconds_ < other.nanoseconds_; }
    bool operator<=(const Duration& other) const { return nanoseconds_ <= other.nanoseconds_; }
    bool operator>(const Duration& other) const { return nanoseconds_ > other.nanoseconds_; }
    bool operator>=(const Duration& other) const { return nanoseconds_ >= other.nanoseconds_; }

    /// Convert to std::chrono::duration
    std::chrono::nanoseconds ToChrono() const {
        return std::chrono::nanoseconds(nanoseconds_);
    }

private:
    int64_t nanoseconds_;
};

/// Stopwatch for measuring elapsed time
class Stopwatch {
public:
    Stopwatch() : start_time_(std::chrono::steady_clock::now()) {}

    /// Reset the stopwatch
    void Reset() {
        start_time_ = std::chrono::steady_clock::now();
    }

    /// Get elapsed duration
    Duration Elapsed() const {
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(now - start_time_);
        return Duration(elapsed.count());
    }

    /// Get elapsed time in milliseconds
    int64_t ElapsedMilliseconds() const {
        return Elapsed().Milliseconds();
    }

    /// Get elapsed time in microseconds
    int64_t ElapsedMicroseconds() const {
        return Elapsed().Microseconds();
    }

private:
    std::chrono::steady_clock::time_point start_time_;
};

}  // namespace common
}  // namespace aisf_trace

#endif  // AISF_TRACE_COMMON_TIMESTAMP_H