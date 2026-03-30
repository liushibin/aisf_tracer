#ifndef AISF_TRACE_API_TRACE_SPAN_H
#define AISF_TRACE_API_TRACE_SPAN_H

#include <string>
#include <vector>

#include "aisf_trace/api/trace/end_span_options.h"
#include "aisf_trace/api/trace/span_context.h"
#include "aisf_trace/api/trace/start_span_options.h"
#include "aisf_trace/api/trace/status_code.h"
#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/key_value_iterable.h"
#include "aisf_trace/common/timestamp.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace api {
namespace trace {

/// Event - An event that occurred during the span
struct Event {
    std::string name;
    common::Timestamp timestamp;
    common::AttributeMap attributes;

    Event() = default;
    explicit Event(const std::string& n) : name(n), timestamp(common::Timestamp::Now()) {}
    Event(const std::string& n, const common::Timestamp& ts)
        : name(n), timestamp(ts) {}
    Event(const std::string& n, const common::Timestamp& ts, const common::AttributeMap& attrs)
        : name(n), timestamp(ts), attributes(attrs) {}
};

/// Span - Abstract interface for a span
/// A span represents a unit of work within a trace
class Span {
public:
    virtual ~Span() = default;

    /// Set an attribute on the span
    /// @param key The attribute name
    /// @param value The attribute value
    virtual void SetAttribute(const std::string& key,
                              const common::AttributeValue& value) = 0;

    /// Set an attribute (convenience overload for common types)
    virtual void SetAttribute(const std::string& key, bool value) {
        SetAttribute(key, common::AttributeValue(value));
    }

    virtual void SetAttribute(const std::string& key, int value) {
        SetAttribute(key, common::AttributeValue(value));
    }

    virtual void SetAttribute(const std::string& key, int64_t value) {
        SetAttribute(key, common::AttributeValue(value));
    }

    virtual void SetAttribute(const std::string& key, uint64_t value) {
        SetAttribute(key, common::AttributeValue(value));
    }

    virtual void SetAttribute(const std::string& key, double value) {
        SetAttribute(key, common::AttributeValue(value));
    }

    virtual void SetAttribute(const std::string& key, const char* value) {
        SetAttribute(key, common::AttributeValue(value));
    }

    virtual void SetAttribute(const std::string& key, const std::string& value) {
        SetAttribute(key, common::AttributeValue(value));
    }

    /// Add an event to the span
    /// @param name The event name
    virtual void AddEvent(const std::string& name) = 0;

    /// Add an event with a specific timestamp
    /// @param name The event name
    /// @param timestamp The event timestamp
    virtual void AddEvent(const std::string& name,
                          const common::Timestamp& timestamp) = 0;

    /// Add an event with attributes
    /// @param name The event name
    /// @param attributes The event attributes
    virtual void AddEvent(const std::string& name,
                          const common::AttributeMap& attributes) = 0;

    /// Add an event with timestamp and attributes
    /// @param name The event name
    /// @param timestamp The event timestamp
    /// @param attributes The event attributes
    virtual void AddEvent(const std::string& name,
                          const common::Timestamp& timestamp,
                          const common::AttributeMap& attributes) = 0;

    /// Set the status of the span
    /// @param code The status code
    /// @param description Optional description (ignored for kOk)
    virtual void SetStatus(StatusCode code, const std::string& description = "") = 0;

    /// Set the status of the span
    /// @param status The status object
    virtual void SetStatus(const Status& status) = 0;

    /// Update the span name
    /// @param name The new name
    virtual void SetName(const std::string& name) = 0;

    /// Get the span context
    /// @return The span context containing trace_id, span_id, etc.
    virtual SpanContext GetContext() const = 0;

    /// Check if this span is recording
    /// @return true if the span is recording events, false otherwise
    virtual bool IsRecording() const = 0;

    /// End the span
    /// @param options Optional end span options
    virtual void End(const EndSpanOptions& options = EndSpanOptions()) = 0;

    /// Set the span kind
    virtual void SetSpanKind(StartSpanOptions::SpanKind kind) = 0;

    /// Add a link to another span
    virtual void AddLink(const Link& link) = 0;

    /// Record an exception as an event
    /// @param exception_type The type of the exception
    /// @param exception_message The exception message
    virtual void RecordException(const std::string& exception_type,
                                 const std::string& exception_message) = 0;

    /// Record an exception with stack trace
    virtual void RecordException(const std::string& exception_type,
                                 const std::string& exception_message,
                                 const std::string& stack_trace) = 0;

    // Static methods for getting/setting current span
    /// Get the currently active span
    /// @return The current span, or nullptr if none
    static nostd::shared_ptr<Span> GetCurrent();

    /// Set this span as the currently active span
    /// @param span The span to make active
    static void SetCurrent(const nostd::shared_ptr<Span>& span);
};

/// ScopedSpan - RAII helper for ending a span
class ScopedSpan {
public:
    explicit ScopedSpan(nostd::shared_ptr<Span> span)
        : span_(span) {}

    ~ScopedSpan() {
        if (span_) {
            span_->End();
        }
    }

    // Non-copyable
    ScopedSpan(const ScopedSpan&) = delete;
    ScopedSpan& operator=(const ScopedSpan&) = delete;

    // Movable
    ScopedSpan(ScopedSpan&& other) : span_(std::move(other.span_)) {}
    ScopedSpan& operator=(ScopedSpan&& other) {
        if (this != &other) {
            if (span_) {
                span_->End();
            }
            span_ = std::move(other.span_);
        }
        return *this;
    }

    /// Get the underlying span
    nostd::shared_ptr<Span> GetSpan() const { return span_; }

    /// Access the span
    Span* operator->() { return span_.get(); }
    const Span* operator->() const { return span_.get(); }

private:
    nostd::shared_ptr<Span> span_;
};

}  // namespace trace
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_TRACE_SPAN_H