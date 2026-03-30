#ifndef AISF_TRACE_COMMON_SPIN_LOCK_MUTEX_H
#define AISF_TRACE_COMMON_SPIN_LOCK_MUTEX_H

#include <atomic>
#include <thread>

namespace aisf_trace {
namespace common {

/// A simple spin lock mutex for C++11
/// This is a lightweight mutex that busy-waits instead of yielding to the OS scheduler
class SpinLockMutex {
public:
    SpinLockMutex() : locked_(false) {}

    /// Acquire the lock, spinning until it becomes available
    void Lock() {
        while (locked_.exchange(true, std::memory_order_acquire)) {
            // Spin with exponential backoff
            int backoff = 1;
            while (locked_.load(std::memory_order_relaxed)) {
                for (int i = 0; i < backoff; ++i) {
                    // Pause instruction hint for x86 (reduces power consumption during spin)
#if defined(__x86_64__) || defined(_M_X64)
                    __asm__ __volatile__("pause" ::: "memory");
#elif defined(__aarch64__)
                    __asm__ __volatile__("yield" ::: "memory");
#endif
                }
                // Exponential backoff with max
                backoff = backoff < 64 ? backoff * 2 : backoff;

                // Yield to other threads periodically to avoid starvation
                if (backoff >= 64) {
                    std::this_thread::yield();
                    backoff = 1;
                }
            }
        }
    }

    /// Try to acquire the lock without blocking
    /// @return true if the lock was acquired, false otherwise
    bool TryLock() {
        return !locked_.exchange(true, std::memory_order_acquire);
    }

    /// Release the lock
    void Unlock() {
        locked_.store(false, std::memory_order_release);
    }

    // Non-copyable and non-movable
    SpinLockMutex(const SpinLockMutex&) = delete;
    SpinLockMutex& operator=(const SpinLockMutex&) = delete;
    SpinLockMutex(SpinLockMutex&&) = delete;
    SpinLockMutex& operator=(SpinLockMutex&&) = delete;

private:
    std::atomic<bool> locked_;
};

/// RAII wrapper for SpinLockMutex
class SpinLockGuard {
public:
    explicit SpinLockGuard(SpinLockMutex& mutex) : mutex_(mutex) {
        mutex_.Lock();
    }

    ~SpinLockGuard() {
        mutex_.Unlock();
    }

    // Non-copyable and non-movable
    SpinLockGuard(const SpinLockGuard&) = delete;
    SpinLockGuard& operator=(const SpinLockGuard&) = delete;
    SpinLockGuard(SpinLockGuard&&) = delete;
    SpinLockGuard& operator=(SpinLockGuard&&) = delete;

private:
    SpinLockMutex& mutex_;
};

/// Read-write lock for single-writer, multiple-reader pattern
/// Implemented using atomics for C++11 compatibility
class ReadWriteLock {
public:
    ReadWriteLock() : readers_(0), writer_(false) {}

    /// Acquire shared (read) lock
    void LockShared() {
        while (true) {
            // Wait if there's a writer
            while (writer_.load(std::memory_order_acquire)) {
                std::this_thread::yield();
            }
            // Increment reader count
            readers_.fetch_add(1, std::memory_order_acquire);
            // Double-check no writer appeared
            if (!writer_.load(std::memory_order_acquire)) {
                return;  // Successfully acquired read lock
            }
            // Writer appeared, back off
            readers_.fetch_sub(1, std::memory_order_release);
        }
    }

    /// Release shared (read) lock
    void UnlockShared() {
        readers_.fetch_sub(1, std::memory_order_release);
    }

    /// Acquire exclusive (write) lock
    void LockExclusive() {
        // Wait for other writers
        while (writer_.exchange(true, std::memory_order_acquire)) {
            std::this_thread::yield();
        }
        // Wait for all readers to finish
        while (readers_.load(std::memory_order_acquire) > 0) {
            std::this_thread::yield();
        }
    }

    /// Release exclusive (write) lock
    void UnlockExclusive() {
        writer_.store(false, std::memory_order_release);
    }

    // Non-copyable and non-movable
    ReadWriteLock(const ReadWriteLock&) = delete;
    ReadWriteLock& operator=(const ReadWriteLock&) = delete;
    ReadWriteLock(ReadWriteLock&&) = delete;
    ReadWriteLock& operator=(ReadWriteLock&&) = delete;

private:
    std::atomic<int> readers_;
    std::atomic<bool> writer_;
};

/// RAII wrapper for shared (read) lock
class ReadLockGuard {
public:
    explicit ReadLockGuard(ReadWriteLock& lock) : lock_(lock) {
        lock_.LockShared();
    }

    ~ReadLockGuard() {
        lock_.UnlockShared();
    }

    ReadLockGuard(const ReadLockGuard&) = delete;
    ReadLockGuard& operator=(const ReadLockGuard&) = delete;

private:
    ReadWriteLock& lock_;
};

/// RAII wrapper for exclusive (write) lock
class WriteLockGuard {
public:
    explicit WriteLockGuard(ReadWriteLock& lock) : lock_(lock) {
        lock_.LockExclusive();
    }

    ~WriteLockGuard() {
        lock_.UnlockExclusive();
    }

    WriteLockGuard(const WriteLockGuard&) = delete;
    WriteLockGuard& operator=(const WriteLockGuard&) = delete;

private:
    ReadWriteLock& lock_;
};

}  // namespace common
}  // namespace aisf_trace

#endif  // AISF_TRACE_COMMON_SPIN_LOCK_MUTEX_H