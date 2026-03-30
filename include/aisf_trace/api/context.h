#ifndef AISF_TRACE_API_CONTEXT_H
#define AISF_TRACE_API_CONTEXT_H

#include <memory>
#include <mutex>
#include <unordered_map>
#include <utility>

#include "aisf_trace/api/trace/span.h"
#include "aisf_trace/common/nostd.h"
#include "aisf_trace/common/spin_lock_mutex.h"

namespace aisf_trace {
namespace context {

/// Context - A container for propagating values across API boundaries
/// Context provides a way to store and retrieve values by key, and is used
/// primarily for propagating the current span across function calls.
class Context {
public:
    /// Default constructor creates an empty context
    Context() = default;

    /// Copy constructor
    Context(const Context& other) {
        common::SpinLockGuard guard(other.lock_);
        values_ = other.values_;
    }

    /// Move constructor
    Context(Context&& other) {
        common::SpinLockGuard guard(other.lock_);
        values_ = std::move(other.values_);
    }

    /// Copy assignment
    Context& operator=(const Context& other) {
        if (this != &other) {
            common::SpinLockGuard guard1(lock_);
            common::SpinLockGuard guard2(other.lock_);
            values_ = other.values_;
        }
        return *this;
    }

    /// Move assignment
    Context& operator=(Context&& other) {
        if (this != &other) {
            common::SpinLockGuard guard1(lock_);
            common::SpinLockGuard guard2(other.lock_);
            values_ = std::move(other.values_);
        }
        return *this;
    }

    /// Set a value in the context
    /// @param key The key to store the value under
    /// @param value The value to store
    /// @return A new context with the value set
    template<typename T>
    Context WithValue(const std::string& key, std::shared_ptr<T> value) const {
        Context new_context(*this);
        common::SpinLockGuard guard(new_context.lock_);
        new_context.values_[key] = std::static_pointer_cast<void>(value);
        return new_context;
    }

    /// Get a value from the context
    /// @param key The key to look up
    /// @return The value, or nullptr if not found
    template<typename T>
    std::shared_ptr<T> GetValue(const std::string& key) const {
        common::SpinLockGuard guard(lock_);
        auto it = values_.find(key);
        if (it != values_.end()) {
            return std::static_pointer_cast<T>(it->second);
        }
        return nullptr;
    }

    /// Check if the context has a value for the given key
    /// @param key The key to check
    /// @return true if the key exists, false otherwise
    bool HasValue(const std::string& key) const {
        common::SpinLockGuard guard(lock_);
        return values_.find(key) != values_.end();
    }

    /// Get the current context
    /// @return The current context
    static Context GetCurrent();

    /// Set the current context
    /// @param context The context to set as current
    static void SetCurrent(const Context& context);

    /// Attach a context and make it the current context
    /// @param context The context to attach
    /// @return A token that can be used to restore the previous context
    static int Attach(const Context& context);

    /// Detach a context and restore the previous context
    /// @param token The token returned from Attach
    static void Detach(int token);

    /// Context key for the current span
    static const std::string kSpanKey;

private:
    mutable std::unordered_map<std::string, std::shared_ptr<void>> values_;
    mutable common::SpinLockMutex lock_;
};

/// ContextScope - RAII helper for managing context scope
class ContextScope {
public:
    explicit ContextScope(const Context& context)
        : token_(Context::Attach(context)) {}

    ~ContextScope() {
        Context::Detach(token_);
    }

    // Non-copyable and non-movable
    ContextScope(const ContextScope&) = delete;
    ContextScope& operator=(const ContextScope&) = delete;
    ContextScope(ContextScope&&) = delete;
    ContextScope& operator=(ContextScope&&) = delete;

private:
    int token_;
};

/// Get the current span from the context
/// @return The current span, or nullptr if none
inline nostd::shared_ptr<api::trace::Span> GetCurrentSpan() {
    Context ctx = Context::GetCurrent();
    return ctx.GetValue<api::trace::Span>(Context::kSpanKey);
}

/// Set a span in a context
/// @param context The context to modify
/// @param span The span to set
/// @return A new context with the span set
inline Context WithSpan(const Context& context,
                        const nostd::shared_ptr<api::trace::Span>& span) {
    return context.WithValue<api::trace::Span>(Context::kSpanKey, span);
}

/// Set the current span
/// @param span The span to set as current
/// @return A new Context with the span set
inline Context SetCurrentSpan(const nostd::shared_ptr<api::trace::Span>& span) {
    Context ctx = Context::GetCurrent();
    Context new_ctx = WithSpan(ctx, span);
    Context::SetCurrent(new_ctx);
    return new_ctx;
}

/// Create a scope with the given span as current
/// @param span The span to make current within the scope
/// @return A unique_ptr to ContextScope that will restore the previous context on destruction
inline std::unique_ptr<ContextScope> WithCurrentSpan(const nostd::shared_ptr<api::trace::Span>& span) {
    Context ctx = Context::GetCurrent();
    Context new_ctx = WithSpan(ctx, span);
    return std::unique_ptr<ContextScope>(new ContextScope(new_ctx));
}

}  // namespace context
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_CONTEXT_H