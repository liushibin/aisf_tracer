#ifndef AISF_TRACE_API_LOGS_NOOP_LOGGER_H
#define AISF_TRACE_API_LOGS_NOOP_LOGGER_H

#include <string>

#include "aisf_trace/api/logs/log_record.h"
#include "aisf_trace/api/logs/logger.h"
#include "aisf_trace/api/logs/logger_provider.h"
#include "aisf_trace/api/logs/severity.h"
#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/nostd.h"
#include "aisf_trace/common/timestamp.h"

namespace aisf_trace {
namespace api {
namespace logs {

/// NoopLogRecord - A log record that does nothing
class NoopLogRecord : public LogRecord {
public:
    void SetTimestamp(const common::Timestamp& timestamp) override {
        (void)timestamp;
    }

    void SetObservedTimestamp(const common::Timestamp& timestamp) override {
        (void)timestamp;
    }

    void SetSeverity(Severity severity) override {
        (void)severity;
    }

    void SetSeverityText(const std::string& text) override {
        (void)text;
    }

    void SetBody(const std::string& body) override {
        (void)body;
    }

    void SetAttribute(const std::string& key,
                      const common::AttributeValue& value) override {
        (void)key;
        (void)value;
    }

    void SetAttributes(const common::AttributeMap& attributes) override {
        (void)attributes;
    }

    void SetTraceId(const trace::TraceId& trace_id) override {
        (void)trace_id;
    }

    void SetSpanId(const trace::SpanId& span_id) override {
        (void)span_id;
    }

    void SetTraceFlags(const trace::TraceFlags& flags) override {
        (void)flags;
    }

    void SetInstrumentationScopeName(const std::string& name) override {
        (void)name;
    }

    void SetInstrumentationScopeVersion(const std::string& version) override {
        (void)version;
    }

    common::Timestamp GetTimestamp() const override {
        return common::Timestamp();
    }

    common::Timestamp GetObservedTimestamp() const override {
        return common::Timestamp();
    }

    Severity GetSeverity() const override {
        return Severity::kInvalid;
    }

    const std::string& GetSeverityText() const override {
        static std::string empty;
        return empty;
    }

    const std::string& GetBody() const override {
        static std::string empty;
        return empty;
    }

    bool GetAttribute(const std::string& key,
                      common::AttributeValue* value) const override {
        (void)key;
        (void)value;
        return false;
    }

    const common::AttributeMap& GetAttributes() const override {
        static common::AttributeMap empty;
        return empty;
    }

    trace::TraceId GetTraceId() const override {
        return trace::TraceId();
    }

    trace::SpanId GetSpanId() const override {
        return trace::SpanId();
    }

    trace::TraceFlags GetTraceFlags() const override {
        return trace::TraceFlags();
    }

    bool HasTraceContext() const override {
        return false;
    }
};

/// NoopLogger - A logger that does nothing
class NoopLogger : public Logger {
public:
    NoopLogger(const std::string& name, const std::string& version = "")
        : name_(name), version_(version) {}

    void EmitLogRecord(const LogRecord& record) override {
        (void)record;
    }

    void Log(Severity severity, const std::string& body) override {
        (void)severity;
        (void)body;
    }

    void Log(Severity severity,
             const std::string& body,
             const common::AttributeMap& attributes) override {
        (void)severity;
        (void)body;
        (void)attributes;
    }

    void Log(Severity severity,
             const std::string& body,
             const common::AttributeMap& attributes,
             const common::Timestamp& timestamp) override {
        (void)severity;
        (void)body;
        (void)attributes;
        (void)timestamp;
    }

    const std::string& GetName() const override { return name_; }
    const std::string& GetVersion() const override { return version_; }

private:
    std::string name_;
    std::string version_;
};

/// NoopLoggerProvider - A logger provider that creates noop loggers
class NoopLoggerProvider : public LoggerProvider {
public:
    NoopLoggerProvider() = default;

    nostd::shared_ptr<Logger> GetLogger(
        const std::string& name,
        const std::string& version = "",
        const std::string& schema_url = "") override {
        (void)schema_url;
        return nostd::shared_ptr<Logger>(new NoopLogger(name, version));
    }

    bool ForceFlush(std::chrono::microseconds timeout = std::chrono::microseconds::max()) override {
        (void)timeout;
        return true;
    }

    bool Shutdown(std::chrono::microseconds timeout = std::chrono::microseconds::max()) override {
        (void)timeout;
        return true;
    }
};

}  // namespace logs
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_LOGS_NOOP_LOGGER_H