# AISF Tracer 测试用例文档索引

本目录包含 AISF Tracer 项目所有测试用例的详细文档。

## 文档列表

| 文档文件 | 测试源文件 | 测试范围 | 测试用例数 |
|----------|-----------|----------|-----------|
| [metrics_test_cases.md](./metrics_test_cases.md) | tests/unit/metrics_test.cc | Metrics API/SDK | 32 |
| [trace_test_cases.md](./trace_test_cases.md) | tests/unit/trace_test.cc | Trace API/SDK | 62 |
| [logs_test_cases.md](./logs_test_cases.md) | tests/unit/logs_test.cc | Logs API/SDK | 14 |
| [propagation_test_cases.md](./propagation_test_cases.md) | tests/unit/propagation_test.cc | 上下文传播 | 28 |
| [otlp_export_test_cases.md](./otlp_export_test_cases.md) | tests/integration/otlp_export_test.cc | OTLP 导出集成 | 20 |

## 测试概览

### 测试框架
- **Google Test (gtest)** - 所有单元测试和集成测试使用 Google Test 框架

### 测试类型分布
- **正向测试**: 验证功能正常工作
- **边界测试**: 验证边界条件和异常处理
- **集成测试**: 验证多个组件协同工作

### 测试覆盖模块
1. **Metrics 模块** - MeterProvider, Meter, Counter, Gauge, Histogram, UpDownCounter
2. **Trace 模块** - TraceId, SpanId, TraceFlags, SpanContext, Timestamp, Duration, AttributeValue, Stopwatch, TracerProvider, Tracer, Span, Sampler, Processor
3. **Logs 模块** - Severity, LoggerProvider, Logger, LogProcessor
4. **Propagation 模块** - W3C TraceContext, Baggage, BaggagePropagator, HttpHeadersCarrier, CompositePropagator, NoopPropagator
5. **OTLP Export** - SimpleSpanProcessor, BatchSpanProcessor, OTLP HTTP Exporter, Resource, 端到端集成, Context 传播集成, Sampler 集成

## 测试统计汇总

| 模块 | 测试套件数 | 测试用例数 | 正向测试 | 边界测试 | 集成测试 |
|------|-----------|-----------|---------|---------|---------|
| Metrics | 9 | 32 | 28 | 4 | 5 |
| Trace | 14 | 62 | 58 | 2 | 4 |
| Logs | 5 | 14 | 13 | 0 | 7 |
| Propagation | 9 | 28 | 24 | 4 | 0 |
| OTLP Export | 7 | 20 | 5 | 0 | 15 |
| **总计** | **44** | **156** | **128** | **10** | **31** |

## 文档格式说明

每个测试用例文档包含以下信息：
- **测试名称**: 测试函数名称
- **测试目的**: 测试的目标和验证内容
- **前置条件**: 执行测试前需要准备的条件
- **测试步骤**: 详细测试操作步骤
- **预期结果**: 测试期望的输出或状态
- **测试类型**: 正向测试/边界测试/集成测试

## 使用说明

1. 开发人员可以根据测试用例文档了解每个测试的详细内容
2. 新增测试时应参照现有格式添加对应的测试用例文档
3. 测试用例文档可用于：
   - 测试代码评审
   - 测试覆盖率分析
   - 新功能测试设计参考
   - 问题追踪和回归测试

---

*文档生成日期: 2026-03-29*