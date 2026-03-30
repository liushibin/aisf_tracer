#ifndef AISF_TRACE_SDK_LOGS_LOGGER_H
#define AISF_TRACE_SDK_LOGS_LOGGER_H

#include <memory>
#include <string>

#include "aisf_trace/api/logs/logger.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace sdk {
namespace logs {

class LoggerProviderImpl;

/// LoggerImpl - SDK implementation of Logger
class LoggerImpl : public api::logs::Logger {
public:
    LoggerImpl(std::weak_ptr<LoggerProviderImpl> provider,
               const std::string& name,
               const std::string& version = "",
               const std::string& schema_url = "");

    void EmitLogRecord(const api::logs::LogRecord& record) override;

    void Log(api::logs::Severity severity, const std::string& body) override;
    void Log(api::logs::Severity severity,
             const std::string& body,
             const common::AttributeMap& attributes) override;
    void Log(api::logs::Severity severity,
             const std::string& body,
             const common::AttributeMap& attributes,
             const common::Timestamp& timestamp) override;

    const std::string& GetName() const override { return name_; }
    const std::string& GetVersion() const override { return version_; }

private:
    std::weak_ptr<LoggerProviderImpl> provider_;
    std::string name_;
    std::string version_;
    std::string schema_url_;
};

}  // namespace logs
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_LOGS_LOGGER_H