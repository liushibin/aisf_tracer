// Copyright AISF Tracer Authors
// SPDX-License-Identifier: Apache-2.0

#include <gtest/gtest.h>

#include <chrono>
#include <thread>

#include "aisf_trace/sdk/logs/logger_provider.h"
#include "aisf_trace/sdk/logs/logger.h"
#include "aisf_trace/sdk/logs/processor.h"
#include "aisf_trace/sdk/logs/exporter.h"
#include "aisf_trace/api/logs/severity.h"
#include "aisf_trace/api/logs/log_record.h"
#include "aisf_trace/common/timestamp.h"
#include "aisf_trace/common/attribute.h"

using namespace aisf_trace;

// ============================================================================
// Severity Tests
// ============================================================================

class SeverityTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(SeverityTest, SeverityLevels) {
    EXPECT_LT(static_cast<int>(api::logs::Severity::kTrace),
              static_cast<int>(api::logs::Severity::kDebug));
    EXPECT_LT(static_cast<int>(api::logs::Severity::kDebug),
              static_cast<int>(api::logs::Severity::kInfo));
    EXPECT_LT(static_cast<int>(api::logs::Severity::kInfo),
              static_cast<int>(api::logs::Severity::kWarn));
    EXPECT_LT(static_cast<int>(api::logs::Severity::kWarn),
              static_cast<int>(api::logs::Severity::kError));
    EXPECT_LT(static_cast<int>(api::logs::Severity::kError),
              static_cast<int>(api::logs::Severity::kFatal));
}

TEST_F(SeverityTest, SeverityValues) {
    EXPECT_EQ(static_cast<int>(api::logs::Severity::kTrace), 1);
    EXPECT_EQ(static_cast<int>(api::logs::Severity::kDebug), 5);
    EXPECT_EQ(static_cast<int>(api::logs::Severity::kInfo), 9);
    EXPECT_EQ(static_cast<int>(api::logs::Severity::kWarn), 13);
    EXPECT_EQ(static_cast<int>(api::logs::Severity::kError), 17);
    EXPECT_EQ(static_cast<int>(api::logs::Severity::kFatal), 21);
}

// ============================================================================
// LoggerProvider Tests
// ============================================================================

class LoggerProviderTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(LoggerProviderTest, GetLogger) {
    sdk::logs::LoggerProviderImpl provider;
    auto logger = provider.GetLogger("test-logger", "1.0.0");

    EXPECT_NE(nullptr, logger.get());
}

TEST_F(LoggerProviderTest, GetSameLogger) {
    sdk::logs::LoggerProviderImpl provider;
    auto logger1 = provider.GetLogger("test-logger", "1.0.0");
    auto logger2 = provider.GetLogger("test-logger", "1.0.0");

    EXPECT_EQ(logger1.get(), logger2.get());
}

TEST_F(LoggerProviderTest, GetDifferentLoggers) {
    sdk::logs::LoggerProviderImpl provider;
    auto logger1 = provider.GetLogger("logger-a", "1.0.0");
    auto logger2 = provider.GetLogger("logger-b", "1.0.0");

    EXPECT_NE(logger1.get(), logger2.get());
}

TEST_F(LoggerProviderTest, Shutdown) {
    sdk::logs::LoggerProviderImpl provider;
    EXPECT_TRUE(provider.Shutdown());
}

TEST_F(LoggerProviderTest, ForceFlush) {
    sdk::logs::LoggerProviderImpl provider;
    EXPECT_TRUE(provider.ForceFlush(std::chrono::milliseconds(1000)));
}

// ============================================================================
// Logger Tests
// ============================================================================

class LoggerTest : public ::testing::Test {
protected:
    void SetUp() override {
        provider_ = std::make_shared<sdk::logs::LoggerProviderImpl>();
        logger_ = provider_->GetLogger("test-logger", "1.0.0");
    }

    std::shared_ptr<sdk::logs::LoggerProviderImpl> provider_;
    nostd::shared_ptr<api::logs::Logger> logger_;
};

TEST_F(LoggerTest, LogWithSeverity) {
    logger_->Log(api::logs::Severity::kInfo, "Info message");
    logger_->Log(api::logs::Severity::kWarn, "Warning message");
    logger_->Log(api::logs::Severity::kError, "Error message");
}

TEST_F(LoggerTest, LogWithAttributes) {
    common::AttributeMap attrs;
    attrs["user_id"] = common::AttributeValue(std::string("user-123"));
    attrs["request_id"] = common::AttributeValue(std::string("req-456"));

    logger_->Log(api::logs::Severity::kInfo, "User action logged", attrs);
}

TEST_F(LoggerTest, LogWithTimestamp) {
    common::Timestamp ts = common::Timestamp::Now();
    common::AttributeMap attrs;

    logger_->Log(api::logs::Severity::kDebug, "Debug message with timestamp", attrs, ts);
}

// ============================================================================
// Log Processor Tests
// ============================================================================

class MockLogRecordProcessor : public sdk::logs::LogRecordProcessor {
public:
    void OnEmit(const api::logs::LogRecord& record) override {
        (void)record;
        on_emit_called_ = true;
    }

    bool ForceFlush(std::chrono::microseconds timeout) override {
        (void)timeout;
        return true;
    }

    bool Shutdown(std::chrono::microseconds timeout) override {
        (void)timeout;
        shutdown_called_ = true;
        return true;
    }

    bool on_emit_called_ = false;
    bool shutdown_called_ = false;
};

class LogProcessorTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(LogProcessorTest, SimpleProcessor) {
    auto mock_processor = new MockLogRecordProcessor();
    std::unique_ptr<sdk::logs::LogRecordProcessor> processor(mock_processor);

    sdk::logs::LoggerProviderImpl provider;
    provider.AddProcessor(std::move(processor));

    auto logger = provider.GetLogger("test");
    logger->Log(api::logs::Severity::kInfo, "Test message");

    provider.Shutdown();
    EXPECT_TRUE(mock_processor->shutdown_called_);
}

// ============================================================================
// Logging Integration Tests
// ============================================================================

class LoggingIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        provider_ = std::make_shared<sdk::logs::LoggerProviderImpl>();
        logger_ = provider_->GetLogger("integration-test", "1.0.0");
    }

    std::shared_ptr<sdk::logs::LoggerProviderImpl> provider_;
    nostd::shared_ptr<api::logs::Logger> logger_;
};

TEST_F(LoggingIntegrationTest, BasicLogging) {
    logger_->Log(api::logs::Severity::kTrace, "Trace message");
    logger_->Log(api::logs::Severity::kDebug, "Debug message");
    logger_->Log(api::logs::Severity::kInfo, "Info message");
    logger_->Log(api::logs::Severity::kWarn, "Warning message");
    logger_->Log(api::logs::Severity::kError, "Error message");
    logger_->Log(api::logs::Severity::kFatal, "Fatal message");
}

TEST_F(LoggingIntegrationTest, StructuredLogging) {
    common::AttributeMap attrs;
    attrs["service"] = common::AttributeValue(std::string("user-service"));
    attrs["version"] = common::AttributeValue(std::string("1.0.0"));
    attrs["env"] = common::AttributeValue(std::string("production"));

    logger_->Log(api::logs::Severity::kInfo, "Service started", attrs);
}

TEST_F(LoggingIntegrationTest, RequestLogging) {
    common::AttributeMap attrs;
    attrs["method"] = common::AttributeValue(std::string("GET"));
    attrs["endpoint"] = common::AttributeValue(std::string("/api/users"));
    attrs["status_code"] = common::AttributeValue(200);
    attrs["duration_ms"] = common::AttributeValue(42);

    logger_->Log(api::logs::Severity::kInfo, "Request completed", attrs);
}

TEST_F(LoggingIntegrationTest, ErrorLogging) {
    common::AttributeMap attrs;
    attrs["error_type"] = common::AttributeValue(std::string("DatabaseError"));
    attrs["error_message"] = common::AttributeValue(std::string("Connection timeout"));
    attrs["retry_count"] = common::AttributeValue(3);

    logger_->Log(api::logs::Severity::kError, "Database operation failed", attrs);
}

TEST_F(LoggingIntegrationTest, MultipleLoggers) {
    auto logger1 = provider_->GetLogger("module-a", "1.0.0");
    auto logger2 = provider_->GetLogger("module-b", "1.0.0");

    logger1->Log(api::logs::Severity::kInfo, "Log from module A");
    logger2->Log(api::logs::Severity::kInfo, "Log from module B");
}

TEST_F(LoggingIntegrationTest, HighVolumeLogging) {
    for (int i = 0; i < 100; ++i) {
        common::AttributeMap attrs;
        attrs["iteration"] = common::AttributeValue(i);

        logger_->Log(api::logs::Severity::kDebug, "Processing iteration", attrs);
    }

    provider_->ForceFlush();
}

TEST_F(LoggingIntegrationTest, ShutdownAndFlush) {
    logger_->Log(api::logs::Severity::kInfo, "Final message");
    EXPECT_TRUE(provider_->ForceFlush(std::chrono::milliseconds(1000)));
    EXPECT_TRUE(provider_->Shutdown());
}