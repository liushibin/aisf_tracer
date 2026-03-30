#ifndef AISF_TRACE_SDK_LOGS_LOGGER_PROVIDER_H
#define AISF_TRACE_SDK_LOGS_LOGGER_PROVIDER_H

#include <atomic>
#include <chrono>
#include <map>
#include <memory>
#include <mutex>
#include <string>

#include "aisf_trace/api/logs/logger_provider.h"
#include "aisf_trace/common/nostd.h"
#include "aisf_trace/common/spin_lock_mutex.h"
#include "aisf_trace/sdk/resource.h"

namespace aisf_trace {
namespace sdk {
namespace logs {

// Forward declarations
class LogRecordProcessor;

/// LoggerProviderOptions - Options for creating a LoggerProvider
struct LoggerProviderOptions {
    Resource resource;
};

/// LoggerProviderImpl - SDK implementation of LoggerProvider
class LoggerProviderImpl : public api::logs::LoggerProvider {
public:
    LoggerProviderImpl();
    explicit LoggerProviderImpl(const LoggerProviderOptions& options);
    explicit LoggerProviderImpl(std::unique_ptr<LogRecordProcessor> processor);
    ~LoggerProviderImpl() override;

    nostd::shared_ptr<api::logs::Logger> GetLogger(
        const std::string& name,
        const std::string& version = "",
        const std::string& schema_url = "") override;

    void AddProcessor(std::unique_ptr<LogRecordProcessor> processor);

    /// Get the processors (for internal use)
    const std::vector<std::unique_ptr<LogRecordProcessor>>& GetProcessors() const {
        return processors_;
    }

    const Resource& GetResource() const { return resource_; }

    bool ForceFlush(std::chrono::microseconds timeout = std::chrono::microseconds::max()) override;
    bool Shutdown(std::chrono::microseconds timeout = std::chrono::microseconds::max()) override;

private:
    Resource resource_;
    std::vector<std::unique_ptr<LogRecordProcessor>> processors_;
    std::map<std::string, nostd::shared_ptr<api::logs::Logger>> loggers_;
    mutable common::SpinLockMutex lock_;
    std::atomic<bool> shutdown_{false};
};

}  // namespace logs
}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_LOGS_LOGGER_PROVIDER_H