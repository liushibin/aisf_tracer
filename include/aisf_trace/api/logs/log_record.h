#ifndef AISF_TRACE_API_LOGS_LOG_RECORD_H
#define AISF_TRACE_API_LOGS_LOG_RECORD_H

#include <string>

#include "aisf_trace/api/logs/severity.h"
#include "aisf_trace/api/trace/span_context.h"
#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/timestamp.h"

namespace aisf_trace {
namespace api {
namespace logs {

/// LogRecord - Represents a single log record
/// Contains all information about a log event
class LogRecord {
public:
    virtual ~LogRecord() = default;

    /// Set the timestamp of the log record
    /// @param timestamp The time when the log was generated
    virtual void SetTimestamp(const common::Timestamp& timestamp) = 0;

    /// Set the observed timestamp (when the log was observed by the SDK)
    /// @param timestamp The observed timestamp
    virtual void SetObservedTimestamp(const common::Timestamp& timestamp) = 0;

    /// Set the severity level
    /// @param severity The severity level
    virtual void SetSeverity(Severity severity) = 0;

    /// Set the severity text
    /// @param text The severity text (e.g., "INFO", "ERROR")
    virtual void SetSeverityText(const std::string& text) = 0;

    /// Set the body of the log record
    /// @param body The log body/message
    virtual void SetBody(const std::string& body) = 0;

    /// Set an attribute on the log record
    /// @param key The attribute key
    /// @param value The attribute value
    virtual void SetAttribute(const std::string& key,
                              const common::AttributeValue& value) = 0;

    /// Set multiple attributes
    /// @param attributes The attributes to set
    virtual void SetAttributes(const common::AttributeMap& attributes) = 0;

    /// Set the trace ID for correlation
    /// @param trace_id The trace ID
    virtual void SetTraceId(const trace::TraceId& trace_id) = 0;

    /// Set the span ID for correlation
    /// @param span_id The span ID
    virtual void SetSpanId(const trace::SpanId& span_id) = 0;

    /// Set the trace flags
    /// @param flags The trace flags
    virtual void SetTraceFlags(const trace::TraceFlags& flags) = 0;

    /// Set the instrumentation scope name
    /// @param name The scope name
    virtual void SetInstrumentationScopeName(const std::string& name) = 0;

    /// Set the instrumentation scope version
    /// @param version The scope version
    virtual void SetInstrumentationScopeVersion(const std::string& version) = 0;

    /// Get the timestamp
    virtual common::Timestamp GetTimestamp() const = 0;

    /// Get the observed timestamp
    virtual common::Timestamp GetObservedTimestamp() const = 0;

    /// Get the severity
    virtual Severity GetSeverity() const = 0;

    /// Get the severity text
    virtual const std::string& GetSeverityText() const = 0;

    /// Get the body
    virtual const std::string& GetBody() const = 0;

    /// Get an attribute by key
    virtual bool GetAttribute(const std::string& key,
                              common::AttributeValue* value) const = 0;

    /// Get all attributes
    virtual const common::AttributeMap& GetAttributes() const = 0;

    /// Get the trace ID
    virtual trace::TraceId GetTraceId() const = 0;

    /// Get the span ID
    virtual trace::SpanId GetSpanId() const = 0;

    /// Get the trace flags
    virtual trace::TraceFlags GetTraceFlags() const = 0;

    /// Check if this log record has trace context
    virtual bool HasTraceContext() const = 0;
};

}  // namespace logs
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_LOGS_LOG_RECORD_H