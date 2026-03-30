# Logs 模块测试用例文档

## 文件信息
- **源文件**: `tests/unit/logs_test.cc`
- **测试框架**: Google Test (gtest)
- **测试范围**: AISF Tracer Logs API 和 SDK

---

## 1. Severity 测试套件 (SeverityTest)

### 1.1 SeverityLevels
| 项目 | 内容 |
|------|------|
| **测试名称** | SeverityTest.SeverityLevels |
| **测试目的** | 验证日志严重级别顺序正确 |
| **前置条件** | 无 |
| **测试步骤** | 1. 比较 Trace < Debug < Info < Warn < Error < Fatal |
| **预期结果** | 各级别数值顺序正确递增 |
| **测试类型** | 正向测试 |

### 1.2 SeverityValues
| 项目 | 内容 |
|------|------|
| **测试名称** | SeverityTest.SeverityValues |
| **测试目的** | 验证日志严重级别数值 |
| **前置条件** | 无 |
| **测试步骤** | 1. 验证各级别的数值: Trace=1, Debug=5, Info=9, Warn=13, Error=17, Fatal=21 |
| **预期结果** | 各级别数值正确 |
| **测试类型** | 正向测试 |

---

## 2. LoggerProvider 测试套件 (LoggerProviderTest)

### 2.1 GetLogger
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggerProviderTest.GetLogger |
| **测试目的** | 验证 LoggerProvider 能正确创建并返回 Logger |
| **前置条件** | LoggerProviderImpl 已创建 |
| **测试步骤** | 1. 创建 LoggerProviderImpl<br>2. 调用 GetLogger("test-logger", "1.0.0") |
| **预期结果** | 返回的 Logger 指针不为空 |
| **测试类型** | 正向测试 |

### 2.2 GetSameLogger
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggerProviderTest.GetSameLogger |
| **测试目的** | 验证相同名称版本返回相同 Logger |
| **前置条件** | LoggerProviderImpl 已创建 |
| **测试步骤** | 1. 调用 GetLogger("test-logger", "1.0.0") 获取 logger1<br>2. 再次调用获取 logger2 |
| **预期结果** | logger1 == logger2 |
| **测试类型** | 正向测试 |

### 2.3 GetDifferentLoggers
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggerProviderTest.GetDifferentLoggers |
| **测试目的** | 验证不同名称返回不同 Logger |
| **前置条件** | LoggerProviderImpl 已创建 |
| **测试步骤** | 1. 获取 logger1("logger-a")<br>2. 获取 logger2("logger-b") |
| **预期结果** | logger1 != logger2 |
| **测试类型** | 正向测试 |

### 2.4 Shutdown
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggerProviderTest.Shutdown |
| **测试目的** | 验证 Shutdown 功能 |
| **前置条件** | LoggerProviderImpl 已创建 |
| **测试步骤** | 1. 调用 Shutdown() |
| **预期结果** | 返回 true |
| **测试类型** | 正向测试 |

### 2.5 ForceFlush
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggerProviderTest.ForceFlush |
| **测试目的** | 验证 ForceFlush 功能 |
| **前置条件** | LoggerProviderImpl 已创建 |
| **测试步骤** | 1. 调用 ForceFlush(1000ms) |
| **预期结果** | 返回 true |
| **测试类型** | 正向测试 |

---

## 3. Logger 测试套件 (LoggerTest)

### 3.1 LogWithSeverity
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggerTest.LogWithSeverity |
| **测试目的** | 验证 Logger 各严重级别的日志记录 |
| **前置条件** | LoggerProvider 和 Logger 已创建 |
| **测试步骤** | 1. 调用 Log(Info, "Info message")<br>2. 调用 Log(Warn, "Warning message")<br>3. 调用 Log(Error, "Error message") |
| **预期结果** | 所有日志正常记录 |
| **测试类型** | 正向测试 |

### 3.2 LogWithAttributes
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggerTest.LogWithAttributes |
| **测试目的** | 验证带属性的日志记录 |
| **前置条件** | LoggerProvider 和 Logger 已创建 |
| **测试步骤** | 1. 创建属性映射 (user_id, request_id)<br>2. 调用 Log(Info, "User action logged", attrs) |
| **预期结果** | 日志带属性正常记录 |
| **测试类型** | 正向测试 |

### 3.3 LogWithTimestamp
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggerTest.LogWithTimestamp |
| **测试目的** | 验证带时间戳的日志记录 |
| **前置条件** | LoggerProvider 和 Logger 已创建 |
| **测试步骤** | 1. 获取当前时间戳<br>2. 调用 Log(Debug, "Debug message with timestamp", attrs, ts) |
| **预期结果** | 日志带时间戳正常记录 |
| **测试类型** | 正向测试 |

---

## 4. LogProcessor 测试套件 (LogProcessorTest)

### 4.1 SimpleProcessor
| 项目 | 内容 |
|------|------|
| **测试名称** | LogProcessorTest.SimpleProcessor |
| **测试目的** | 验证 LogRecordProcessor 功能 |
| **前置条件** | MockLogRecordProcessor 已创建 |
| **测试步骤** | 1. 创建 LoggerProvider 并添加 processor<br>2. 获取 Logger 并记录日志<br>3. Shutdown |
| **预期结果** | shutdown_called_ 为 true |
| **测试类型** | 正向测试 |

---

## 5. Logging 集成测试套件 (LoggingIntegrationTest)

### 5.1 BasicLogging
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggingIntegrationTest.BasicLogging |
| **测试目的** | 验证基本日志记录 |
| **前置条件** | LoggerProvider 和 Logger 已创建 |
| **测试步骤** | 1. 记录所有严重级别的日志 (Trace, Debug, Info, Warn, Error, Fatal) |
| **预期结果** | 所有日志正常记录 |
| **测试类型** | 集成测试 |

### 5.2 StructuredLogging
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggingIntegrationTest.StructuredLogging |
| **测试目的** | 验证结构化日志记录 |
| **前置条件** | LoggerProvider 和 Logger 已创建 |
| **测试步骤** | 1. 创建属性映射 (service, version, env)<br>2. 调用 Log(Info, "Service started", attrs) |
| **预期结果** | 结构化日志正常记录 |
| **测试类型** | 集成测试 |

### 5.3 RequestLogging
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggingIntegrationTest.RequestLogging |
| **测试目的** | 验证请求日志记录场景 |
| **前置条件** | LoggerProvider 和 Logger 已创建 |
| **测试步骤** | 1. 创建请求相关属性 (method, endpoint, status_code, duration_ms)<br>2. 调用 Log(Info, "Request completed", attrs) |
| **预期结果** | 请求日志正常记录 |
| **测试类型** | 集成测试 |

### 5.4 ErrorLogging
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggingIntegrationTest.ErrorLogging |
| **测试目的** | 验证错误日志记录场景 |
| **前置条件** | LoggerProvider 和 Logger 已创建 |
| **测试步骤** | 1. 创建错误相关属性 (error_type, error_message, retry_count)<br>2. 调用 Log(Error, "Database operation failed", attrs) |
| **预期结果** | 错误日志正常记录 |
| **测试类型** | 集成测试 |

### 5.5 MultipleLoggers
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggingIntegrationTest.MultipleLoggers |
| **测试目的** | 验证多个 Logger 实例 |
| **前置条件** | LoggerProvider 已创建 |
| **测试步骤** | 1. 获取 logger1("module-a")<br>2. 获取 logger2("module-b")<br>3. 各记录日志 |
| **预期结果** | 多个 Logger 正常工作 |
| **测试类型** | 集成测试 |

### 5.6 HighVolumeLogging
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggingIntegrationTest.HighVolumeLogging |
| **测试目的** | 验证高吞吐量日志记录 |
| **前置条件** | LoggerProvider 和 Logger 已创建 |
| **测试步骤** | 1. 循环 100 次记录日志<br>2. ForceFlush |
| **预期结果** | 所有日志正常记录 |
| **测试类型** | 集成测试 |

### 5.7 ShutdownAndFlush
| 项目 | 内容 |
|------|------|
| **测试名称** | LoggingIntegrationTest.ShutdownAndFlush |
| **测试目的** | 验证 Shutdown 和 ForceFlush 组合使用 |
| **前置条件** | LoggerProvider 和 Logger 已创建 |
| **测试步骤** | 1. 记录最后一条日志<br>2. ForceFlush<br>3. Shutdown |
| **预期结果** | ForceFlush 和 Shutdown 都返回 true |
| **测试类型** | 集成测试 |

---

## 测试统计
- **测试套件总数**: 5
- **测试用例总数**: 14
- **正向测试**: 13
- **集成测试**: 7