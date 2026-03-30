#ifndef AISF_TRACE_COMMON_CIRCULAR_BUFFER_H
#define AISF_TRACE_COMMON_CIRCULAR_BUFFER_H

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

#include "aisf_trace/common/spin_lock_mutex.h"

namespace aisf_trace {
namespace common {

/// Thread-safe circular buffer for batch processing
/// This implementation uses a spin lock for synchronization
template<typename T>
class CircularBuffer {
public:
    /// Create a circular buffer with the given capacity
    explicit CircularBuffer(size_t capacity)
        : buffer_(capacity),
          capacity_(capacity),
          head_(0),
          tail_(0),
          size_(0) {}

    /// Try to push an item to the buffer
    /// @param item The item to push
    /// @return true if the item was pushed, false if the buffer is full
    bool Push(const T& item) {
        SpinLockGuard guard(lock_);

        if (IsFullInternal()) {
            return false;
        }

        buffer_[tail_] = item;
        tail_ = (tail_ + 1) % capacity_;
        size_.fetch_add(1, std::memory_order_release);
        return true;
    }

    /// Try to push an item to the buffer (move semantics)
    /// @param item The item to push
    /// @return true if the item was pushed, false if the buffer is full
    bool Push(T&& item) {
        SpinLockGuard guard(lock_);

        if (IsFullInternal()) {
            return false;
        }

        buffer_[tail_] = std::move(item);
        tail_ = (tail_ + 1) % capacity_;
        size_.fetch_add(1, std::memory_order_release);
        return true;
    }

    /// Try to pop an item from the buffer
    /// @param item Output parameter for the popped item
    /// @return true if an item was popped, false if the buffer is empty
    bool Pop(T& item) {
        SpinLockGuard guard(lock_);

        if (IsEmptyInternal()) {
            return false;
        }

        item = std::move(buffer_[head_]);
        head_ = (head_ + 1) % capacity_;
        size_.fetch_sub(1, std::memory_order_release);
        return true;
    }

    /// Extract all items from the buffer
    /// @param output Vector to store the extracted items
    /// @return Number of items extracted
    size_t ExtractAll(std::vector<T>& output) {
        SpinLockGuard guard(lock_);

        size_t count = 0;
        while (!IsEmptyInternal() && output.size() < output.capacity()) {
            output.push_back(std::move(buffer_[head_]));
            head_ = (head_ + 1) % capacity_;
            count++;
        }

        size_.fetch_sub(count, std::memory_order_release);
        return count;
    }

    /// Extract up to max_items from the buffer
    /// @param output Vector to store the extracted items
    /// @param max_items Maximum number of items to extract
    /// @return Number of items extracted
    size_t Extract(std::vector<T>& output, size_t max_items) {
        SpinLockGuard guard(lock_);

        size_t count = 0;
        while (!IsEmptyInternal() && count < max_items) {
            output.push_back(std::move(buffer_[head_]));
            head_ = (head_ + 1) % capacity_;
            count++;
        }

        size_.fetch_sub(count, std::memory_order_release);
        return count;
    }

    /// Get the current number of items in the buffer
    size_t Size() const {
        return size_.load(std::memory_order_acquire);
    }

    /// Check if the buffer is empty
    bool IsEmpty() const {
        return size_.load(std::memory_order_acquire) == 0;
    }

    /// Check if the buffer is full
    bool IsFull() const {
        return size_.load(std::memory_order_acquire) == capacity_;
    }

    /// Get the capacity of the buffer
    size_t Capacity() const {
        return capacity_;
    }

    /// Clear all items from the buffer
    void Clear() {
        SpinLockGuard guard(lock_);
        head_ = 0;
        tail_ = 0;
        size_.store(0, std::memory_order_release);
        buffer_.clear();
        buffer_.resize(capacity_);
    }

private:
    bool IsEmptyInternal() const {
        return size_.load(std::memory_order_relaxed) == 0;
    }

    bool IsFullInternal() const {
        return size_.load(std::memory_order_relaxed) == capacity_;
    }

    std::vector<T> buffer_;
    size_t capacity_;
    size_t head_;
    size_t tail_;
    std::atomic<size_t> size_;
    mutable SpinLockMutex lock_;
};

/// Lock-free single-producer single-consumer circular buffer
/// This is optimized for the single-producer single-consumer pattern
/// where only one thread pushes and one thread pops
template<typename T>
class SpscCircularBuffer {
public:
    explicit SpscCircularBuffer(size_t capacity)
        : buffer_(capacity + 1),  // +1 for the circular buffer
          capacity_(capacity + 1),
          head_(0),
          tail_(0) {}

    /// Push an item (producer thread only)
    bool Push(const T& item) {
        size_t next_tail = (tail_.load(std::memory_order_relaxed) + 1) % capacity_;
        if (next_tail == head_.load(std::memory_order_acquire)) {
            return false;  // Buffer is full
        }
        buffer_[tail_.load(std::memory_order_relaxed)] = item;
        tail_.store(next_tail, std::memory_order_release);
        return true;
    }

    /// Push an item with move (producer thread only)
    bool Push(T&& item) {
        size_t next_tail = (tail_.load(std::memory_order_relaxed) + 1) % capacity_;
        if (next_tail == head_.load(std::memory_order_acquire)) {
            return false;  // Buffer is full
        }
        buffer_[tail_.load(std::memory_order_relaxed)] = std::move(item);
        tail_.store(next_tail, std::memory_order_release);
        return true;
    }

    /// Pop an item (consumer thread only)
    bool Pop(T& item) {
        if (head_.load(std::memory_order_relaxed) == tail_.load(std::memory_order_acquire)) {
            return false;  // Buffer is empty
        }
        item = std::move(buffer_[head_.load(std::memory_order_relaxed)]);
        head_.store((head_.load(std::memory_order_relaxed) + 1) % capacity_, std::memory_order_release);
        return true;
    }

    /// Get current size (approximate, may be stale)
    size_t Size() const {
        size_t tail = tail_.load(std::memory_order_acquire);
        size_t head = head_.load(std::memory_order_acquire);
        return (tail + capacity_ - head) % capacity_;
    }

    bool IsEmpty() const {
        return head_.load(std::memory_order_acquire) == tail_.load(std::memory_order_acquire);
    }

    bool IsFull() const {
        size_t next_tail = (tail_.load(std::memory_order_relaxed) + 1) % capacity_;
        return next_tail == head_.load(std::memory_order_acquire);
    }

    size_t Capacity() const {
        return capacity_ - 1;
    }

private:
    std::vector<T> buffer_;
    size_t capacity_;
    std::atomic<size_t> head_;
    std::atomic<size_t> tail_;
};

}  // namespace common
}  // namespace aisf_trace

#endif  // AISF_TRACE_COMMON_CIRCULAR_BUFFER_H