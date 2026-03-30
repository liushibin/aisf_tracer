#ifndef AISF_TRACE_PROPAGATION_TEXT_MAP_PROPAGATOR_H
#define AISF_TRACE_PROPAGATION_TEXT_MAP_PROPAGATOR_H

#include <string>

#include "aisf_trace/api/context.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace propagation {

/// TextMapCarrier - Interface for reading/writing text map headers
/// Used for context propagation over HTTP headers, message headers, etc.
class TextMapCarrier {
public:
    virtual ~TextMapCarrier() = default;

    /// Get a value from the carrier
    /// @param key The key to look up
    /// @return The value, or empty string if not found
    virtual std::string Get(const std::string& key) const = 0;

    /// Set a value in the carrier
    /// @param key The key to set
    /// @param value The value to set
    virtual void Set(const std::string& key, const std::string& value) = 0;

    /// Iterate over all keys
    /// @param callback Function to call for each key-value pair
    virtual void ForEachKey(
        bool (*callback)(const std::string& key, const std::string& value, void* context),
        void* context) const = 0;

    /// Remove a key from the carrier
    /// @param key The key to remove
    virtual void Remove(const std::string& key) {
        (void)key;
    }
};

/// TextMapPropagator - Interface for propagating context via text map
class TextMapPropagator {
public:
    virtual ~TextMapPropagator() = default;

    /// Inject context into a carrier
    /// @param context The context to inject
    /// @param carrier The carrier to inject into
    virtual void Inject(const context::Context& context,
                       TextMapCarrier& carrier) = 0;

    /// Extract context from a carrier
    /// @param context The base context to extract into
    /// @param carrier The carrier to extract from
    /// @return A new context with extracted values
    virtual context::Context Extract(const context::Context& context,
                                    const TextMapCarrier& carrier) = 0;

    /// Get the fields that this propagator injects/extracts
    /// @return A comma-separated list of field names
    virtual std::string Fields() const = 0;
};

/// CompositePropagator - Combines multiple propagators
class CompositePropagator : public TextMapPropagator {
public:
    explicit CompositePropagator(std::vector<std::unique_ptr<TextMapPropagator>> propagators)
        : propagators_(std::move(propagators)) {}

    void Inject(const context::Context& context,
                TextMapCarrier& carrier) override {
        for (auto& propagator : propagators_) {
            propagator->Inject(context, carrier);
        }
    }

    context::Context Extract(const context::Context& context,
                             const TextMapCarrier& carrier) override {
        context::Context result = context;
        for (auto& propagator : propagators_) {
            result = propagator->Extract(result, carrier);
        }
        return result;
    }

    std::string Fields() const override {
        std::string result;
        bool first = true;
        for (const auto& propagator : propagators_) {
            if (!first) {
                result += ",";
            }
            result += propagator->Fields();
            first = false;
        }
        return result;
    }

private:
    std::vector<std::unique_ptr<TextMapPropagator>> propagators_;
};

/// NoopPropagator - A propagator that does nothing
class NoopPropagator : public TextMapPropagator {
public:
    void Inject(const context::Context& context,
                TextMapCarrier& carrier) override {
        (void)context;
        (void)carrier;
    }

    context::Context Extract(const context::Context& context,
                             const TextMapCarrier& carrier) override {
        (void)carrier;
        return context;
    }

    std::string Fields() const override {
        return "";
    }
};

}  // namespace propagation
}  // namespace aisf_trace

#endif  // AISF_TRACE_PROPAGATION_TEXT_MAP_PROPAGATOR_H