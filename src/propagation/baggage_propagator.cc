#include "aisf_trace/propagation/baggage_propagator.h"

#include "aisf_trace/api/context.h"

#include <sstream>

namespace aisf_trace {
namespace propagation {

const std::string BaggagePropagator::kBaggageKey = "baggage";

std::string Baggage::ToHeader() const {
    std::string result;
    bool first = true;

    for (const auto& entry : entries_) {
        if (!first) {
            result += ',';
        }
        // URL encode key and value (simplified)
        result += entry.first;
        result += '=';
        result += entry.second;
        first = false;
    }

    return result;
}

Baggage Baggage::FromHeader(const std::string& header) {
    Baggage baggage;

    if (header.empty()) {
        return baggage;
    }

    // Split by comma
    std::stringstream ss(header);
    std::string item;

    while (std::getline(ss, item, ',')) {
        // Trim whitespace
        size_t start = item.find_first_not_of(" \t");
        size_t end = item.find_last_not_of(" \t");
        if (start == std::string::npos || end == std::string::npos) {
            continue;
        }
        item = item.substr(start, end - start + 1);

        // Split by '='
        size_t eq_pos = item.find('=');
        if (eq_pos == std::string::npos) {
            continue;
        }

        std::string key = item.substr(0, eq_pos);
        std::string value = item.substr(eq_pos + 1);

        // Handle properties (e.g., key=value;prop=value)
        size_t semi_pos = value.find(';');
        if (semi_pos != std::string::npos) {
            value = value.substr(0, semi_pos);
        }

        baggage.Set(key, value);
    }

    return baggage;
}

const Baggage& Baggage::EmptyBaggage() {
    static Baggage empty;
    return empty;
}

void BaggagePropagator::Inject(const context::Context& context,
                                TextMapCarrier& carrier) {
    auto baggage = context.GetValue<Baggage>(kBaggageKey);
    if (!baggage || baggage->Empty()) {
        return;
    }

    carrier.Set(kBaggageHeader, baggage->ToHeader());
}

context::Context BaggagePropagator::Extract(const context::Context& context,
                                             const TextMapCarrier& carrier) {
    std::string header = carrier.Get(kBaggageHeader);
    if (header.empty()) {
        return context;
    }

    auto baggage = std::make_shared<Baggage>(Baggage::FromHeader(header));
    return context.WithValue<Baggage>(kBaggageKey, baggage);
}

Baggage GetBaggage(const context::Context& context) {
    auto baggage = context.GetValue<Baggage>(BaggagePropagator::kBaggageKey);
    if (baggage) {
        return *baggage;
    }
    return Baggage();
}

context::Context SetBaggage(const context::Context& context, const Baggage& baggage) {
    auto baggage_ptr = std::make_shared<Baggage>(baggage);
    return context.WithValue<Baggage>(BaggagePropagator::kBaggageKey, baggage_ptr);
}

bool GetBaggageValue(const context::Context& context,
                     const std::string& key,
                     std::string* value) {
    auto baggage = GetBaggage(context);
    return baggage.Get(key, value);
}

}  // namespace propagation
}  // namespace aisf_trace