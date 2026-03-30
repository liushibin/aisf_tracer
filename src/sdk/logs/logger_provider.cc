#include "aisf_trace/sdk/logs/logger_provider.h"
#include "aisf_trace/sdk/logs/logger.h"
#include "aisf_trace/sdk/logs/processor.h"

namespace aisf_trace {
namespace sdk {
namespace logs {

LoggerProviderImpl::LoggerProviderImpl()
    : resource_(Resource::CreateDefault()) {}

LoggerProviderImpl::LoggerProviderImpl(const LoggerProviderOptions& options)
    : resource_(options.resource) {}

LoggerProviderImpl::LoggerProviderImpl(std::unique_ptr<LogRecordProcessor> processor) {
    if (processor) {
        processors_.push_back(std::move(processor));
    }
}

LoggerProviderImpl::~LoggerProviderImpl() {
    Shutdown();
}

nostd::shared_ptr<api::logs::Logger> LoggerProviderImpl::GetLogger(
    const std::string& name,
    const std::string& version,
    const std::string& schema_url) {

    std::string key = name + ":" + version + ":" + schema_url;

    common::SpinLockGuard guard(lock_);

    auto it = loggers_.find(key);
    if (it != loggers_.end()) {
        return it->second;
    }

    auto logger = std::make_shared<LoggerImpl>(
        std::weak_ptr<LoggerProviderImpl>(),
        name, version, schema_url);

    loggers_[key] = logger;
    return logger;
}

void LoggerProviderImpl::AddProcessor(std::unique_ptr<LogRecordProcessor> processor) {
    common::SpinLockGuard guard(lock_);
    if (processor) {
        processors_.push_back(std::move(processor));
    }
}

bool LoggerProviderImpl::ForceFlush(std::chrono::microseconds timeout) {
    if (shutdown_.load()) {
        return false;
    }

    bool success = true;
    for (auto& processor : processors_) {
        if (!processor->ForceFlush(timeout)) {
            success = false;
        }
    }
    return success;
}

bool LoggerProviderImpl::Shutdown(std::chrono::microseconds timeout) {
    if (shutdown_.exchange(true)) {
        return true;
    }

    bool success = true;
    for (auto& processor : processors_) {
        if (!processor->Shutdown(timeout)) {
            success = false;
        }
    }
    return success;
}

}  // namespace logs
}  // namespace sdk
}  // namespace aisf_trace