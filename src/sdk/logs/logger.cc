#include "aisf_trace/sdk/logs/logger.h"
#include "aisf_trace/sdk/logs/logger_provider.h"
#include "aisf_trace/sdk/logs/processor.h"
#include "aisf_trace/api/context.h"

namespace aisf_trace {
namespace sdk {
namespace logs {

LoggerImpl::LoggerImpl(std::weak_ptr<LoggerProviderImpl> provider,
                       const std::string& name,
                       const std::string& version,
                       const std::string& schema_url)
    : provider_(provider),
      name_(name),
      version_(version),
      schema_url_(schema_url) {}

void LoggerImpl::EmitLogRecord(const api::logs::LogRecord& record) {
    auto provider = provider_.lock();
    if (!provider) {
        return;
    }

    // Get processors and emit
    for (auto& processor : provider->GetProcessors()) {
        processor->OnEmit(record);
    }
}

void LoggerImpl::Log(api::logs::Severity severity, const std::string& body) {
    Log(severity, body, common::AttributeMap{}, common::Timestamp::Now());
}

void LoggerImpl::Log(api::logs::Severity severity,
                     const std::string& body,
                     const common::AttributeMap& attributes) {
    Log(severity, body, attributes, common::Timestamp::Now());
}

void LoggerImpl::Log(api::logs::Severity severity,
                     const std::string& body,
                     const common::AttributeMap& attributes,
                     const common::Timestamp& timestamp) {
    // In a real implementation, we would create a LogRecordImpl
    // and emit it through the processors

    // For now, just use the emit method
    (void)severity;
    (void)body;
    (void)attributes;
    (void)timestamp;
}

}  // namespace logs
}  // namespace sdk
}  // namespace aisf_trace