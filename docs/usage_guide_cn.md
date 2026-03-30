# AISF Tracer C++ SDK 使用指南

## 概述

AISF Tracer 是一个实现 OpenTelemetry 规范的 C++ SDK，用于分布式追踪、指标统计和日志记录。它为 C++ 应用程序提供完整的可观测性解决方案。

## 核心功能

| 功能 | 说明 |
|------|------|
| **追踪 (Tracing)** | 分布式追踪，支持 Span 创建、属性、事件和链接 |
| **指标 (Metrics)** | Counter、Gauge、Histogram、UpDownCounter |
| **日志 (Logs)** | 结构化日志，支持追踪关联 |
| **OTLP 导出** | HTTP/gRPC 导出到 OpenTelemetry Collector |
| **上下文传播** | W3C TraceContext 和 Baggage 传播 |

---

## 一、环境准备

### 依赖要求

- C++11 兼容编译器 (GCC 4.8+, Clang 3.4+, MSVC 2015+)
- CMake 3.5+
- libcurl (用于 OTLP HTTP 导出器)
- Protobuf 3.7+ (可选，用于 protobuf 序列化)

### 安装步骤

```bash
# 克隆项目
git clone https://github.com/your-org/aisf-trace.git
cd aisf-trace

# 编译安装
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release \
      -DAISF_TRACE_WITH_OTLP_HTTP=ON \
      -DAISF_TRACE_BUILD_EXAMPLES=ON \
      ..
make
make install
```

### CMake 集成

```cmake
# 在您的项目中使用
find_package(aisf_trace REQUIRED)
target_link_libraries(your_target aisf_trace::aisf_trace)
```

---

## 二、追踪 (Tracing) 使用

### 2.1 基本初始化

```cpp
#include "aisf_trace/sdk/trace/tracer_provider.h"
#include "aisf_trace/sdk/trace/batch_span_processor.h"
#include "aisf_trace/exporters/otlp/otlp_http_exporter.h"

using namespace aisf_trace;

// 第一步：创建 OTLP HTTP 导出器
exporter::otlp::OtlpHttpExporterOptions exporter_options;
exporter_options.url = "http://localhost:4318/v1/traces";  // Collector 地址
exporter_options.timeout = std::chrono::milliseconds(10000);  // 超时设置

auto exporter = std::make_unique<exporter::otlp::OtlpHttpSpanExporter>(exporter_options);

// 第二步：创建批处理处理器
sdk::trace::BatchSpanProcessorOptions processor_options;
processor_options.max_queue_size = 2048;            // 最大队列大小
processor_options.schedule_delay = std::chrono::milliseconds(5000);  // 导出间隔
processor_options.max_export_batch_size = 512;      // 每批最大数量

auto processor = std::make_unique<sdk::trace::BatchSpanProcessor>(
    std::move(exporter), processor_options);

// 第三步：创建 TracerProvider
auto provider = std::make_shared<sdk::trace::TracerProviderImpl>(std::move(processor));

// 第四步：获取 Tracer
auto tracer = provider->GetTracer("my-service", "1.0.0");
```

### 2.2 创建和操作 Span

Span 是追踪的基本单位，代表一个工作单元。

```cpp
// 创建一个 Span
auto span = tracer->StartSpan("operation-name");

// 设置属性
span->SetAttribute("user.id", "12345");
span->SetAttribute("request.type", "query");
span->SetAttribute("count", 42);
span->SetAttribute("duration", 3.14);

// 添加事件
span->AddEvent("cache-hit");
span->AddEvent("database-query", {
    {"query_time", common::AttributeValue(100)},
    {"table", common::AttributeValue("users")}
});

// 设置状态
span->SetStatus(api::trace::StatusCode::kOk);  // 成功
// 或
span->SetStatus(api::trace::StatusCode::kError, "查询失败");  // 错误

// 结束 Span (必须调用!)
span->End();
```

### 2.3 作用域 Span (自动结束)

使用 `ScopedSpan` 可以在作用域结束时自动结束 Span。

```cpp
{
    auto span = tracer->StartSpan("scoped-operation");
    api::trace::ScopedSpan scoped_span(span);  // RAII 包装

    // 执行工作...
    span->SetAttribute("result", "success");

    // 作用域结束时，Span 自动结束
}
```

### 2.4 创建父子 Span

```cpp
// 创建父 Span
auto parent_span = tracer->StartSpan("parent-operation");
parent_span->SetAttribute("level", "parent");

// 设置当前 Span
{
    auto scope = context::WithCurrentSpan(parent_span);

    // 在此作用域内创建的 Span 会自动成为子 Span
    auto child_span = tracer->StartSpan("child-operation");
    child_span->SetAttribute("level", "child");
    child_span->End();

    // 可以继续创建更多子 Span
    auto another_child = tracer->StartSpan("another-child");
    another_child->End();
}
parent_span->End();
```

### 2.5 异常记录

```cpp
try {
    // 可能失败的操作
    riskyOperation();
} catch (const std::exception& e) {
    // 记录异常到 Span
    span->RecordException("std::runtime_error", e.what());

    // 设置错误状态
    span->SetStatus(api::trace::StatusCode::kError, e.what());

    // 可以选择继续抛出异常
    throw;
}
```

### 2.6 Span 类型

```cpp
// 服务器端 Span (处理请求)
auto server_span = tracer->StartSpan("HTTP GET /api/users",
    api::trace::StartSpanOptions()
        .kind = api::trace::StartSpanOptions::SpanKind::kServer
);

// 客户端 Span (发起请求)
auto client_span = tracer->StartSpan("HTTP GET external",
    api::trace::StartSpanOptions()
        .kind = api::trace::StartSpanOptions::SpanKind::kClient
);

// 内部 Span (内部操作)
auto internal_span = tracer->StartSpan("internal-process",
    api::trace::StartSpanOptions()
        .kind = api::trace::StartSpanOptions::SpanKind::kInternal
);
```

---

## 三、HTTP 服务集成

### 3.1 服务端请求处理

```cpp
#include "aisf_trace/propagation/http_trace_context.h"

void HandleHttpRequest(const HttpRequest& request, HttpResponse& response) {
    // 1. 从请求头提取追踪上下文
    auto ctx = propagation::ExtractHttpHeaders(
        context::Context::GetCurrent(),
        request.headers
    );

    // 2. 创建服务端 Span
    auto span = tracer->StartSpan("HTTP " + request.method + " " + request.path,
        api::trace::StartSpanOptions()
            .kind = api::trace::StartSpanOptions::SpanKind::kServer
    );

    // 3. 设置 HTTP 相关属性
    span->SetAttribute("http.method", request.method);
    span->SetAttribute("http.url", request.url);
    span->SetAttribute("http.host", request.host);
    span->SetAttribute("http.scheme", "https");
    span->SetAttribute("http.target", request.path);

    // 4. 设置当前 Span
    auto scope = context::WithCurrentSpan(span);

    // 5. 处理请求...
    ProcessRequest(request, response);

    // 6. 记录响应信息
    span->SetAttribute("http.status_code", response.status_code);
    span->SetAttribute("http.response_size", response.body.size());

    if (response.status_code >= 400) {
        span->SetStatus(api::trace::StatusCode::kError);
    } else {
        span->SetStatus(api::trace::StatusCode::kOk);
    }

    // 7. 结束 Span
    span->End();
}
```

### 3.2 客户端请求发起

```cpp
void MakeHttpRequest(const std::string& url, const std::string& method) {
    // 1. 创建客户端 Span
    auto span = tracer->StartSpan("HTTP " + method,
        api::trace::StartSpanOptions()
            .kind = api::trace::StartSpanOptions::SpanKind::kClient
    );

    span->SetAttribute("http.url", url);
    span->SetAttribute("http.method", method);

    // 2. 设置当前 Span
    auto scope = context::WithCurrentSpan(span);

    // 3. 将追踪上下文注入到请求头
    std::map<std::string, std::string> headers;
    propagation::InjectHttpHeaders(context::Context::GetCurrent(), headers);
    // headers 现在包含 "traceparent" 和可选的 "tracestate"

    // 4. 发起 HTTP 请求 (使用带追踪头的 headers)
    auto response = HttpClient::SendRequest(url, method, headers);

    // 5. 记录响应信息
    span->SetAttribute("http.status_code", response.status);
    span->SetAttribute("http.response_size", response.body.size());

    if (response.status >= 400) {
        span->SetStatus(api::trace::StatusCode::kError);
    } else {
        span->SetStatus(api::trace::StatusCode::kOk);
    }

    // 6. 结束 Span
    span->End();
}
```

---

## 四、数据库集成

```cpp
void ExecuteDatabaseQuery(const std::string& query, const std::string& db_name) {
    // 创建数据库 Span
    auto span = tracer->StartSpan("DB Query",
        api::trace::StartSpanOptions()
            .kind = api::trace::StartSpanOptions::SpanKind::kClient
    );

    // 设置数据库属性
    span->SetAttribute("db.system", "postgresql");
    span->SetAttribute("db.name", db_name);
    span->SetAttribute("db.statement", query);
    span->SetAttribute("db.operation", "query");

    auto scope = context::WithCurrentSpan(span);

    // 执行查询
    try {
        auto result = database.Execute(query);
        span->SetAttribute("db.rows_affected", result.rows_affected);
        span->SetStatus(api::trace::StatusCode::kOk);
    } catch (const DatabaseException& e) {
        span->RecordException("DatabaseException", e.what());
        span->SetStatus(api::trace::StatusCode::kError, e.what());
        throw;
    }

    span->End();
}
```

---

## 五、指标 (Metrics) 使用

### 5.1 初始化 MeterProvider

```cpp
#include "aisf_trace/sdk/metrics/meter_provider.h"

// 创建 MeterProvider
auto meter_provider = std::make_shared<sdk::metrics::MeterProviderImpl>();

// 获取 Meter
auto meter = meter_provider->GetMeter("my-app", "1.0.0");
```

### 5.2 创建指标工具

```cpp
// Counter - 只增计数器 (如请求总数)
auto request_counter = meter->CreateInt64Counter("requests_total",
    {"Total number of requests", "1"});

// Histogram - 值分布统计 (如请求延迟)
auto latency_histogram = meter->CreateDoubleHistogram("request_duration_seconds",
    {"Request latency distribution", "s"});

// UpDownCounter - 可增可减计数器 (如活跃连接数)
auto active_connections = meter->CreateInt64UpDownCounter("active_connections",
    {"Number of active connections", "1"});

// Gauge - 当前值 (如 CPU 使用率)
auto cpu_usage = meter->CreateInt64Gauge("cpu_usage_percent",
    {"Current CPU usage", "%"});
```

### 5.3 记录指标

```cpp
// 记录 Counter
request_counter->Add(1);  // 增加 1
request_counter->Add(5, {
    {"endpoint", common::AttributeValue("/api/users")},
    {"method", common::AttributeValue("GET")}
});

// 记录 Histogram
latency_histogram->Record(0.123);  // 123ms
latency_histogram->Record(0.456, {
    {"endpoint", common::AttributeValue("/api/products")}
});

// 操作 UpDownCounter
active_connections->Add(1);   // 新连接
active_connections->Add(-1);  // 连接关闭
```

---

## 六、日志 (Logs) 使用

### 6.1 初始化 LoggerProvider

```cpp
#include "aisf_trace/sdk/logs/logger_provider.h"

// 创建 LoggerProvider
sdk::logs::LoggerProviderOptions options;
options.resource = sdk::Resource::CreateServiceResource("my-service", "1.0.0");

auto logger_provider = std::make_shared<sdk::logs::LoggerProviderImpl>(options);

// 获取 Logger
auto logger = logger_provider->GetLogger("my-app", "1.0.0");
```

### 6.2 记录日志

```cpp
// 不同级别的日志
logger->Info("Application started");
logger->Debug("Debug information", {
    {"key", common::AttributeValue("value")}
});
logger->Warn("Warning: resource usage high", {
    {"cpu_percent", common::AttributeValue(85)}
});
logger->Error("Error occurred", {
    {"error_code", common::AttributeValue(500)},
    {"error_message", common::AttributeValue("Internal server error")}
});
logger->Fatal("Critical error, shutting down");
```

### 6.3 日志与追踪关联

```cpp
// 在 Span 上下文中记录日志，日志会自动关联到当前 Span
auto span = tracer->StartSpan("process-order");
{
    auto scope = context::WithCurrentSpan(span);

    // 此日志会包含 trace_id 和 span_id
    logger->Info("Processing order", {
        {"order_id", common::AttributeValue("ORD-12345")},
        {"customer_id", common::AttributeValue("CUST-001")}
    });

    // 嵌套操作
    auto child_span = tracer->StartSpan("validate-payment");
    {
        auto child_scope = context::WithCurrentSpan(child_span);
        logger->Info("Validating payment method");
    }
    child_span->End();
}
span->End();
```

---

## 七、上下文传播

### 7.1 W3C TraceContext 格式

W3C TraceContext 是标准的追踪上下文传播格式，包含 `traceparent` 和 `tracestate` 头。

```cpp
#include "aisf_trace/propagation/w3c_trace_context.h"

// 注入上下文 (发送端)
std::map<std::string, std::string> headers;
propagation::W3CTraceContextPropagator propagator;

propagation::HttpHeadersTextMapWriter writer(headers);
propagator.Inject(context::Context::GetCurrent(), writer.GetCarrier());

// headers["traceparent"] = "00-4bf92f3577b34da6a3ce929d0e0e4736-00f067aa0ba902b7-01"
// headers["tracestate"] = "vendor1=value1,vendor2=value2"

// 提取上下文 (接收端)
propagation::HttpHeadersTextMapReader reader(incoming_headers);
auto new_context = propagator.Extract(context::Context::GetCurrent(), reader.GetCarrier());

// 使用提取的上下文创建 Span
context::Context::SetCurrent(new_context);
```

### 7.2 Baggage 传播

Baggage 用于跨服务传播自定义键值对。

```cpp
#include "aisf_trace/propagation/baggage_propagator.h"

// 设置 Baggage
auto baggage = propagation::Baggage()
    .Set("user.id", "12345")
    .Set("tenant.id", "tenant-001");

auto ctx = propagation::SetBaggage(context::Context::GetCurrent(), baggage);

// 获取 Baggage 值
std::string user_id;
if (propagation::GetBaggageValue(ctx, "user.id", &user_id)) {
    // user_id == "12345"
}
```

---

## 八、采样配置

### 8.1 采样器类型

| 采样器 | 说明 | 适用场景 |
|--------|------|----------|
| `AlwaysOnSampler` | 100% 采样 | 开发/测试环境 |
| `AlwaysOffSampler` | 不采样 | 性能测试 |
| `TraceIdRatioBasedSampler` | 概率采样 | 生产环境 |
| `ParentBasedSampler` | 跟随父 Span 决策 | 分布式系统 |

### 8.2 配置采样器

```cpp
#include "aisf_trace/sdk/trace/sampler.h"

// 开发环境 - 全量采样
auto sampler = std::make_unique<sdk::trace::AlwaysOnSampler>();

// 生产环境 - 10% 概率采样
auto sampler = std::make_unique<sdk::trace::TraceIdRatioBasedSampler>(0.1);

// 高流量服务 - 1% 采样
auto sampler = std::make_unique<sdk::trace::TraceIdRatioBasedSampler>(0.01);

// 父 Span 决策采样
auto sampler = std::make_unique<sdk::trace::ParentBasedSampler>(
    std::make_unique<sdk::trace::TraceIdRatioBasedSampler>(0.1)  // Root 采样器
);

// 配置到 TracerProvider
sdk::trace::TracerProviderOptions options;
options.sampler = std::move(sampler);
auto provider = std::make_shared<sdk::trace::TracerProviderImpl>(options);
```

---

## 九、资源配置

Resource 用于标识产生遥测数据的实体（服务、主机等）。

```cpp
#include "aisf_trace/sdk/resource.h"

// 创建服务资源
auto resource = sdk::Resource::CreateServiceResource("my-service", "1.0.0");

// 添加自定义属性
resource.SetAttribute("deployment.environment", "production");
resource.SetAttribute("service.namespace", "my-namespace");
resource.SetAttribute("service.instance.id", "instance-001");

// 合并多个资源来源
auto full_resource = sdk::Resource::CreateDefault()
    .Merge(sdk::Resource::FromEnvironment())      // 从环境变量
    .Merge(sdk::Resource::Detect())               // 自动检测
    .Merge(sdk::Resource::CreateServiceResource("my-service"));

// 配置到 Provider
sdk::trace::TracerProviderOptions options;
options.resource = full_resource;
```

---

## 十、环境变量配置

| 环境变量 | 说明 | 示例 |
|----------|------|------|
| `OTEL_SERVICE_NAME` | 服务名称 | `my-service` |
| `OTEL_RESOURCE_ATTRIBUTES` | 资源属性 | `env=prod,region=us-west` |
| `OTEL_EXPORTER_OTLP_ENDPOINT` | OTLP 端点 | `http://collector:4318` |
| `OTEL_EXPORTER_OTLP_HEADERS` | 请求头 | `Authorization=Bearer token` |
| `OTEL_TRACES_SAMPLER` | 采样器类型 | `traceidratio` |
| `OTEL_TRACES_SAMPLER_ARG` | 采样率 | `0.1` |
| `OTEL_BSP_MAX_QUEUE_SIZE` | 队列大小 | `4096` |
| `OTEL_BSP_SCHEDULE_DELAY` | 导出间隔(ms) | `5000` |

```bash
# 设置环境变量
export OTEL_SERVICE_NAME=my-service
export OTEL_EXPORTER_OTLP_ENDPOINT=http://collector:4318
export OTEL_TRACES_SAMPLER=traceidratio
export OTEL_TRACES_SAMPLER_ARG=0.1
```

---

## 十一、优雅关闭

确保在程序退出前正确关闭所有 Provider。

```cpp
// 刷新未导出的数据
tracer_provider->ForceFlush(std::chrono::seconds(10));
meter_provider->ForceFlush(std::chrono::seconds(10));
logger_provider->ForceFlush(std::chrono::seconds(10));

// 关闭 Provider
tracer_provider->Shutdown();
meter_provider->Shutdown();
logger_provider->Shutdown();
```

---

## 十二、完整示例

```cpp
#include <iostream>
#include <chrono>

#include "aisf_trace/sdk/trace/tracer_provider.h"
#include "aisf_trace/sdk/trace/batch_span_processor.h"
#include "aisf_trace/exporters/otlp/otlp_http_exporter.h"
#include "aisf_trace/sdk/metrics/meter_provider.h"
#include "aisf_trace/sdk/logs/logger_provider.h"
#include "aisf_trace/api/context.h"

using namespace aisf_trace;

int main() {
    // ========== 初始化追踪 ==========
    exporter::otlp::OtlpHttpExporterOptions trace_exporter_opts;
    trace_exporter_opts.url = "http://localhost:4318/v1/traces";

    auto trace_exporter = std::make_unique<exporter::otlp::OtlpHttpSpanExporter>(trace_exporter_opts);

    sdk::trace::BatchSpanProcessorOptions processor_opts;
    processor_opts.max_queue_size = 2048;
    processor_opts.schedule_delay = std::chrono::milliseconds(5000);

    auto trace_processor = std::make_unique<sdk::trace::BatchSpanProcessor>(
        std::move(trace_exporter), processor_opts);

    auto tracer_provider = std::make_shared<sdk::trace::TracerProviderImpl>(
        std::move(trace_processor));
    auto tracer = tracer_provider->GetTracer("complete-example", "1.0.0");

    // ========== 初始化指标 ==========
    auto meter_provider = std::make_shared<sdk::metrics::MeterProviderImpl>();
    auto meter = meter_provider->GetMeter("complete-example");

    auto request_counter = meter->CreateInt64Counter("requests_total", {"Total requests", "1"});
    auto latency_histogram = meter->CreateDoubleHistogram("request_duration", {"Request latency", "ms"});

    // ========== 初始化日志 ==========
    auto logger_provider = std::make_shared<sdk::logs::LoggerProviderImpl>();
    auto logger = logger_provider->GetLogger("complete-example");

    // ========== 业务操作 ==========
    logger->Info("Application started");

    // 创建根 Span
    auto root_span = tracer->StartSpan("main-operation");
    root_span->SetAttribute("operation.type", "main");

    {
        auto scope = context::WithCurrentSpan(root_span);

        // 记录指标
        request_counter->Add(1, {{"endpoint", common::AttributeValue("/api/process")}});

        // 子操作
        auto db_span = tracer->StartSpan("database-query");
        db_span->SetAttribute("db.system", "postgresql");
        db_span->SetAttribute("db.statement", "SELECT * FROM users");

        // 模拟数据库操作
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        latency_histogram->Record(50.0);

        db_span->End();

        // 关联日志
        logger->Info("Query completed", {
            {"rows", common::AttributeValue(100)}
        });
    }

    root_span->End();
    logger->Info("Operation completed");

    // ========== 关闭 ==========
    tracer_provider->ForceFlush(std::chrono::seconds(5));
    tracer_provider->Shutdown();

    meter_provider->ForceFlush(std::chrono::seconds(5));
    meter_provider->Shutdown();

    logger_provider->ForceFlush(std::chrono::seconds(5));
    logger_provider->Shutdown();

    std::cout << "Done! Check your OpenTelemetry Collector for telemetry data.\n";
    return 0;
}
```

---

## 十三、最佳实践

### Span 命名规范

- 使用清晰、描述性的名称
- 避免动态值（使用属性代替）
- 格式：`<组件>.<操作>`

```cpp
// 推荐
auto span = tracer->StartSpan("database.query");
span->SetAttribute("user.id", user_id);

// 不推荐
auto span = tracer->StartSpan("query_user_" + user_id);  // 名称太多变体
```

### 属性使用

- 使用一致的属性名称
- 包含相关上下文信息
- 不要包含敏感数据

```cpp
// 推荐
span->SetAttribute("db.system", "postgresql");
span->SetAttribute("db.name", "mydb");

// 避免
span->SetAttribute("password", password);  // 敏感信息!
```

### 错误处理

- 记录异常作为事件
- 设置错误状态
- 包含错误详情

```cpp
try {
    riskyOperation();
} catch (const std::exception& e) {
    span->RecordException("std::runtime_error", e.what());
    span->SetStatus(api::trace::StatusCode::kError, e.what());
    throw;
}
```

### 性能优化

- 生产环境使用批处理处理器
- 配置适当的队列大小
- 设置合理的超时时间
- 高流量服务启用采样

---

## 十四、常见问题排查

| 问题 | 可能原因 | 解决方案 |
|------|----------|----------|
| 无追踪数据 | Collector 未启动 | 检查 Collector 端点 |
| 内存占用高 | 队列过大 | 减小队列大小，增加导出频率 |
| Span 缺失 | 未调用 End() | 确保所有 Span 都调用 End() |
| 数据延迟 | 导出间隔过长 | 减小 schedule_delay |
| 关联断开 | 上下文未传播 | 正确使用 WithCurrentSpan |

---

## 附录：API 快速参考

### Span 方法

| 方法 | 说明 |
|------|------|
| `SetAttribute(key, value)` | 设置属性 |
| `AddEvent(name)` | 添加事件 |
| `AddEvent(name, attrs)` | 添加带属性的事件 |
| `SetStatus(code)` | 设置状态 |
| `SetStatus(code, description)` | 设置状态和描述 |
| `SetName(name)` | 更新名称 |
| `GetContext()` | 获取 SpanContext |
| `IsRecording()` | 是否在记录 |
| `End()` | 结束 Span |
| `RecordException(type, msg)` | 记录异常 |

### StatusCode

| 值 | 说明 |
|----|------|
| `kUnset` | 未设置 |
| `kOk` | 成功 |
| `kError` | 错误 |

### SpanKind

| 值 | 说明 |
|----|------|
| `kInternal` | 内部操作 |
| `kServer` | 服务端 |
| `kClient` | 客户端 |
| `kProducer` | 生产者 |
| `kConsumer` | 消费者 |