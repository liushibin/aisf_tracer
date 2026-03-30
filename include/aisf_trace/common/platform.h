#ifndef AISF_TRACE_COMMON_PLATFORM_H
#define AISF_TRACE_COMMON_PLATFORM_H

#include <cstddef>
#include <cstdint>

// Platform detection
#if defined(_WIN32) || defined(_WIN64)
    #define AISF_TRACE_PLATFORM_WINDOWS 1
#elif defined(__APPLE__) && defined(__MACH__)
    #define AISF_TRACE_PLATFORM_MACOS 1
#elif defined(__linux__)
    #define AISF_TRACE_PLATFORM_LINUX 1
#else
    #define AISF_TRACE_PLATFORM_UNKNOWN 1
#endif

// Compiler detection
#if defined(__GNUC__)
    #define AISF_TRACE_COMPILER_GCC 1
    #define AISF_TRACE_COMPILER_VERSION (__GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__)
#elif defined(_MSC_VER)
    #define AISF_TRACE_COMPILER_MSVC 1
    #define AISF_TRACE_COMPILER_VERSION _MSC_VER
#elif defined(__clang__)
    #define AISF_TRACE_COMPILER_CLANG 1
    #define AISF_TRACE_COMPILER_VERSION (__clang_major__ * 10000 + __clang_minor__ * 100 + __clang_patchlevel__)
#endif

// Export/Import macros for shared library
#if AISF_TRACE_PLATFORM_WINDOWS
    #ifdef AISF_TRACE_BUILDING
        #define AISF_TRACE_EXPORT __declspec(dllexport)
    #else
        #define AISF_TRACE_EXPORT __declspec(dllimport)
    #endif
#else
    #define AISF_TRACE_EXPORT __attribute__((visibility("default")))
#endif

// Thread-local storage (use C++11 thread_local)
#define AISF_TRACE_THREAD_LOCAL thread_local

// Inline hint
#if AISF_TRACE_COMPILER_MSVC
    #define AISF_TRACE_FORCE_INLINE __forceinline
#else
    #define AISF_TRACE_FORCE_INLINE inline __attribute__((always_inline))
#endif

// Deprecated warning
#if AISF_TRACE_COMPILER_MSVC
    #define AISF_TRACE_DEPRECATED(msg) __declspec(deprecated(msg))
#elif AISF_TRACE_COMPILER_GCC || AISF_TRACE_COMPILER_CLANG
    #define AISF_TRACE_DEPRECATED(msg) __attribute__((deprecated(msg)))
#else
    #define AISF_TRACE_DEPRECATED(msg)
#endif

// NODISCARD attribute (C++11 compatible)
#if AISF_TRACE_COMPILER_MSVC && AISF_TRACE_COMPILER_VERSION >= 1700
    #define AISF_TRACE_NODISCARD _Check_return_
#elif AISF_TRACE_COMPILER_CLANG || AISF_TRACE_COMPILER_GCC
    #define AISF_TRACE_NODISCARD __attribute__((warn_unused_result))
#else
    #define AISF_TRACE_NODISCARD
#endif

namespace aisf_trace {
namespace common {

/// Get the current thread ID
/// @return Thread ID as an unsigned long
unsigned long GetCurrentThreadId();

/// Get current process ID
/// @return Process ID as an unsigned long
unsigned long GetCurrentProcessId();

/// Get the host name
/// @param buffer Buffer to store hostname
/// @param size Size of buffer
/// @return true on success, false on failure
bool GetHostName(char* buffer, size_t size);

/// Atomic operations wrapper for C++11
template<typename T>
class Atomic {
public:
    Atomic() : value_() {}
    explicit Atomic(T value) : value_(value) {}

    T Load() const {
        return __atomic_load_n(&value_, __ATOMIC_SEQ_CST);
    }

    void Store(T value) {
        __atomic_store_n(&value_, value, __ATOMIC_SEQ_CST);
    }

    T Exchange(T value) {
        return __atomic_exchange_n(&value_, value, __ATOMIC_SEQ_CST);
    }

    bool CompareExchangeStrong(T& expected, T desired) {
        return __atomic_compare_exchange_n(&value_, &expected, desired, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    }

    T FetchAdd(T value) {
        return __atomic_fetch_add(&value_, value, __ATOMIC_SEQ_CST);
    }

    T FetchSub(T value) {
        return __atomic_fetch_sub(&value_, value, __ATOMIC_SEQ_CST);
    }

private:
    mutable T value_;
};

// Specialization for pointer types
template<typename T>
class Atomic<T*> {
public:
    Atomic() : value_(nullptr) {}
    explicit Atomic(T* value) : value_(value) {}

    T* Load() const {
        return __atomic_load_n(&value_, __ATOMIC_SEQ_CST);
    }

    void Store(T* value) {
        __atomic_store_n(&value_, value, __ATOMIC_SEQ_CST);
    }

    T* Exchange(T* value) {
        return __atomic_exchange_n(&value_, value, __ATOMIC_SEQ_CST);
    }

    bool CompareExchangeStrong(T*& expected, T* desired) {
        return __atomic_compare_exchange_n(&value_, &expected, desired, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    }

private:
    mutable T* value_;
};

/// Random number generator for IDs
class Random {
public:
    /// Generate a random 64-bit value
    static uint64_t GenerateUInt64();

    /// Generate random bytes
    static void GenerateBytes(uint8_t* buffer, size_t size);

private:
    Random() = delete;
};

}  // namespace common
}  // namespace aisf_trace

#endif  // AISF_TRACE_COMMON_PLATFORM_H