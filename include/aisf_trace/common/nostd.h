#ifndef AISF_TRACE_COMMON_NOSTD_H
#define AISF_TRACE_COMMON_NOSTD_H

// nostd namespace provides C++11-compatible alternatives to C++14/17/20 types
// This file provides shared_ptr, unique_ptr, span, string_view, and optional
// implementations that work with C++11

#include <cstddef>
#include <cstring>
#include <memory>
#include <string>
#include <type_traits>

namespace aisf_trace {
namespace nostd {

// ============================================================================
// shared_ptr - Just an alias for std::shared_ptr
// ============================================================================
template<typename T>
using shared_ptr = std::shared_ptr<T>;

// ============================================================================
// unique_ptr - Just an alias for std::unique_ptr
// ============================================================================
template<typename T, typename Deleter = std::default_delete<T>>
using unique_ptr = std::unique_ptr<T, Deleter>;

// ============================================================================
// span - A non-owning view over a sequence of objects (C++11 compatible)
// ============================================================================
template<typename T>
class span {
public:
    using value_type = T;
    using pointer = T*;
    using const_pointer = const T*;
    using reference = T&;
    using const_reference = const T&;
    using iterator = T*;
    using const_iterator = const T*;
    using size_type = size_t;
    using difference_type = ptrdiff_t;

    // Constructors
    span() : data_(nullptr), size_(0) {}

    span(pointer data, size_type size) : data_(data), size_(size) {}

    span(pointer first, pointer last)
        : data_(first), size_(static_cast<size_type>(last - first)) {}

    template<size_type N>
    span(T (&arr)[N]) : data_(arr), size_(N) {}

    template<size_type N>
    span(T (&arr)[N], size_type count) : data_(arr), size_(count < N ? count : N) {}

    span(const span& other) : data_(other.data_), size_(other.size_) {}

    template<typename U>
    span(const span<U>& other)
        : data_(other.data()), size_(other.size()) {}

    span& operator=(const span& other) {
        data_ = other.data_;
        size_ = other.size_;
        return *this;
    }

    // Element access
    reference operator[](size_type idx) { return data_[idx]; }
    const_reference operator[](size_type idx) const { return data_[idx]; }

    reference at(size_type idx) {
        if (idx >= size_) {
            // In a real implementation, this would throw std::out_of_range
            // For simplicity in this SDK, we just return the first element
            return data_[0];
        }
        return data_[idx];
    }

    const_reference at(size_type idx) const {
        if (idx >= size_) {
            return data_[0];
        }
        return data_[idx];
    }

    reference front() { return data_[0]; }
    const_reference front() const { return data_[0]; }
    reference back() { return data_[size_ - 1]; }
    const_reference back() const { return data_[size_ - 1]; }

    pointer data() { return data_; }
    const_pointer data() const { return data_; }

    // Iterators
    iterator begin() { return data_; }
    const_iterator begin() const { return data_; }
    const_iterator cbegin() const { return data_; }
    iterator end() { return data_ + size_; }
    const_iterator end() const { return data_ + size_; }
    const_iterator cend() const { return data_ + size_; }

    // Capacity
    size_type size() const { return size_; }
    bool empty() const { return size_ == 0; }

    // Operations
    span subspan(size_type offset, size_type count = static_cast<size_type>(-1)) const {
        if (offset > size_) {
            return span();
        }
        size_type new_size = (count > size_ - offset) ? (size_ - offset) : count;
        return span(data_ + offset, new_size);
    }

    span first(size_type count) const {
        return subspan(0, count);
    }

    span last(size_type count) const {
        return subspan(size_ > count ? size_ - count : 0, count);
    }

private:
    pointer data_;
    size_type size_;
};

// ============================================================================
// string_view - A non-owning view of a string (C++11 compatible)
// ============================================================================
class string_view {
public:
    using value_type = char;
    using const_pointer = const char*;
    using const_reference = const char&;
    using const_iterator = const char*;
    using size_type = size_t;
    using difference_type = ptrdiff_t;

    static const size_type npos = static_cast<size_type>(-1);

    // Constructors
    string_view() : data_(nullptr), size_(0) {}

    string_view(const char* str, size_type size) : data_(str), size_(size) {}

    string_view(const char* str) : data_(str), size_(str ? strlen(str) : 0) {}

    string_view(const std::string& str) : data_(str.data()), size_(str.size()) {}

    string_view(const string_view& other) : data_(other.data_), size_(other.size_) {}

    string_view& operator=(const string_view& other) {
        data_ = other.data_;
        size_ = other.size_;
        return *this;
    }

    // Element access
    const_reference operator[](size_type pos) const { return data_[pos]; }

    const_reference at(size_type pos) const {
        if (pos >= size_) {
            return data_[0];
        }
        return data_[pos];
    }

    const_reference front() const { return data_[0]; }
    const_reference back() const { return data_[size_ - 1]; }

    const_pointer data() const { return data_; }

    // Iterators
    const_iterator begin() const { return data_; }
    const_iterator cbegin() const { return data_; }
    const_iterator end() const { return data_ + size_; }
    const_iterator cend() const { return data_ + size_; }

    // Capacity
    size_type size() const { return size_; }
    size_type length() const { return size_; }
    bool empty() const { return size_ == 0; }

    // Operations
    void remove_prefix(size_type n) {
        if (n > size_) n = size_;
        data_ += n;
        size_ -= n;
    }

    void remove_suffix(size_type n) {
        if (n > size_) n = size_;
        size_ -= n;
    }

    string_view substr(size_type pos, size_type count = npos) const {
        if (pos > size_) {
            return string_view();
        }
        size_type rcount = (count > size_ - pos) ? (size_ - pos) : count;
        return string_view(data_ + pos, rcount);
    }

    int compare(string_view other) const {
        size_type rlen = (size_ < other.size_) ? size_ : other.size_;
        int ret = memcmp(data_, other.data_, rlen);
        if (ret == 0) {
            if (size_ < other.size_) ret = -1;
            else if (size_ > other.size_) ret = 1;
        }
        return ret;
    }

    bool starts_with(string_view prefix) const {
        return size_ >= prefix.size_ && memcmp(data_, prefix.data_, prefix.size_) == 0;
    }

    bool ends_with(string_view suffix) const {
        return size_ >= suffix.size_ && memcmp(data_ + size_ - suffix.size_, suffix.data_, suffix.size_) == 0;
    }

    size_type find(string_view str, size_type pos = 0) const {
        if (str.size_ == 0) return pos <= size_ ? pos : npos;
        if (str.size_ > size_) return npos;
        for (size_type i = pos; i <= size_ - str.size_; ++i) {
            if (memcmp(data_ + i, str.data_, str.size_) == 0) {
                return i;
            }
        }
        return npos;
    }

    size_type find(char c, size_type pos = 0) const {
        for (size_type i = pos; i < size_; ++i) {
            if (data_[i] == c) return i;
        }
        return npos;
    }

    // Comparison operators
    friend bool operator==(string_view lhs, string_view rhs) {
        return lhs.compare(rhs) == 0;
    }

    friend bool operator!=(string_view lhs, string_view rhs) {
        return lhs.compare(rhs) != 0;
    }

    friend bool operator<(string_view lhs, string_view rhs) {
        return lhs.compare(rhs) < 0;
    }

    friend bool operator<=(string_view lhs, string_view rhs) {
        return lhs.compare(rhs) <= 0;
    }

    friend bool operator>(string_view lhs, string_view rhs) {
        return lhs.compare(rhs) > 0;
    }

    friend bool operator>=(string_view lhs, string_view rhs) {
        return lhs.compare(rhs) >= 0;
    }

    // Conversion to std::string
    std::string to_string() const {
        return std::string(data_, size_);
    }

private:
    const_pointer data_;
    size_type size_;
};

// ============================================================================
// optional - A type that may or may not contain a value (C++11 compatible)
// ============================================================================
template<typename T>
class optional {
public:
    optional() : has_value_(false) {}

    optional(const T& value) : has_value_(true) {
        new (storage_) T(value);
    }

    optional(T&& value) : has_value_(true) {
        new (storage_) T(std::move(value));
    }

    optional(const optional& other) : has_value_(other.has_value_) {
        if (has_value_) {
            new (storage_) T(other.value());
        }
    }

    optional(optional&& other) : has_value_(other.has_value_) {
        if (has_value_) {
            new (storage_) T(std::move(other.value()));
            other.reset();
        }
    }

    ~optional() {
        reset();
    }

    optional& operator=(const optional& other) {
        if (this != &other) {
            reset();
            if (other.has_value_) {
                new (storage_) T(other.value());
                has_value_ = true;
            }
        }
        return *this;
    }

    optional& operator=(optional&& other) {
        if (this != &other) {
            reset();
            if (other.has_value_) {
                new (storage_) T(std::move(other.value()));
                has_value_ = true;
                other.reset();
            }
        }
        return *this;
    }

    optional& operator=(const T& value) {
        reset();
        new (storage_) T(value);
        has_value_ = true;
        return *this;
    }

    optional& operator=(T&& value) {
        reset();
        new (storage_) T(std::move(value));
        has_value_ = true;
        return *this;
    }

    // Observers
    bool has_value() const { return has_value_; }
    explicit operator bool() const { return has_value_; }

    T& value() & {
        return *reinterpret_cast<T*>(storage_);
    }

    const T& value() const & {
        return *reinterpret_cast<const T*>(storage_);
    }

    T&& value() && {
        return std::move(*reinterpret_cast<T*>(storage_));
    }

    const T&& value() const && {
        return std::move(*reinterpret_cast<const T*>(storage_));
    }

    template<typename U>
    T value_or(U&& default_value) const {
        return has_value_ ? value() : static_cast<T>(std::forward<U>(default_value));
    }

    T& operator*() & { return value(); }
    const T& operator*() const & { return value(); }
    T&& operator*() && { return std::move(value()); }
    const T&& operator*() const && { return std::move(value()); }

    T* operator->() { return &value(); }
    const T* operator->() const { return &value(); }

    // Modifiers
    void reset() {
        if (has_value_) {
            value().~T();
            has_value_ = false;
        }
    }

    template<typename... Args>
    void emplace(Args&&... args) {
        reset();
        new (storage_) T(std::forward<Args>(args)...);
        has_value_ = true;
    }

    // Comparison
    friend bool operator==(const optional& lhs, const optional& rhs) {
        if (lhs.has_value_ != rhs.has_value_) return false;
        if (!lhs.has_value_) return true;
        return lhs.value() == rhs.value();
    }

    friend bool operator!=(const optional& lhs, const optional& rhs) {
        return !(lhs == rhs);
    }

    friend bool operator<(const optional& lhs, const optional& rhs) {
        if (!rhs.has_value_) return false;
        if (!lhs.has_value_) return true;
        return lhs.value() < rhs.value();
    }

    friend bool operator<=(const optional& lhs, const optional& rhs) {
        return !(rhs < lhs);
    }

    friend bool operator>(const optional& lhs, const optional& rhs) {
        return rhs < lhs;
    }

    friend bool operator>=(const optional& lhs, const optional& rhs) {
        return !(lhs < rhs);
    }

private:
    alignas(T) char storage_[sizeof(T)];
    bool has_value_;
};

// Helper to create optional
template<typename T>
optional<T> make_optional(const T& value) {
    return optional<T>(value);
}

template<typename T>
optional<T> make_optional(T&& value) {
    return optional<T>(std::move(value));
}

}  // namespace nostd
}  // namespace aisf_trace

#endif  // AISF_TRACE_COMMON_NOSTD_H