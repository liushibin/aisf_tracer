#ifndef AISF_TRACE_COMMON_KEY_VALUE_ITERABLE_H
#define AISF_TRACE_COMMON_KEY_VALUE_ITERABLE_H

#include "aisf_trace/common/attribute.h"

#include <functional>
#include <map>
#include <vector>

namespace aisf_trace {
namespace common {

/// Interface for iterating over key-value pairs
/// Used for passing attributes to spans, metrics, and logs
class KeyValueIterable {
public:
    virtual ~KeyValueIterable() = default;

    /// Iterate over all key-value pairs
    /// @param callback Function to call for each key-value pair
    /// @return true if iteration completed, false if stopped early
    virtual bool ForEachKeyValue(
        std::function<bool(const std::string& key, const AttributeValue& value)> callback) const = 0;

    /// Get the number of key-value pairs
    virtual size_t Size() const = 0;

    /// Check if empty
    bool IsEmpty() const { return Size() == 0; }
};

/// Map-based implementation of KeyValueIterable
class KeyValueIterableMap : public KeyValueIterable {
public:
    explicit KeyValueIterableMap(const AttributeMap& map) : map_(map) {}

    bool ForEachKeyValue(
        std::function<bool(const std::string& key, const AttributeValue& value)> callback) const override {
        for (const auto& kv : map_) {
            if (!callback(kv.first, kv.second)) {
                return false;
            }
        }
        return true;
    }

    size_t Size() const override { return map_.size(); }

private:
    const AttributeMap& map_;
};

/// Vector-based implementation of KeyValueIterable
class KeyValueIterableVector : public KeyValueIterable {
public:
    using Pair = std::pair<std::string, AttributeValue>;

    explicit KeyValueIterableVector(const std::vector<Pair>& pairs) : pairs_(pairs) {}

    bool ForEachKeyValue(
        std::function<bool(const std::string& key, const AttributeValue& value)> callback) const override {
        for (const auto& pair : pairs_) {
            if (!callback(pair.first, pair.second)) {
                return false;
            }
        }
        return true;
    }

    size_t Size() const override { return pairs_.size(); }

private:
    const std::vector<Pair>& pairs_;
};

/// Empty implementation of KeyValueIterable
class KeyValueIterableEmpty : public KeyValueIterable {
public:
    static const KeyValueIterableEmpty& Instance() {
        static KeyValueIterableEmpty instance;
        return instance;
    }

    bool ForEachKeyValue(
        std::function<bool(const std::string& key, const AttributeValue& value)> callback) const override {
        (void)callback;
        return true;
    }

    size_t Size() const override { return 0; }

private:
    KeyValueIterableEmpty() = default;
};

/// Builder for creating key-value pairs easily
class KeyValueBuilder {
public:
    KeyValueBuilder& Add(const std::string& key, bool value) {
        pairs_.push_back({key, AttributeValue(value)});
        return *this;
    }

    KeyValueBuilder& Add(const std::string& key, int value) {
        pairs_.push_back({key, AttributeValue(value)});
        return *this;
    }

    KeyValueBuilder& Add(const std::string& key, int64_t value) {
        pairs_.push_back({key, AttributeValue(value)});
        return *this;
    }

    KeyValueBuilder& Add(const std::string& key, uint64_t value) {
        pairs_.push_back({key, AttributeValue(value)});
        return *this;
    }

    KeyValueBuilder& Add(const std::string& key, double value) {
        pairs_.push_back({key, AttributeValue(value)});
        return *this;
    }

    KeyValueBuilder& Add(const std::string& key, const char* value) {
        pairs_.push_back({key, AttributeValue(value)});
        return *this;
    }

    KeyValueBuilder& Add(const std::string& key, const std::string& value) {
        pairs_.push_back({key, AttributeValue(value)});
        return *this;
    }

    KeyValueBuilder& Add(const std::string& key, const std::vector<int64_t>& value) {
        pairs_.push_back({key, AttributeValue(value)});
        return *this;
    }

    KeyValueBuilder& Add(const std::string& key, const std::vector<double>& value) {
        pairs_.push_back({key, AttributeValue(value)});
        return *this;
    }

    KeyValueBuilder& Add(const std::string& key, const std::vector<std::string>& value) {
        pairs_.push_back({key, AttributeValue(value)});
        return *this;
    }

    const std::vector<std::pair<std::string, AttributeValue>>& GetPairs() const {
        return pairs_;
    }

    size_t Size() const { return pairs_.size(); }

    bool IsEmpty() const { return pairs_.empty(); }

    KeyValueIterableVector ToIterable() const {
        return KeyValueIterableVector(pairs_);
    }

    AttributeMap ToMap() const {
        AttributeMap map;
        for (const auto& pair : pairs_) {
            map[pair.first] = pair.second;
        }
        return map;
    }

private:
    std::vector<std::pair<std::string, AttributeValue>> pairs_;
};

}  // namespace common
}  // namespace aisf_trace

#endif  // AISF_TRACE_COMMON_KEY_VALUE_ITERABLE_H