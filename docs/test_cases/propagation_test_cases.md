# Propagation 模块测试用例文档

## 文件信息
- **源文件**: `tests/unit/propagation_test.cc`
- **测试框架**: Google Test (gtest)
- **测试范围**: AISF Tracer 上下文传播 API

---

## 1. W3C TraceContext 测试套件 (W3CTraceContextTest)

### 1.1 ParseTraceParent
| 项目 | 内容 |
|------|------|
| **测试名称** | W3CTraceContextTest.ParseTraceParent |
| **测试目的** | 验证解析有效的 traceparent 头 |
| **前置条件** | 有效 traceparent 字符串 |
| **测试步骤** | 1. 解析 "00-0af7651916cd43dd8448eb211c80319c-b7ad6b7169203331-01"<br>2. 验证 TraceId、SpanId、TraceFlags |
| **预期结果** | 解析成功，TraceId 和 SpanId 有效 |
| **测试类型** | 正向测试 |

### 1.2 ParseInvalidTraceParent
| 项目 | 内容 |
|------|------|
| **测试名称** | W3CTraceContextTest.ParseInvalidTraceParent |
| **测试目的** | 验证解析无效 traceparent 头失败 |
| **前置条件** | 无效 traceparent 字符串（长度不足） |
| **测试步骤** | 1. 解析不完整的字符串 |
| **预期结果** | 解析失败返回 false |
| **测试类型** | 边界测试 |

### 1.3 CreateTraceParent
| 项目 | 内容 |
|------|------|
| **测试名称** | W3CTraceContextTest.CreateTraceParent |
| **测试目的** | 验证创建 traceparent 头 |
| **前置条件** | 有效 TraceId、SpanId、TraceFlags |
| **测试步骤** | 1. 创建 TraceId、SpanId、TraceFlags<br>2. 调用 CreateTraceParent |
| **预期结果** | traceparent 长度为 55，以 "00-" 开头 |
| **测试类型** | 正向测试 |

### 1.4 TraceIdConversion
| 项目 | 内容 |
|------|------|
| **测试名称** | W3CTraceContextTest.TraceIdConversion |
| **测试目的** | 验证 TraceId 十六进制转换 |
| **前置条件** | 有效 TraceId |
| **测试步骤** | 1. 创建 TraceId<br>2. 调用 ToLowerBase16() |
| **预期结果** | 返回 32 字符十六进制字符串 |
| **测试类型** | 正向测试 |

### 1.5 SpanIdConversion
| 项目 | 内容 |
|------|------|
| **测试名称** | W3CTraceContextTest.SpanIdConversion |
| **测试目的** | 验证 SpanId 十六进制转换 |
| **前置条件** | 有效 SpanId |
| **测试步骤** | 1. 创建 SpanId<br>2. 调用 ToLowerBase16() |
| **预期结果** | 返回 16 字符十六进制字符串 |
| **测试类型** | 正向测试 |

---

## 2. Baggage 测试套件 (BaggageTest)

### 2.1 SetAndGet
| 项目 | 内容 |
|------|------|
| **测试名称** | BaggageTest.SetAndGet |
| **测试目的** | 验证 Baggage 设置和获取键值 |
| **前置条件** | Baggage 实例已创建 |
| **测试步骤** | 1. 设置 key1=value1, key2=value2<br>2. 获取各键值 |
| **预期结果** | Get 操作成功返回正确值 |
| **测试类型** | 正向测试 |

### 2.2 Remove
| 项目 | 内容 |
|------|------|
| **测试名称** | BaggageTest.Remove |
| **测试目的** | 验证 Baggage 删除键 |
| **前置条件** | Baggage 已有键值 |
| **测试步骤** | 1. 设置 key1=value1<br>2. 验证能获取<br>3. Remove("key1")<br>4. 再次获取 |
| **预期结果** | Remove 后获取失败 |
| **测试类型** | 正向测试 |

### 2.3 Empty
| 项目 | 内容 |
|------|------|
| **测试名称** | BaggageTest.Empty |
| **测试目的** | 验证 Baggage 空状态 |
| **前置条件** | Baggage 实例已创建 |
| **测试步骤** | 1. 验证空 Baggage Empty() 为 true, Size() 为 0<br>2. 设置键值<br>3. 再次验证 |
| **预期结果** | 状态正确变化 |
| **测试类型** | 正向测试 |

### 2.4 ToHeader
| 项目 | 内容 |
|------|------|
| **测试名称** | BaggageTest.ToHeader |
| **测试目的** | 验证 Baggage 转换为头格式 |
| **前置条件** | Baggage 有键值 |
| **测试步骤** | 1. 设置多个键值<br>2. 调用 ToHeader() |
| **预期结果** | 返回非空字符串，包含所有键值对 |
| **测试类型** | 正向测试 |

### 2.5 FromHeader
| 项目 | 内容 |
|------|------|
| **测试名称** | BaggageTest.FromHeader |
| **测试目的** | 验证从头格式解析 Baggage |
| **前置条件** | 有效头字符串 |
| **测试步骤** | 1. 使用 "key1=value1,key2=value2" 解析 |
| **预期结果** | 所有键值正确解析 |
| **测试类型** | 正向测试 |

### 2.6 FromEmptyHeader
| 项目 | 内容 |
|------|------|
| **测试名称** | BaggageTest.FromEmptyHeader |
| **测试目的** | 验证从空头格式解析 Baggage |
| **前置条件** | 空字符串 |
| **测试步骤** | 1. 使用空字符串解析 |
| **预期结果** | Baggage 为空 |
| **测试类型** | 边界测试 |

---

## 3. BaggagePropagator 测试套件 (BaggagePropagatorTest)

### 3.1 InjectExtract
| 项目 | 内容 |
|------|------|
| **测试名称** | BaggagePropagatorTest.InjectExtract |
| **测试目的** | 验证 BaggagePropagator 注入和提取 |
| **前置条件** | BaggagePropagator 和 Baggage 已创建 |
| **测试步骤** | 1. 设置 Baggage 键值<br>2. 设置到 Context<br>3. Inject 到 carrier<br>4. 验证 baggage 头 |
| **预期结果** | baggage 头包含所有键值 |
| **测试类型** | 正向测试 |

### 3.2 ExtractFromCarrier
| 项目 | 内容 |
|------|------|
| **测试名称** | BaggagePropagatorTest.ExtractFromCarrier |
| **测试目的** | 验证从 Carrier 提取 Baggage |
| **前置条件** | Carrier 有 baggage 头 |
| **测试步骤** | 1. 设置 carrier baggage 头<br>2. Extract<br>3. 验证 Baggage |
| **预期结果** | Baggage 正确提取 |
| **测试类型** | 正向测试 |

### 3.3 ExtractEmpty
| 项目 | 内容 |
|------|------|
| **测试名称** | BaggagePropagatorTest.ExtractEmpty |
| **测试目的** | 验证从空 Carrier 提取空 Baggage |
| **前置条件** | Carrier 无 baggage 头 |
| **测试步骤** | 1. Carrier 无设置<br>2. Extract |
| **预期结果** | Baggage 为空 |
| **测试类型** | 边界测试 |

---

## 4. HttpHeadersCarrier 测试套件 (HttpHeadersCarrierTest)

### 4.1 SetAndGet
| 项目 | 内容 |
|------|------|
| **测试名称** | HttpHeadersCarrierTest.SetAndGet |
| **测试目的** | 验证 HTTP Headers Carrier 设置和获取 |
| **前置条件** | HttpHeadersCarrier 已创建 |
| **测试步骤** | 1. 设置 Content-Type 和 Authorization 头<br>2. 获取验证 |
| **预期结果** | 正确获取头值 |
| **测试类型** | 正向测试 |

### 4.2 CaseInsensitiveGet
| 项目 | 内容 |
|------|------|
| **测试名称** | HttpHeadersCarrierTest.CaseInsensitiveGet |
| **测试目的** | 验证 HTTP 头大小写不敏感获取 |
| **前置条件** | HttpHeadersCarrier 有头 |
| **测试步骤** | 1. 设置 content-type 头<br>2. 用不同大小写获取 |
| **预期结果** | 所有大小写都能正确获取 |
| **测试类型** | 正向测试 |

---

## 5. TraceIdSpanId 测试套件 (TraceIdSpanIdTest)

### 5.1 TraceIdValidity
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdSpanIdTest.TraceIdValidity |
| **测试目的** | 验证 TraceId 有效性判断 |
| **前置条件** | 无 |
| **测试步骤** | 1. 创建有效 TraceId<br>2. 创建默认 TraceId |
| **预期结果** | 有效 ID IsValid() true，无效 false |
| **测试类型** | 正向测试 |

### 5.2 SpanIdValidity
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdSpanIdTest.SpanIdValidity |
| **测试目的** | 验证 SpanId 有效性判断 |
| **前置条件** | 无 |
| **测试步骤** | 1. 创建有效 SpanId<br>2. 创建默认 SpanId |
| **预期结果** | 有效 ID IsValid() true，无效 false |
| **测试类型** | 正向测试 |

### 5.3 TraceIdHexRoundtrip
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdSpanIdTest.TraceIdHexRoundtrip |
| **测试目的** | 验证 TraceId 十六进制往返转换 |
| **前置条件** | 有效 TraceId |
| **测试步骤** | 1. 创建 TraceId<br>2. 转换为十六进制<br>3. 从十六进制解析 |
| **预期结果** | 解析后的 ID 与原始相等 |
| **测试类型** | 正向测试 |

### 5.4 SpanIdHexRoundtrip
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdSpanIdTest.SpanIdHexRoundtrip |
| **测试目的** | 验证 SpanId 十六进制往返转换 |
| **前置条件** | 有效 SpanId |
| **测试步骤** | 1. 创建 SpanId<br>2. 转换为十六进制<br>3. 从十六进制解析 |
| **预期结果** | 解析后的 ID 与原始相等 |
| **测试类型** | 正向测试 |

### 5.5 RandomGeneration
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdSpanIdTest.RandomGeneration |
| **测试目的** | 验证 TraceId 随机生成 |
| **前置条件** | 无 |
| **测试步骤** | 1. 生成两个随机 TraceId |
| **预期结果** | 都有效且不相等 |
| **测试类型** | 正向测试 |

### 5.6 SpanIdRandomGeneration
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdSpanIdTest.SpanIdRandomGeneration |
| **测试目的** | 验证 SpanId 随机生成 |
| **前置条件** | 无 |
| **测试步骤** | 1. 生成两个随机 SpanId |
| **预期结果** | 都有效且不相等 |
| **测试类型** | 正向测试 |

---

## 6. TraceFlags 测试套件 (TraceFlagsTest)

### 6.1 DefaultFlags
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceFlagsTest.DefaultFlags |
| **测试目的** | 验证默认 TraceFlags 未采样 |
| **前置条件** | 无 |
| **测试步骤** | 1. 创建默认 TraceFlags |
| **预期结果** | IsSampled() 返回 false |
| **测试类型** | 正向测试 |

### 6.2 SampledFlag
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceFlagsTest.SampledFlag |
| **测试目的** | 验证采样 TraceFlags |
| **前置条件** | 无 |
| **测试步骤** | 1. 创建 TraceFlags(0x01) |
| **预期结果** | IsSampled() 返回 true |
| **测试类型** | 正向测试 |

### 6.3 HexConversion
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceFlagsTest.HexConversion |
| **测试目的** | 验证 TraceFlags 十六进制转换 |
| **前置条件** | 有效 TraceFlags |
| **测试步骤** | 1. 创建 TraceFlags(0x01)<br>2. ToLowerBase16() |
| **预期结果** | 返回 "01" |
| **测试类型** | 正向测试 |

---

## 7. SpanContext 测试套件 (SpanContextTest)

### 7.1 ValidSpanContext
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanContextTest.ValidSpanContext |
| **测试目的** | 验证有效 SpanContext |
| **前置条件** | 有效 TraceId、SpanId、TraceFlags |
| **测试步骤** | 1. 创建 SpanContext<br>2. 验证各项属性 |
| **预期结果** | IsValid() true, IsSampled() true, IsRemote() false |
| **测试类型** | 正向测试 |

### 7.2 InvalidSpanContext
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanContextTest.InvalidSpanContext |
| **测试目的** | 验证无效 SpanContext |
| **前置条件** | 无 |
| **测试步骤** | 1. 创建默认 SpanContext |
| **预期结果** | IsValid() false |
| **测试类型** | 正向测试 |

### 7.3 RemoteSpanContext
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanContextTest.RemoteSpanContext |
| **测试目的** | 验证远程 SpanContext |
| **前置条件** | 有效 TraceId、SpanId |
| **测试步骤** | 1. 创建本地 SpanContext<br>2. 创建远程 SpanContext |
| **预期结果** | 本地 IsRemote() false，远程 true |
| **测试类型** | 正向测试 |

### 7.4 GetTraceIdSpanId
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanContextTest.GetTraceIdSpanId |
| **测试目的** | 验证获取 TraceId 和 SpanId |
| **前置条件** | 有效 SpanContext |
| **测试步骤** | 1. 创建 SpanContext<br>2. 获取 TraceId 和 SpanId |
| **预期结果** | 返回正确的 TraceId 和 SpanId |
| **测试类型** | 正向测试 |

---

## 8. CompositePropagator 测试套件 (CompositePropagatorTest)

### 8.1 EmptyComposite
| 项目 | 内容 |
|------|------|
| **测试名称** | CompositePropagatorTest.EmptyComposite |
| **测试目的** | 验证空组合传播器 |
| **前置条件** | 无传播器列表 |
| **测试步骤** | 1. 创建空 CompositePropagator<br>2. Inject 和 Extract |
| **预期结果** | 不崩溃 |
| **测试类型** | 正向测试 |

---

## 9. NoopPropagator 测试套件 (NoopPropagatorTest)

### 9.1 NoInjection
| 项目 | 内容 |
|------|------|
| **测试名称** | NoopPropagatorTest.NoInjection |
| **测试目的** | 验证 NoopPropagator 不注入 |
| **前置条件** | NoopPropagator 已创建 |
| **测试步骤** | 1. Inject<br>2. 验证 carrier 头为空 |
| **预期结果** | traceparent 和 baggage 头为空 |
| **测试类型** | 正向测试 |

### 9.2 NoExtraction
| 项目 | 内容 |
|------|------|
| **测试名称** | NoopPropagatorTest.NoExtraction |
| **测试目的** | 验证 NoopPropagator 不提取 |
| **前置条件** | NoopPropagator 已创建，carrier 有头 |
| **测试步骤** | 1. 设置 carrier traceparent<br>2. Extract |
| **预期结果** | Context 不变 |
| **测试类型** | 正向测试 |

---

## 测试统计
- **测试套件总数**: 9
- **测试用例总数**: 28
- **正向测试**: 24
- **边界测试**: 4