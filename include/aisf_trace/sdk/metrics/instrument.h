#ifndef AISF_TRACE_SDK_METRICS_INSTRUMENT_H
#define AISF_TRACE_SDK_METRICS_INSTRUMENT_H

#include <atomic>
#include <map>
#include <mutex>
#include <string>
#include <vector>

#include "aisf_trace/api/metrics/counter.h"
#include "aisf_trace/api/metrics/gauge.h"
#include "aisf_trace/api/metrics/histogram.h"
#include "aisf_trace/api/metrics/up_down_counter.h"
#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/spin_lock_mutex.h"

namespace aisf_trace {
namespace sdk {
namespace metrics {

/// CounterImpl - SDK implementation of Counter
template<typename T>
class CounterImpl : public api::metrics::Counter<T> {
public:
    explicit CounterImpl(const std::string& name,
                         const std::string& description = "",
                         const std::string& unit = "")
        : name_(name), description_(description), unit_(unit), value_(0) {}

    void Add(T value, const common::AttributeMap& attributes = {}) override {
        if (value < 0) {
            return;  // Counter can only increase
        }
        common::SpinLockGuard guard(lock_);
        value_ += value;
    }

    void Add(T value, const common::KeyValueIterable& attributes) override {
        Add(value);
    }

    T GetValue() const {
        common::SpinLockGuard guard(lock_);
        return value_;
    }

    const std::string& GetName() const { return name_; }
    const std::string& GetDescription() const { return description_; }
    const std::string& GetUnit() const { return unit_; }

private:
    std::string name_;
    std::string description_;
    std::string unit_;
    T value_;
    mutable common::SpinLockMutex lock_;
};

/// GaugeImpl - SDK implementation of Gauge
template<typename T>
class GaugeImpl : public api::metrics::Gauge<T> {
public:
    explicit GaugeImpl(const std::string& name,
                       const std::string& description = "",
                       const std::string& unit = "")
        : name_(name), description_(description), unit_(unit), value_(0) {}

    void Record(T value, const common::AttributeMap& attributes = {}) override {
        common::SpinLockGuard guard(lock_);
        value_ = value;
    }

    void Record(T value, const common::KeyValueIterable& attributes) override {
        Record(value);
    }

    T GetValue() const {
        common::SpinLockGuard guard(lock_);
        return value_;
    }

    const std::string& GetName() const { return name_; }
    const std::string& GetDescription() const { return description_; }
    const std::string& GetUnit() const { return unit_; }

private:
    std::string name_;
    std::string description_;
    std::string unit_;
    T value_;
    mutable common::SpinLockMutex lock_;
};

/// HistogramImpl - SDK implementation of Histogram
template<typename T>
class HistogramImpl : public api::metrics::Histogram<T> {
public:
    explicit HistogramImpl(const std::string& name,
                           const std::string& description = "",
                           const std::string& unit = "",
                           const std::vector<T>& boundaries = {})
        : name_(name),
          description_(description),
          unit_(unit),
          boundaries_(boundaries),
          counts_(boundaries.size() + 1, 0),
          sum_(0),
          count_(0) {}

    void Record(T value, const common::AttributeMap& attributes = {}) override {
        common::SpinLockGuard guard(lock_);

        // Find the bucket
        size_t bucket = 0;
        for (size_t i = 0; i < boundaries_.size(); ++i) {
            if (value >= boundaries_[i]) {
                bucket = i + 1;
            }
        }

        counts_[bucket]++;
        sum_ += value;
        count_++;
    }

    void Record(T value, const common::KeyValueIterable& attributes) override {
        Record(value);
    }

    const std::string& GetName() const { return name_; }
    const std::string& GetDescription() const { return description_; }
    const std::string& GetUnit() const { return unit_; }
    const std::vector<T>& GetBoundaries() const { return boundaries_; }
    const std::vector<uint64_t>& GetCounts() const { return counts_; }
    T GetSum() const { return sum_; }
    uint64_t GetCount() const { return count_; }

private:
    std::string name_;
    std::string description_;
    std::string unit_;
    std::vector<T> boundaries_;
    std::vector<uint64_t> counts_;
    T sum_;
    uint64_t count_;
    mutable common::SpinLockMutex lock_;
};

/// UpDownCounterImpl - SDK implementation of UpDownCounter
template<typename T>
class UpDownCounterImpl : public api::metrics::UpDownCounter<T> {
public:
    explicit UpDownCounterImpl(const std::string& name,
                               const std::string& description = "",
                               const std::string& unit = "")
        : name_(name), description_(description), unit_(unit), value_(0) {}

    void Add(T value, const common::AttributeMap& attributes = {}) override {
        common::SpinLockGuard guard(lock_);
        value_ += value;
    }

    void Add(T value, const common::KeyValueIterable& attributes) override {
        Add(value);
    }

    T GetValue() const {
        common::SpinLockGuard guard(lock_);
        return value_;
    }

    const std::string& GetName() const { return name_; }
    const std::string& GetDescription() const { return description_; }
    const std::string& GetUnit() const { return unit_; }

private:
    std::string name_;
    std::string description_;
    std::string unit_;
    T value_;
    mutable common::SpinLockMutex lock_;
};

}  // namespace metrics
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_METRICS_INSTRUMENT_H