#ifndef AISF_TRACE_COMMON_ATTRIBUTE_H
#define AISF_TRACE_COMMON_ATTRIBUTE_H

#include <cstdint>
#include <cstring>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace aisf_trace {
namespace common {

/// Forward declarations
class AttributeValue;
class KeyValueIterable;

/// Attribute value type enumeration
enum class AttributeValueType {
    kBool,
    kInt,
    kInt64,
    kUInt,
    kUInt64,
    kDouble,
    kString,
    kBoolArray,
    kIntArray,
    kInt64Array,
    kUIntArray,
    kUInt64Array,
    kDoubleArray,
    kStringArray,
    kNull
};

/// Simple optional template for C++11 compatibility
template<typename T>
class Optional {
public:
    Optional() : has_value_(false) {}
    Optional(const T& value) : has_value_(true), value_(value) {}
    Optional(T&& value) : has_value_(true), value_(std::move(value)) {}

    Optional(const Optional& other) : has_value_(other.has_value_), value_(other.value_) {}
    Optional& operator=(const Optional& other) {
        has_value_ = other.has_value_;
        value_ = other.value_;
        return *this;
    }

    Optional(Optional&& other) : has_value_(other.has_value_), value_(std::move(other.value_)) {
        other.has_value_ = false;
    }

    Optional& operator=(Optional&& other) {
        has_value_ = other.has_value_;
        value_ = std::move(other.value_);
        other.has_value_ = false;
        return *this;
    }

    bool HasValue() const { return has_value_; }
    explicit operator bool() const { return has_value_; }

    const T& Value() const { return value_; }
    T& Value() { return value_; }

    const T& ValueOr(const T& default_value) const {
        return has_value_ ? value_ : default_value;
    }

    void Reset() { has_value_ = false; }

    bool operator==(const Optional& other) const {
        if (has_value_ != other.has_value_) return false;
        if (!has_value_) return true;
        return value_ == other.value_;
    }

    bool operator!=(const Optional& other) const { return !(*this == other); }

private:
    bool has_value_;
    T value_;
};

/// Attribute value - supports various types for OpenTelemetry attributes
class AttributeValue {
public:
    /// Default constructor creates a null value
    AttributeValue() : type_(AttributeValueType::kNull) {}

    /// Construct from bool
    explicit AttributeValue(bool value) : type_(AttributeValueType::kBool) {
        value_.bool_val = value;
    }

    /// Construct from int
    explicit AttributeValue(int value) : type_(AttributeValueType::kInt) {
        value_.int_val = value;
    }

    /// Construct from int64_t
    explicit AttributeValue(int64_t value) : type_(AttributeValueType::kInt64) {
        value_.int64_val = value;
    }

    /// Construct from unsigned int
    explicit AttributeValue(unsigned int value) : type_(AttributeValueType::kUInt) {
        value_.uint_val = value;
    }

    /// Construct from uint64_t
    explicit AttributeValue(uint64_t value) : type_(AttributeValueType::kUInt64) {
        value_.uint64_val = value;
    }

    /// Construct from double
    explicit AttributeValue(double value) : type_(AttributeValueType::kDouble) {
        value_.double_val = value;
    }

    /// Construct from string
    explicit AttributeValue(const std::string& value) : type_(AttributeValueType::kString) {
        new (&value_.string_val) std::string(value);
    }

    /// Construct from C-string
    explicit AttributeValue(const char* value) : type_(AttributeValueType::kString) {
        new (&value_.string_val) std::string(value);
    }

    /// Construct from bool array
    explicit AttributeValue(const std::vector<bool>& value) : type_(AttributeValueType::kBoolArray) {
        new (&value_.bool_array) std::vector<bool>(value);
    }

    /// Construct from int array
    explicit AttributeValue(const std::vector<int>& value) : type_(AttributeValueType::kIntArray) {
        new (&value_.int_array) std::vector<int>(value);
    }

    /// Construct from int64_t array
    explicit AttributeValue(const std::vector<int64_t>& value) : type_(AttributeValueType::kInt64Array) {
        new (&value_.int64_array) std::vector<int64_t>(value);
    }

    /// Construct from unsigned int array
    explicit AttributeValue(const std::vector<unsigned int>& value) : type_(AttributeValueType::kUIntArray) {
        new (&value_.uint_array) std::vector<unsigned int>(value);
    }

    /// Construct from uint64_t array
    explicit AttributeValue(const std::vector<uint64_t>& value) : type_(AttributeValueType::kUInt64Array) {
        new (&value_.uint64_array) std::vector<uint64_t>(value);
    }

    /// Construct from double array
    explicit AttributeValue(const std::vector<double>& value) : type_(AttributeValueType::kDoubleArray) {
        new (&value_.double_array) std::vector<double>(value);
    }

    /// Construct from string array
    explicit AttributeValue(const std::vector<std::string>& value) : type_(AttributeValueType::kStringArray) {
        new (&value_.string_array) std::vector<std::string>(value);
    }

    /// Copy constructor
    AttributeValue(const AttributeValue& other) : type_(other.type_) {
        CopyFrom(other);
    }

    /// Move constructor
    AttributeValue(AttributeValue&& other) : type_(other.type_) {
        MoveFrom(std::move(other));
        other.type_ = AttributeValueType::kNull;
    }

    /// Destructor
    ~AttributeValue() {
        Destroy();
    }

    /// Copy assignment
    AttributeValue& operator=(const AttributeValue& other) {
        if (this != &other) {
            Destroy();
            type_ = other.type_;
            CopyFrom(other);
        }
        return *this;
    }

    /// Move assignment
    AttributeValue& operator=(AttributeValue&& other) {
        if (this != &other) {
            Destroy();
            type_ = other.type_;
            MoveFrom(std::move(other));
            other.type_ = AttributeValueType::kNull;
        }
        return *this;
    }

    /// Get the type of this attribute value
    AttributeValueType GetType() const { return type_; }

    /// Check if null
    bool IsNull() const { return type_ == AttributeValueType::kNull; }

    /// Get value methods
    bool GetBool() const { return value_.bool_val; }
    int GetInt() const { return value_.int_val; }
    int64_t GetInt64() const { return value_.int64_val; }
    unsigned int GetUInt() const { return value_.uint_val; }
    uint64_t GetUInt64() const { return value_.uint64_val; }
    double GetDouble() const { return value_.double_val; }
    const std::string& GetString() const { return value_.string_val; }

    const std::vector<bool>& GetBoolArray() const { return value_.bool_array; }
    const std::vector<int>& GetIntArray() const { return value_.int_array; }
    const std::vector<int64_t>& GetInt64Array() const { return value_.int64_array; }
    const std::vector<unsigned int>& GetUIntArray() const { return value_.uint_array; }
    const std::vector<uint64_t>& GetUInt64Array() const { return value_.uint64_array; }
    const std::vector<double>& GetDoubleArray() const { return value_.double_array; }
    const std::vector<std::string>& GetStringArray() const { return value_.string_array; }

    /// Comparison operators
    bool operator==(const AttributeValue& other) const;
    bool operator!=(const AttributeValue& other) const { return !(*this == other); }

private:
    void Destroy();
    void CopyFrom(const AttributeValue& other);
    void MoveFrom(AttributeValue&& other);

    AttributeValueType type_;

    union ValueStorage {
        bool bool_val;
        int int_val;
        int64_t int64_val;
        unsigned int uint_val;
        uint64_t uint64_val;
        double double_val;
        std::string string_val;
        std::vector<bool> bool_array;
        std::vector<int> int_array;
        std::vector<int64_t> int64_array;
        std::vector<unsigned int> uint_array;
        std::vector<uint64_t> uint64_array;
        std::vector<double> double_array;
        std::vector<std::string> string_array;

        ValueStorage() { memset(this, 0, sizeof(ValueStorage)); }
        ~ValueStorage() {}
    } value_;
};

/// Key-value attribute map
using AttributeMap = std::map<std::string, AttributeValue>;

}  // namespace common
}  // namespace aisf_trace

#endif  // AISF_TRACE_COMMON_ATTRIBUTE_H