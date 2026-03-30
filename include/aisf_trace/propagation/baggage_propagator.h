#ifndef AISF_TRACE_PROPAGATION_BAGGAGE_PROPAGATOR_H
#define AISF_TRACE_PROPAGATION_BAGGAGE_PROPAGATOR_H

#include <map>
#include <memory>
#include <string>

#include "aisf_trace/propagation/text_map_propagator.h"

namespace aisf_trace {
namespace propagation {

/// Baggage - Key-value pairs that can be propagated with the trace context
/// Baggage is used to propagate application-specific data across service boundaries
class Baggage {
public:
    Baggage() = default;

    /// Get a value from the baggage
    /// @param key The key to look up
    /// @param value Output parameter for the value
    /// @return true if the key was found
    bool Get(const std::string& key, std::string* value) const {
        auto it = entries_.find(key);
        if (it != entries_.end()) {
            if (value != nullptr) {
                *value = it->second;
            }
            return true;
        }
        return false;
    }

    /// Set a value in the baggage
    /// @param key The key to set
    /// @param value The value to set
    /// @return Reference to this baggage for chaining
    Baggage& Set(const std::string& key, const std::string& value) {
        entries_[key] = value;
        return *this;
    }

    /// Remove a key from the baggage
    /// @param key The key to remove
    void Remove(const std::string& key) {
        entries_.erase(key);
    }

    /// Get all entries
    const std::map<std::string, std::string>& GetAll() const {
        return entries_;
    }

    /// Check if baggage is empty
    bool Empty() const {
        return entries_.empty();
    }

    /// Get the number of entries
    size_t Size() const {
        return entries_.size();
    }

    /// Encode to W3C baggage header format
    std::string ToHeader() const;

    /// Parse from W3C baggage header format
    static Baggage FromHeader(const std::string& header);

    /// Get the default empty baggage
    static const Baggage& EmptyBaggage();

private:
    std::map<std::string, std::string> entries_;
};

/// BaggagePropagator - Propagates baggage via the W3C baggage header
class BaggagePropagator : public TextMapPropagator {
public:
    static constexpr const char* kBaggageHeader = "baggage";

    BaggagePropagator() = default;
    ~BaggagePropagator() override = default;

    /// Inject baggage into a carrier
    void Inject(const context::Context& context,
                TextMapCarrier& carrier) override;

    /// Extract baggage from a carrier
    context::Context Extract(const context::Context& context,
                             const TextMapCarrier& carrier) override;

    /// Get the fields this propagator uses
    std::string Fields() const override {
        return kBaggageHeader;
    }

    /// Baggage context key
    static const std::string kBaggageKey;
};

/// Get baggage from context
/// @param context The context to extract from
/// @return The baggage, or empty baggage if not present
Baggage GetBaggage(const context::Context& context);

/// Set baggage in context
/// @param context The context to modify
/// @param baggage The baggage to set
/// @return A new context with the baggage set
context::Context SetBaggage(const context::Context& context, const Baggage& baggage);

/// Get a baggage value
/// @param context The context to extract from
/// @param key The key to look up
/// @param value Output parameter for the value
/// @return true if the key was found
bool GetBaggageValue(const context::Context& context,
                     const std::string& key,
                     std::string* value);

}  // namespace propagation
}  // namespace aisf_trace

#endif  // AISF_TRACE_PROPAGATION_BAGGAGE_PROPAGATOR_H