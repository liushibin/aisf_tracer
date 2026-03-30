#ifndef AISF_TRACE_API_LOGS_LOGGER_H
#define AISF_TRACE_API_LOGS_LOGGER_H

#include <string>

#include "aisf_trace/api/logs/log_record.h"
#include "aisf_trace/api/logs/severity.h"
#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/nostd.h"
#include "aisf_trace/common/timestamp.h"

namespace aisf_trace {
namespace api {
namespace logs {

/// Logger - Interface for emitting log records
/// A logger is associated with a specific instrumentation library
class Logger {
public:
    virtual ~Logger() = default;

    /// Emit a log record
    /// @param record The log record to emit
    virtual void EmitLogRecord(const LogRecord& record) = 0;

    /// Log a simple message with severity
    /// @param severity The severity level
    /// @param body The log message
    virtual void Log(Severity severity, const std::string& body) = 0;

    /// Log a message with severity and attributes
    /// @param severity The severity level
    /// @param body The log message
    /// @param attributes Additional attributes
    virtual void Log(Severity severity,
                     const std::string& body,
                     const common::AttributeMap& attributes) = 0;

    /// Log a message with all options
    /// @param severity The severity level
    /// @param body The log message
    /// @param attributes Additional attributes
    /// @param timestamp The timestamp of the log event
    virtual void Log(Severity severity,
                     const std::string& body,
                     const common::AttributeMap& attributes,
                     const common::Timestamp& timestamp) = 0;

    // Convenience methods for common severity levels
    virtual void Trace(const std::string& body, const common::AttributeMap& attributes = {}) {
        Log(Severity::kTrace, body, attributes);
    }

    virtual void Debug(const std::string& body, const common::AttributeMap& attributes = {}) {
        Log(Severity::kDebug, body, attributes);
    }

    virtual void Info(const std::string& body, const common::AttributeMap& attributes = {}) {
        Log(Severity::kInfo, body, attributes);
    }

    virtual void Warn(const std::string& body, const common::AttributeMap& attributes = {}) {
        Log(Severity::kWarn, body, attributes);
    }

    virtual void Error(const std::string& body, const common::AttributeMap& attributes = {}) {
        Log(Severity::kError, body, attributes);
    }

    virtual void Fatal(const std::string& body, const common::AttributeMap& attributes = {}) {
        Log(Severity::kFatal, body, attributes);
    }

    /// Get the instrumentation library name
    virtual const std::string& GetName() const = 0;

    /// Get the instrumentation library version
    virtual const std::string& GetVersion() const = 0;
};

}  // namespace logs
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_LOGS_LOGGER_H