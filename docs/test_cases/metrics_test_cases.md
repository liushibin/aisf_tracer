# Metrics 模块测试用例文档

## 文件信息
- **源文件**: `tests/unit/metrics_test.cc`
- **测试框架**: Google Test (gtest)
- **测试范围**: AISF Tracer Metrics API 和 SDK

---

## 1. MeterProvider 测试套件 (MeterProviderTest)

### 1.1 GetMeter
| 项目 | 内容 |
|------|------|
| **测试名称** | MeterProviderTest.GetMeter |
| **测试目的** | 验证 MeterProvider 能正确创建并返回 Meter 实例 |
| **前置条件** | MeterProviderImpl 实例已创建 |
| **测试步骤** | 1. 创建 MeterProviderImpl 实例<br>2. 调用 GetMeter("test-meter", "1.0.0") |
| **预期结果** | 返回的 Meter 指针不为空 (nullptr) |
| **测试类型** | 正向测试 |

### 1.2 GetSameMeter
| 项目 | 内容 |
|------|------|
| **测试名称** | MeterProviderTest.GetSameMeter |
| **测试目的** | 验证使用相同名称和版本调用 GetMeter 返回相同的 Meter 实例 |
| **前置条件** | MeterProviderImpl 实例已创建 |
| **测试步骤** | 1. 创建 MeterProviderImpl 实例<br>2. 调用 GetMeter("test-meter", "1.0.0") 获取 meter1<br>3. 再次调用 GetMeter("test-meter", "1.0.0") 获取 meter2 |
| **预期结果** | meter1 和 meter2 指向同一实例 |
| **测试类型** | 正向测试 |

### 1.3 GetDifferentMeters
| 项目 | 内容 |
|------|------|
| **测试名称** | MeterProviderTest.GetDifferentMeters |
| **测试目的** | 验证使用不同名称调用 GetMeter 返回不同的 Meter 实例 |
| **前置条件** | MeterProviderImpl 实例已创建 |
| **测试步骤** | 1. 创建 MeterProviderImpl 实例<br>2. 调用 GetMeter("meter-a", "1.0.0") 获取 meter1<br>3. 调用 GetMeter("meter-b", "1.0.0") 获取 meter2 |
| **预期结果** | meter1 和 meter2 指向不同实例 |
| **测试类型** | 正向测试 |

---

## 2. Meter 测试套件 (MeterTest)

### 2.1 CreateInt64Counter
| 项目 | 内容 |
|------|------|
| **测试名称** | MeterTest.CreateInt64Counter |
| **测试目的** | 验证 Meter 能创建 Int64 类型的 Counter |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 InstrumentDescriptor，设置描述和单位<br>2. 调用 CreateInt64Counter("test_counter", descriptor) |
| **预期结果** | 返回的 Counter 指针不为空 |
| **测试类型** | 正向测试 |

### 2.2 CreateDoubleCounter
| 项目 | 内容 |
|------|------|
| **测试名称** | MeterTest.CreateDoubleCounter |
| **测试目的** | 验证 Meter 能创建 Double 类型的 Counter |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 InstrumentDescriptor，设置描述和单位<br>2. 调用 CreateDoubleCounter("test_double_counter", descriptor) |
| **预期结果** | 返回的 Counter 指针不为空 |
| **测试类型** | 正向测试 |

### 2.3 CreateInt64Gauge
| 项目 | 内容 |
|------|------|
| **测试名称** | MeterTest.CreateInt64Gauge |
| **测试目的** | 验证 Meter 能创建 Int64 类型的 Gauge |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 InstrumentDescriptor，设置描述为 "Test gauge"，单位为 "bytes"<br>2. 调用 CreateInt64Gauge("test_gauge", descriptor) |
| **预期结果** | 返回的 Gauge 指针不为空 |
| **测试类型** | 正向测试 |

### 2.4 CreateDoubleGauge
| 项目 | 内容 |
|------|------|
| **测试名称** | MeterTest.CreateDoubleGauge |
| **测试目的** | 验证 Meter 能创建 Double 类型的 Gauge |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 InstrumentDescriptor，设置描述和单位<br>2. 调用 CreateDoubleGauge("test_double_gauge", descriptor) |
| **预期结果** | 返回的 Gauge 指针不为空 |
| **测试类型** | 正向测试 |

### 2.5 CreateInt64Histogram
| 项目 | 内容 |
|------|------|
| **测试名称** | MeterTest.CreateInt64Histogram |
| **测试目的** | 验证 Meter 能创建 Int64 类型的 Histogram |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 InstrumentDescriptor，设置描述和单位<br>2. 调用 CreateInt64Histogram("test_histogram", descriptor) |
| **预期结果** | 返回的 Histogram 指针不为空 |
| **测试类型** | 正向测试 |

### 2.6 CreateDoubleHistogram
| 项目 | 内容 |
|------|------|
| **测试名称** | MeterTest.CreateDoubleHistogram |
| **测试目的** | 验证 Meter 能创建 Double 类型的 Histogram |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 InstrumentDescriptor，设置描述和单位<br>2. 调用 CreateDoubleHistogram("test_double_histogram", descriptor) |
| **预期结果** | 返回的 Histogram 指针不为空 |
| **测试类型** | 正向测试 |

### 2.7 CreateInt64UpDownCounter
| 项目 | 内容 |
|------|------|
| **测试名称** | MeterTest.CreateInt64UpDownCounter |
| **测试目的** | 验证 Meter 能创建 Int64 类型的 UpDownCounter |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 InstrumentDescriptor，设置描述和单位<br>2. 调用 CreateInt64UpDownCounter("test_updown_counter", descriptor) |
| **预期结果** | 返回的 UpDownCounter 指针不为空 |
| **测试类型** | 正向测试 |

### 2.8 CreateDoubleUpDownCounter
| 项目 | 内容 |
|------|------|
| **测试名称** | MeterTest.CreateDoubleUpDownCounter |
| **测试目的** | 验证 Meter 能创建 Double 类型的 UpDownCounter |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 InstrumentDescriptor，设置描述和单位<br>2. 调用 CreateDoubleUpDownCounter("test_double_updown_counter", descriptor) |
| **预期结果** | 返回的 UpDownCounter 指针不为空 |
| **测试类型** | 正向测试 |

---

## 3. Counter 测试套件 (CounterTest)

### 3.1 Int64CounterAdd
| 项目 | 内容 |
|------|------|
| **测试名称** | CounterTest.Int64CounterAdd |
| **测试目的** | 验证 Int64 Counter 的 Add 操作功能 |
| **前置条件** | MeterProvider、Meter 和 Counter 已创建 |
| **测试步骤** | 1. 创建 Int64Counter "requests_total"<br>2. 调用 Add(1) 和 Add(5)<br>3. 创建属性映射，添加 endpoint 和 method 属性<br>4. 调用 Add(1, attrs) |
| **预期结果** | 所有 Add 操作正常执行 |
| **测试类型** | 正向测试 |

### 3.2 DoubleCounterAdd
| 项目 | 内容 |
|------|------|
| **测试名称** | CounterTest.DoubleCounterAdd |
| **测试目的** | 验证 Double Counter 的 Add 操作功能 |
| **前置条件** | MeterProvider、Meter 和 Counter 已创建 |
| **测试步骤** | 1. 创建 DoubleCounter "bytes_sent"<br>2. 调用 Add(1024.5) 和 Add(2048.75)<br>3. 创建属性映射，添加 content_type 属性<br>4. 调用 Add(512.0, attrs) |
| **预期结果** | 所有 Add 操作正常执行 |
| **测试类型** | 正向测试 |

### 3.3 CounterDoesNotSupportNegative
| 项目 | 内容 |
|------|------|
| **测试名称** | CounterTest.CounterDoesNotSupportNegative |
| **测试目的** | 验证 Counter 不支持负数值（仅接受非负值） |
| **前置条件** | MeterProvider、Meter 和 Counter 已创建 |
| **测试步骤** | 1. 创建 Int64Counter "valid_counter"<br>2. 调用 Add(1) |
| **预期结果** | 接口正常接受正值操作 |
| **备注** | Counter 应只接受非负值，Add(-1) 应被忽略或产生错误 |
| **测试类型** | 边界测试 |

---

## 4. Gauge 测试套件 (GaugeTest)

### 4.1 Int64GaugeRecord
| 项目 | 内容 |
|------|------|
| **测试名称** | GaugeTest.Int64GaugeRecord |
| **测试目的** | 验证 Int64 Gauge 的 Record 操作功能 |
| **前置条件** | MeterProvider、Meter 和 Gauge 已创建 |
| **测试步骤** | 1. 创建 Int64Gauge "memory_usage"<br>2. 调用 Record(1024000)<br>3. 创建属性映射，添加 host 属性<br>4. 调用 Record(2048000, attrs) |
| **预期结果** | 所有 Record 操作正常执行 |
| **测试类型** | 正向测试 |

### 4.2 DoubleGaugeRecord
| 项目 | 内容 |
|------|------|
| **测试名称** | GaugeTest.DoubleGaugeRecord |
| **测试目的** | 验证 Double Gauge 的 Record 操作功能 |
| **前置条件** | MeterProvider、Meter 和 Gauge 已创建 |
| **测试步骤** | 1. 创建 DoubleGauge "cpu_usage"<br>2. 调用 Record(45.5) 和 Record(78.2)<br>3. 创建属性映射，添加 core 属性<br>4. 调用 Record(92.1, attrs) |
| **预期结果** | 所有 Record 操作正常执行 |
| **测试类型** | 正向测试 |

### 4.3 GaugeSupportsNegativeValues
| 项目 | 内容 |
|------|------|
| **测试名称** | GaugeTest.GaugeSupportsNegativeValues |
| **测试目的** | 验证 Gauge 支持负数值（与 Counter 不同） |
| **前置条件** | MeterProvider、Meter 和 Gauge 已创建 |
| **测试步骤** | 1. 创建 Int64Gauge "temperature_delta"<br>2. 调用 Record(-10)、Record(5)、Record(-3) |
| **预期结果** | 所有 Record 操作正常执行，包括负值 |
| **测试类型** | 边界测试 |

---

## 5. Histogram 测试套件 (HistogramTest)

### 5.1 Int64HistogramRecord
| 项目 | 内容 |
|------|------|
| **测试名称** | HistogramTest.Int64HistogramRecord |
| **测试目的** | 验证 Int64 Histogram 的 Record 操作功能 |
| **前置条件** | MeterProvider、Meter 和 Histogram 已创建 |
| **测试步骤** | 1. 创建 Int64Histogram "request_duration"<br>2. 调用 Record(10, 50, 100, 500, 1000)<br>3. 创建属性映射，添加 endpoint 属性<br>4. 调用 Record(75, attrs) |
| **预期结果** | 所有 Record 操作正常执行 |
| **测试类型** | 正向测试 |

### 5.2 DoubleHistogramRecord
| 项目 | 内容 |
|------|------|
| **测试名称** | HistogramTest.DoubleHistogramRecord |
| **测试目的** | 验证 Double Histogram 的 Record 操作功能 |
| **前置条件** | MeterProvider、Meter 和 Histogram 已创建 |
| **测试步骤** | 1. 创建 DoubleHistogram "request_duration_seconds"<br>2. 调用 Record(0.001, 0.050, 0.100, 0.500, 1.0)<br>3. 创建属性映射，添加 service 属性<br>4. 调用 Record(0.075, attrs) |
| **预期结果** | 所有 Record 操作正常执行 |
| **测试类型** | 正向测试 |

### 5.3 HistogramBuckets
| 项目 | 内容 |
|------|------|
| **测试名称** | HistogramTest.HistogramBuckets |
| **测试目的** | 验证 Histogram 能将值聚合到桶中 |
| **前置条件** | MeterProvider、Meter 和 Histogram 已创建 |
| **测试步骤** | 1. 创建 DoubleHistogram "latency_ms"<br>2. 循环记录 100 个值 (0-99) |
| **预期结果** | 所有值被正确聚合到相应的桶中 |
| **备注** | 具体桶边界取决于实现 |
| **测试类型** | 正向测试 |

---

## 6. UpDownCounter 测试套件 (UpDownCounterTest)

### 6.1 Int64UpDownCounterAdd
| 项目 | 内容 |
|------|------|
| **测试名称** | UpDownCounterTest.Int64UpDownCounterAdd |
| **测试目的** | 验证 Int64 UpDownCounter 的 Add 操作功能 |
| **前置条件** | MeterProvider、Meter 和 UpDownCounter 已创建 |
| **测试步骤** | 1. 创建 Int64UpDownCounter "active_connections"<br>2. 调用 Add(1)、Add(1)、Add(-1) 模拟连接生命周期<br>3. 创建属性映射，添加 pool 属性<br>4. 调用 Add(5, attrs) |
| **预期结果** | 所有 Add 操作正常执行，包括负值 |
| **测试类型** | 正向测试 |

### 6.2 DoubleUpDownCounterAdd
| 项目 | 内容 |
|------|------|
| **测试名称** | UpDownCounterTest.DoubleUpDownCounterAdd |
| **测试目的** | 验证 Double UpDownCounter 的 Add 操作功能 |
| **前置条件** | MeterProvider、Meter 和 UpDownCounter 已创建 |
| **测试步骤** | 1. 创建 DoubleUpDownCounter "balance"<br>2. 调用 Add(100.50)、Add(-25.75)、Add(50.00) 模拟账户余额<br>3. 创建属性映射，添加 account 属性<br>4. 调用 Add(1000.0, attrs) |
| **预期结果** | 所有 Add 操作正常执行 |
| **测试类型** | 正向测试 |

### 6.3 UpDownCounterSupportsNegative
| 项目 | 内容 |
|------|------|
| **测试名称** | UpDownCounterTest.UpDownCounterSupportsNegative |
| **测试目的** | 验证 UpDownCounter 支持负数值，可递减至负值 |
| **前置条件** | MeterProvider、Meter 和 UpDownCounter 已创建 |
| **测试步骤** | 1. 创建 Int64UpDownCounter "queue_size"<br>2. 调用 Add(10)、Add(-5)、Add(-10) |
| **预期结果** | 所有 Add 操作正常执行，值可变为负数 |
| **测试类型** | 边界测试 |

---

## 7. InstrumentDescriptor 测试套件 (InstrumentDescriptorTest)

### 7.1 BasicFields
| 项目 | 内容 |
|------|------|
| **测试名称** | InstrumentDescriptorTest.BasicFields |
| **测试目的** | 验证 InstrumentDescriptor 的基本字段设置 |
| **前置条件** | 无 |
| **测试步骤** | 1. 创建 InstrumentDescriptor<br>2. 设置 description = "A test instrument"<br>3. 设置 unit = "ms" |
| **预期结果** | description 和 unit 字符串值正确设置 |
| **测试类型** | 正向测试 |

---

## 8. Metrics 集成测试套件 (MetricsIntegrationTest)

### 8.1 MixedInstruments
| 项目 | 内容 |
|------|------|
| **测试名称** | MetricsIntegrationTest.MixedInstruments |
| **测试目的** | 验证多种仪器类型的混合使用 |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 Counter、Gauge、Histogram、UpDownCounter<br>2. 分别调用各自的记录方法 |
| **预期结果** | 所有仪器正常工作 |
| **测试类型** | 集成测试 |

### 8.2 CounterWithMultipleAttributes
| 项目 | 内容 |
|------|------|
| **测试名称** | MetricsIntegrationTest.CounterWithMultipleAttributes |
| **测试目的** | 验证 Counter 支持多维度属性 |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 Counter "http_requests_total"<br>2. 创建三组不同的属性映射（endpoint/method/status 组合）<br>3. 分别调用 Add |
| **预期结果** | 所有带属性的 Add 操作正常执行 |
| **测试类型** | 集成测试 |

### 8.3 LatencyTracking
| 项目 | 内容 |
|------|------|
| **测试名称** | MetricsIntegrationTest.LatencyTracking |
| **测试目的** | 验证 Histogram 用于延迟跟踪的场景 |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 DoubleHistogram "request_duration_seconds"<br>2. 记录 18 个不同范围的延迟值 |
| **预期结果** | 所有延迟值正确记录 |
| **测试类型** | 集成测试 |

### 8.4 GaugeMonitoring
| 项目 | 内容 |
|------|------|
| **测试名称** | MetricsIntegrationTest.GaugeMonitoring |
| **测试目的** | 验证 Gauge 用于资源监控的场景 |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 Int64Gauge "memory_used_bytes"<br>2. 循环 10 次记录模拟内存使用值<br>3. 每次间隔 10ms |
| **预期结果** | 所有监控值正确记录 |
| **测试类型** | 集成测试 |

### 8.5 ConnectionPoolTracking
| 项目 | 内容 |
|------|------|
| **测试名称** | MetricsIntegrationTest.ConnectionPoolTracking |
| **测试目的** | 验证 UpDownCounter 用于连接池跟踪的场景 |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 Int64UpDownCounter "db_connection_pool_size"<br>2. Add(10) 初始化连接池<br>3. 循环 5 次 Add(-1) checkout 连接<br>4. 循环 3 次 Add(1) 返还连接<br>5. Add(-8) 关闭连接池 |
| **预期结果** | 连接池生命周期正确跟踪 |
| **测试类型** | 集成测试 |

---

## 9. Metric 属性测试套件 (MetricAttributesTest)

### 9.1 StringAttribute
| 项目 | 内容 |
|------|------|
| **测试名称** | MetricAttributesTest.StringAttribute |
| **测试目的** | 验证字符串类型属性 |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 Counter<br>2. 设置字符串属性 "service" = "user-service"<br>3. 调用 Add |
| **预期结果** | 字符串属性正确设置 |
| **测试类型** | 正向测试 |

### 9.2 NumericAttribute
| 项目 | 内容 |
|------|------|
| **测试名称** | MetricAttributesTest.NumericAttribute |
| **测试目的** | 验证数值类型属性 |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 Counter<br>2. 设置数值属性 "status_code" = 200, "retry_count" = 3<br>3. 调用 Add |
| **预期结果** | 数值属性正确设置 |
| **测试类型** | 正向测试 |

### 9.3 BoolAttribute
| 项目 | 内容 |
|------|------|
| **测试名称** | MetricAttributesTest.BoolAttribute |
| **测试目的** | 验证布尔类型属性 |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 Counter<br>2. 设置布尔属性 "success" = true, "cached" = false<br>3. 调用 Add |
| **预期结果** | 布尔属性正确设置 |
| **测试类型** | 正向测试 |

### 9.4 MixedAttributes
| 项目 | 内容 |
|------|------|
| **测试名称** | MetricAttributesTest.MixedAttributes |
| **测试目的** | 验证混合类型属性 |
| **前置条件** | MeterProvider 和 Meter 已创建 |
| **测试步骤** | 1. 创建 Counter<br>2. 设置多种类型属性（字符串、数值、布尔）<br>3. 调用 Add |
| **预期结果** | 混合属性正确设置 |
| **测试类型** | 正向测试 |

---

## 测试统计
- **测试套件总数**: 9
- **测试用例总数**: 32
- **正向测试**: 28
- **边界测试**: 4
- **集成测试**: 5