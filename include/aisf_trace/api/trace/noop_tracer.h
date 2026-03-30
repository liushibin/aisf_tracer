#ifndef AISF_TRACE_API_TRACE_NOOP_TRACER_H
#define AISF_TRACE_API_TRACE_NOOP_TRACER_H

#include <string>

#include "aisf_trace/api/trace/span.h"
#include "aisf_trace/api/trace/tracer.h"
#include "aisf_trace/api/trace/tracer_provider.h"
#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace api {
namespace trace {

/// NoopSpan - A span implementation that does nothing
/// Used when tracing is disabled or for testing
class NoopSpan : public Span {
public:
    NoopSpan() : Span(), context_(SpanContext::GetInvalid()), recording_(false) {}
    explicit NoopSpan(const SpanContext& context) : Span(), context_(context), recording_(false) {}

    void SetAttribute(const std::string& key,
                      const common::AttributeValue& value) override {
        (void)key;
        (void)value;
    }

    void AddEvent(const std::string& name) override {
        (void)name;
    }

    void AddEvent(const std::string& name,
                  const common::Timestamp& timestamp) override {
        (void)name;
        (void)timestamp;
    }

    void AddEvent(const std::string& name,
                  const common::AttributeMap& attributes) override {
        (void)name;
        (void)attributes;
    }

    void AddEvent(const std::string& name,
                  const common::Timestamp& timestamp,
                  const common::AttributeMap& attributes) override {
        (void)name;
        (void)timestamp;
        (void)attributes;
    }

    void SetStatus(StatusCode code, const std::string& description = "") override {
        (void)code;
        (void)description;
    }

    void SetStatus(const Status& status) override {
        (void)status;
    }

    void SetName(const std::string& name) override {
        (void)name;
    }

    SpanContext GetContext() const override { return context_; }

    bool IsRecording() const override { return recording_; }

    void End(const EndSpanOptions& options = EndSpanOptions()) override {
        (void)options;
    }

    void SetSpanKind(StartSpanOptions::SpanKind kind) override {
        (void)kind;
    }

    void AddLink(const Link& link) override {
        (void)link;
    }

    void RecordException(const std::string& exception_type,
                         const std::string& exception_message) override {
        (void)exception_type;
        (void)exception_message;
    }

    void RecordException(const std::string& exception_type,
                         const std::string& exception_message,
                         const std::string& stack_trace) override {
        (void)exception_type;
        (void)exception_message;
        (void)stack_trace;
    }

private:
    SpanContext context_;
    bool recording_;
};

/// NoopTracer - A tracer that creates noop spans
class NoopTracer : public Tracer {
public:
    NoopTracer(const std::string& name,
               const std::string& version = "",
               const std::string& schema_url = "")
        : name_(name), version_(version), schema_url_(schema_url) {}

    nostd::shared_ptr<Span> StartSpan(
        const std::string& name,
        const StartSpanOptions& options = StartSpanOptions()) override {
        (void)name;
        (void)options;
        return nostd::shared_ptr<Span>(new NoopSpan());
    }

    const std::string& GetName() const override { return name_; }
    const std::string& GetVersion() const override { return version_; }
    const std::string& GetSchemaUrl() const override { return schema_url_; }

private:
    std::string name_;
    std::string version_;
    std::string schema_url_;
};

/// NoopTracerProvider - A tracer provider that creates noop tracers
class NoopTracerProvider : public TracerProvider {
public:
    NoopTracerProvider() = default;

    nostd::shared_ptr<Tracer> GetTracer(
        const std::string& name,
        const std::string& version = "",
        const std::string& schema_url = "") override {
        return nostd::shared_ptr<Tracer>(new NoopTracer(name, version, schema_url));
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

/// Get a global noop tracer provider
/// @return A shared noop tracer provider
inline nostd::shared_ptr<TracerProvider> GetNoopTracerProvider() {
    static nostd::shared_ptr<TracerProvider> provider(new NoopTracerProvider());
    return provider;
}

}  // namespace trace
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_TRACE_NOOP_TRACER_H