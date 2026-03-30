# OTLP Export 集成测试用例文档

## 文件信息
- **源文件**: `tests/integration/otlp_export_test.cc`
- **测试框架**: Google Test (gtest)
- **测试范围**: AISF Tracer OTLP HTTP 导出器和端到端集成

---

## 1. SimpleSpanProcessor 集成测试套件 (SimpleSpanProcessorIntegrationTest)

### 1.1 ExportSingleSpan
| 项目 | 内容 |
|------|------|
| **测试名称** | SimpleSpanProcessorIntegrationTest.ExportSingleSpan |
| **测试目的** | 验证 SimpleSpanProcessor 导出单个 Span |
| **前置条件** | MockSpanExporter、SimpleSpanProcessor、TracerProvider、Tracer 已创建 |
| **测试步骤** | 1. 使用 Tracer 创建 Span "test-span"<br>2. 设置属性 key="value"<br>3. 结束 Span |
| **预期结果** | Simple processor 同步导出 Span |
| **备注** | 具体行为取决于实现 |
| **测试类型** | 集成测试 |

### 1.2 ExportMultipleSpans
| 项目 | 内容 |
|------|------|
| **测试名称** | SimpleSpanProcessorIntegrationTest.ExportMultipleSpans |
| **测试目的** | 验证 SimpleSpanProcessor 导出多个 Span |
| **前置条件** | MockSpanExporter、SimpleSpanProcessor、TracerProvider、Tracer 已创建 |
| **测试步骤** | 1. 循环创建 10 个 Span<br>2. 每个 Span 设置属性 index=i<br>3. 结束所有 Span<br>4. ForceFlush |
| **预期结果** | 所有 Span 正常导出 |
| **测试类型** | 集成测试 |

### 1.3 Shutdown
| 项目 | 内容 |
|------|------|
| **测试名称** | SimpleSpanProcessorIntegrationTest.Shutdown |
| **测试目的** | 验证 SimpleSpanProcessor Shutdown 功能 |
| **前置条件** | MockSpanExporter、SimpleSpanProcessor、TracerProvider、Tracer 已创建 |
| **测试步骤** | 1. 创建并结束 Span<br>2. 调用 provider Shutdown()<br>3. 验证 exporter IsShutdown() |
| **预期结果** | Shutdown 返回 true，exporter 已关闭 |
| **测试类型** | 集成测试 |

---

## 2. BatchSpanProcessor 集成测试套件 (BatchSpanProcessorIntegrationTest)

### 2.1 BatchExport
| 项目 | 内容 |
|------|------|
| **测试名称** | BatchSpanProcessorIntegrationTest.BatchExport |
| **测试目的** | 验证 BatchSpanProcessor 批量导出 |
| **前置条件** | MockSpanExporter、BatchSpanProcessor (队列100, 延迟100ms, 批次10) 已创建 |
| **测试步骤** | 1. 创建 20 个 Span<br>2. 等待 200ms 让批次导出<br>3. ForceFlush |
| **预期结果** | Span 批量导出 |
| **测试类型** | 集成测试 |

### 2.2 ForceFlush
| 项目 | 内容 |
|------|------|
| **测试名称** | BatchSpanProcessorIntegrationTest.ForceFlush |
| **测试目的** | 验证 BatchSpanProcessor ForceFlush 功能 |
| **前置条件** | MockSpanExporter、BatchSpanProcessor 已创建 |
| **测试步骤** | 1. 创建 15 个 Span<br>2. 调用 ForceFlush(5000ms) |
| **预期结果** | ForceFlush 返回 true |
| **测试类型** | 集成测试 |

### 2.3 Shutdown
| 项目 | 内容 |
|------|------|
| **测试名称** | BatchSpanProcessorIntegrationTest.Shutdown |
| **测试目的** | 验证 BatchSpanProcessor Shutdown 功能 |
| **前置条件** | MockSpanExporter、BatchSpanProcessor 已创建 |
| **测试步骤** | 1. 创建 10 个 Span<br>2. 调用 provider Shutdown() |
| **预期结果** | Shutdown 返回 true |
| **测试类型** | 集成测试 |

---

## 3. OTLP HTTP Exporter 测试套件 (OtlpHttpExporterTest)

### 3.1 CreateExporter
| 项目 | 内容 |
|------|------|
| **测试名称** | OtlpHttpExporterTest.CreateExporter |
| **测试目的** | 验证 OTLP HTTP Exporter 创建和配置 |
| **前置条件** | 无 |
| **测试步骤** | 1. 设置 options.url = "http://localhost:4318/v1/traces"<br>2. 设置 options.timeout = 30000ms |
| **预期结果** | 配置正确设置 |
| **备注** | 实际导出需要 Collector 运行 |
| **测试类型** | 正向测试 |

### 3.2 ExporterWithOptions
| 项目 | 内容 |
|------|------|
| **测试名称** | OtlpHttpExporterTest.ExporterWithOptions |
| **测试目的** | 验证 OTLP HTTP Exporter 配置选项 |
| **前置条件** | 无 |
| **测试步骤** | 1. 设置 URL、timeout、headers (Authorization)<br>2. 验证各配置值 |
| **预期结果** | URL、timeout、headers 正确设置 |
| **测试类型** | 正向测试 |

---

## 4. Resource 测试套件 (ResourceTest)

### 4.1 CreateDefault
| 项目 | 内容 |
|------|------|
| **测试名称** | ResourceTest.CreateDefault |
| **测试目的** | 验证创建默认 Resource |
| **前置条件** | 无 |
| **测试步骤** | 1. 调用 Resource::CreateDefault() |
| **预期结果** | Resource 有效 |
| **测试类型** | 正向测试 |

### 4.2 CreateWithAttributes
| 项目 | 内容 |
|------|------|
| **测试名称** | ResourceTest.CreateWithAttributes |
| **测试目的** | 验证创建带属性的 Resource |
| **前置条件** | 属性映射已准备 |
| **测试步骤** | 1. 创建属性: service.name, service.version, deployment.environment<br>2. 调用 Resource::Create(attrs) |
| **预期结果** | Resource 有效 |
| **测试类型** | 正向测试 |

### 4.3 Merge
| 项目 | 内容 |
|------|------|
| **测试名称** | ResourceTest.Merge |
| **测试目的** | 验证 Resource 合并功能 |
| **前置条件** | 两个 Resource 已创建 |
| **测试步骤** | 1. 创建 resource1 带 key1<br>2. 创建 resource2 带 key2<br>3. 调用 Resource::Merge |
| **预期结果** | 合后的 Resource 有效 |
| **测试类型** | 正向测试 |

---

## 5. 端到端集成测试套件 (EndToEndIntegrationTest)

### 5.1 SimpleTrace
| 项目 | 内容 |
|------|------|
| **测试名称** | EndToEndIntegrationTest.SimpleTrace |
| **测试目的** | 验证简单追踪场景 |
| **前置条件** | MockSpanExporter、TracerProvider (带 resource)、Tracer 已创建 |
| **测试步骤** | 1. 创建 Span "operation"<br>2. 设置属性<br>3. 结束 Span<br>4. ForceFlush |
| **预期结果** | 追踪正常完成 |
| **测试类型** | 集成测试 |

### 5.2 NestedTrace
| 项目 | 内容 |
|------|------|
| **测试名称** | EndToEndIntegrationTest.NestedTrace |
| **测试目的** | 验证嵌套追踪场景 |
| **前置条件** | MockSpanExporter、TracerProvider、Tracer 已创建 |
| **测试步骤** | 1. 创建 parent Span<br>2. 创建 child Span 并设置属性<br>3. 结束 child<br>4. 设置 parent 属性并结束<br>5. ForceFlush |
| **预期结果** | 嵌套追踪正常完成 |
| **测试类型** | 集成测试 |

### 5.3 TraceWithEvents
| 项目 | 内容 |
|------|------|
| **测试名称** | EndToEndIntegrationTest.TraceWithEvents |
| **测试目的** | 验证带事件的追踪 |
| **前置条件** | MockSpanExporter、TracerProvider、Tracer 已创建 |
| **测试步骤** | 1. 创建 Span<br>2. 添加多个事件 (started, processing, completed)<br>3. 结束 Span<br>4. ForceFlush |
| **预期结果** | 事件正确记录 |
| **测试类型** | 集成测试 |

### 5.4 TraceWithStatus
| 项目 | 内容 |
|------|------|
| **测试名称** | EndToEndIntegrationTest.TraceWithStatus |
| **测试目的** | 验证带状态码的追踪 |
| **前置条件** | MockSpanExporter、TracerProvider、Tracer 已创建 |
| **测试步骤** | 1. 创建 Span<br>2. 设置 StatusCode::kOk<br>3. 结束 Span<br>4. ForceFlush |
| **预期结果** | 状态正确设置 |
| **测试类型** | 集成测试 |

### 5.5 TraceWithError
| 项目 | 内容 |
|------|------|
| **测试名称** | EndToEndIntegrationTest.TraceWithError |
| **测试目的** | 验证带错误的追踪 |
| **前置条件** | MockSpanExporter、TracerProvider、Tracer 已创建 |
| **测试步骤** | 1. 创建 Span<br>2. 模拟异常<br>3. RecordException<br>4. 设置 Error 状态<br>5. 结束 Span<br>6. ForceFlush |
| **预期结果** | 错误正确记录 |
| **测试类型** | 集成测试 |

### 5.6 MultipleSpansWithAttributes
| 项目 | 内容 |
|------|------|
| **测试名称** | EndToEndIntegrationTest.MultipleSpansWithAttributes |
| **测试目的** | 验证多个带属性的 Span |
| **前置条件** | MockSpanExporter、TracerProvider、Tracer 已创建 |
| **测试步骤** | 1. 循环创建 10 个 Span<br>2. 每个设置多个属性<br>3. ForceFlush |
| **预期结果** | 所有 Span 和属性正确 |
| **测试类型** | 集成测试 |

### 5.7 HighVolumeTrace
| 项目 | 内容 |
|------|------|
| **测试名称** | EndToEndIntegrationTest.HighVolumeTrace |
| **测试目的** | 验证高吞吐量追踪 |
| **前置条件** | MockSpanExporter、TracerProvider、Tracer 已创建 |
| **测试步骤** | 1. 循环创建 1000 个 Span<br>2. 每个 Span 设置属性<br>3. ForceFlush |
| **预期结果** | 所有 Span 正常导出 |
| **测试类型** | 集成测试 |

---

## 6. Context 传播集成测试套件 (ContextPropagationIntegrationTest)

### 6.1 SpanContextValid
| 项目 | 内容 |
|------|------|
| **测试名称** | ContextPropagationIntegrationTest.SpanContextValid |
| **测试目的** | 验证 SpanContext 有效性 |
| **前置条件** | MockSpanExporter、TracerProvider、Tracer 已创建 |
| **测试步骤** | 1. 创建 Span<br>2. 获取 SpanContext<br>3. 验证 TraceId、SpanId 有效 |
| **预期结果** | SpanContext 有效，TraceId 和 SpanId 有效 |
| **测试类型** | 集成测试 |

### 6.2 ChildSpanInheritsTraceId
| 项目 | 内容 |
|------|------|
| **测试名称** | ContextPropagationIntegrationTest.ChildSpanInheritsTraceId |
| **测试目的** | 验证子 Span 继承父 TraceId |
| **前置条件** | MockSpanExporter、TracerProvider、Tracer 已创建 |
| **测试步骤** | 1. 创建 parent Span<br>2. 使用 parent context 创建 child Span<br>3. 比较 TraceId 和 SpanId |
| **预期结果** | TraceId 相同，SpanId 不同 |
| **测试类型** | 集成测试 |

### 6.3 RootSpanCreatesNewTrace
| 项目 | 内容 |
|------|------|
| **测试名称** | ContextPropagationIntegrationTest.RootSpanCreatesNewTrace |
| **测试目的** | 验证根 Span 创建新 Trace |
| **前置条件** | MockSpanExporter、TracerProvider、Tracer 已创建 |
| **测试步骤** | 1. 设置 root_span = true 创建两个 Span<br>2. 比较 TraceId |
| **预期结果** | 两个 Span TraceId 不同 |
| **测试类型** | 集成测试 |

---

## 7. Sampler 集成测试套件 (SamplerIntegrationTest)

### 7.1 AlwaysOnSampling
| 项目 | 内容 |
|------|------|
| **测试名称** | SamplerIntegrationTest.AlwaysOnSampling |
| **测试目的** | 验证 AlwaysOnSampler 集成 |
| **前置条件** | MockSpanExporter、SimpleSpanProcessor 已创建 |
| **测试步骤** | 1. 创建 AlwaysOnSampler<br>2. 配置 TracerProvider<br>3. 创建 Span<br>4. 验证 IsRecording() |
| **预期结果** | Span IsRecording() 返回 true |
| **测试类型** | 集成测试 |

### 7.2 AlwaysOffSampling
| 项目 | 内容 |
|------|------|
| **测试名称** | SamplerIntegrationTest.AlwaysOffSampling |
| **测试目的** | 验证 AlwaysOffSampler 集成 |
| **前置条件** | MockSpanExporter、SimpleSpanProcessor 已创建 |
| **测试步骤** | 1. 创建 AlwaysOffSampler<br>2. 配置 TracerProvider<br>3. 创建 Span |
| **预期结果** | Span 不记录 |
| **备注** | 具体行为取决于实现 |
| **测试类型** | 集成测试 |

### 7.3 RatioBasedSampling
| 项目 | 内容 |
|------|------|
| **测试名称** | SamplerIntegrationTest.RatioBasedSampling |
| **测试目的** | 验证 TraceIdRatioBasedSampler 集成 (50%采样) |
| **前置条件** | MockSpanExporter、SimpleSpanProcessor 已创建 |
| **测试步骤** | 1. 创建 50% 采样器<br>2. 配置 TracerProvider<br>3. 创建 100 个 Span<br>4. 统计 IsRecording() 数量 |
| **预期结果** | 记录数量在 20-80 范围内 |
| **测试类型** | 集成测试 |

---

## 测试统计
- **测试套件总数**: 7
- **测试用例总数**: 20
- **正向测试**: 5
- **集成测试**: 15