# Trace 模块测试用例文档

## 文件信息
- **源文件**: `tests/unit/trace_test.cc`
- **测试框架**: Google Test (gtest)
- **测试范围**: AISF Tracer Trace API 和 SDK

---

## 1. TraceId 测试套件 (TraceIdTest)

### 1.1 DefaultConstructorCreatesInvalidId
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdTest.DefaultConstructorCreatesInvalidId |
| **测试目的** | 验证默认构造的 TraceId 为无效 ID |
| **前置条件** | 无 |
| **测试步骤** | 1. 使用默认构造函数创建 TraceId |
| **预期结果** | IsValid() 返回 false，IsInvalid() 返回 true |
| **测试类型** | 正向测试 |

### 1.2 ConstructFromByteArray
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdTest.ConstructFromByteArray |
| **测试目的** | 验证从字节数组构造有效 TraceId |
| **前置条件** | 16 字节的数组已准备 |
| **测试步骤** | 1. 创建 16 字节数组 {1,2,3,...,16}<br>2. 从数组构造 TraceId |
| **预期结果** | IsValid() 返回 true |
| **测试类型** | 正向测试 |

### 1.3 ConstructFromNullptr
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdTest.ConstructFromNullptr |
| **测试目的** | 验证从 nullptr 构造无效 TraceId |
| **前置条件** | 无 |
| **测试步骤** | 1. 使用 nullptr 构造 TraceId |
| **预期结果** | IsValid() 返回 false |
| **测试类型** | 边界测试 |

### 1.4 ConstructFromUint64Pair
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdTest.ConstructFromUint64Pair |
| **测试目的** | 验证从两个 uint64 构造 TraceId |
| **前置条件** | 无 |
| **测试步骤** | 1. 使用 (0x0102030405060708ULL, 0x090A0B0C0D0E0F10ULL) 构造 TraceId<br>2. 验证 Upper() 和 Lower() 值 |
| **预期结果** | IsValid() 返回 true，Upper/Lower 值正确 |
| **测试类型** | 正向测试 |

### 1.5 CopyConstructor
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdTest.CopyConstructor |
| **测试目的** | 验证拷贝构造函数 |
| **前置条件** | 已有有效 TraceId |
| **测试步骤** | 1. 创建 TraceId id1<br>2. 使用拷贝构造创建 id2(id1) |
| **预期结果** | id1 == id2 |
| **测试类型** | 正向测试 |

### 1.6 AssignmentOperator
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdTest.AssignmentOperator |
| **测试目的** | 验证赋值运算符 |
| **前置条件** | 已有有效 TraceId |
| **测试步骤** | 1. 创建 TraceId id1<br>2. 创建默认 TraceId id2<br>3. 执行 id2 = id1 |
| **预期结果** | id1 == id2 |
| **测试类型** | 正向测试 |

### 1.7 ToLowerBase16
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdTest.ToLowerBase16 |
| **测试目的** | 验证 TraceId 转换为小写十六进制字符串 |
| **前置条件** | 有效 TraceId |
| **测试步骤** | 1. 创建特定字节值的 TraceId<br>2. 调用 ToLowerBase16() |
| **预期结果** | 返回 32 字符的十六进制字符串 "0123456789abcdeffedcba9876543210" |
| **测试类型** | 正向测试 |

### 1.8 FromHex
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdTest.FromHex |
| **测试目的** | 验证从十六进制字符串解析 TraceId |
| **前置条件** | 有效十六进制字符串 |
| **测试步骤** | 1. 使用 "0123456789abcdeffedcba9876543210" 解析<br>2. 验证字节值 |
| **预期结果** | 各字节值与预期匹配 |
| **测试类型** | 正向测试 |

### 1.9 GenerateRandom
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdTest.GenerateRandom |
| **测试目的** | 验证随机生成 TraceId 的有效性 |
| **前置条件** | 无 |
| **测试步骤** | 1. 调用 GenerateRandom() 生成两个 TraceId |
| **预期结果** | 两个 ID 都有效，且不相等 |
| **测试类型** | 正向测试 |

### 1.10 ComparisonOperators
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIdTest.ComparisonOperators |
| **测试目的** | 验证比较运算符 (==, !=, <, <=, >, >=) |
| **前置条件** | 已有多个 TraceId |
| **测试步骤** | 1. 创建 id1(1,1), id2(1,1), id3(2,1)<br>2. 执行各比较运算 |
| **预期结果** | 比较结果正确 |
| **测试类型** | 正向测试 |

---

## 2. SpanId 测试套件 (SpanIdTest)

### 2.1 DefaultConstructorCreatesInvalidId
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanIdTest.DefaultConstructorCreatesInvalidId |
| **测试目的** | 验证默认构造的 SpanId 为无效 ID |
| **前置条件** | 无 |
| **测试步骤** | 1. 使用默认构造函数创建 SpanId |
| **预期结果** | IsValid() 返回 false，IsInvalid() 返回 true |
| **测试类型** | 正向测试 |

### 2.2 ConstructFromByteArray
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanIdTest.ConstructFromByteArray |
| **测试目的** | 验证从字节数组构造有效 SpanId |
| **前置条件** | 8 字节数组已准备 |
| **测试步骤** | 1. 创建 8 字节数组 {1,2,3,...,8}<br>2. 从数组构造 SpanId |
| **预期结果** | IsValid() 返回 true |
| **测试类型** | 正向测试 |

### 2.3 ConstructFromUint64
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanIdTest.ConstructFromUint64 |
| **测试目的** | 验证从 uint64 构造 SpanId |
| **前置条件** | 无 |
| **测试步骤** | 1. 使用 0x0102030405060708ULL 构造 SpanId<br>2. 验证 Value() |
| **预期结果** | IsValid() 返回 true，Value() 值正确 |
| **测试类型** | 正向测试 |

### 2.4 ToLowerBase16
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanIdTest.ToLowerBase16 |
| **测试目的** | 验证 SpanId 转换为小写十六进制字符串 |
| **前置条件** | 有效 SpanId |
| **测试步骤** | 1. 创建特定字节值的 SpanId<br>2. 调用 ToLowerBase16() |
| **预期结果** | 返回 16 字符的十六进制字符串 "0123456789abcdef" |
| **测试类型** | 正向测试 |

### 2.5 FromHex
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanIdTest.FromHex |
| **测试目的** | 验证从十六进制字符串解析 SpanId |
| **前置条件** | 有效十六进制字符串 |
| **测试步骤** | 1. 使用 "0123456789abcdef" 解析<br>2. 验证值 |
| **预期结果** | IsValid() 返回 true，Value() 正确 |
| **测试类型** | 正向测试 |

### 2.6 GenerateRandom
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanIdTest.GenerateRandom |
| **测试目的** | 验证随机生成 SpanId 的有效性 |
| **前置条件** | 无 |
| **测试步骤** | 1. 调用 GenerateRandom() 生成两个 SpanId |
| **预期结果** | 两个 ID 都有效，且不相等 |
| **测试类型** | 正向测试 |

### 2.7 ComparisonOperators
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanIdTest.ComparisonOperators |
| **测试目的** | 验证比较运算符 |
| **前置条件** | 已有多个 SpanId |
| **测试步骤** | 1. 创建 id1(1), id2(1), id3(2)<br>2. 执行各比较运算 |
| **预期结果** | 比较结果正确 |
| **测试类型** | 正向测试 |

---

## 3. TraceFlags 测试套件 (TraceFlagsTest)

### 3.1 DefaultConstructor
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceFlagsTest.DefaultConstructor |
| **测试目的** | 验证默认构造的 TraceFlags 值为 0 |
| **前置条件** | 无 |
| **测试步骤** | 1. 使用默认构造函数创建 TraceFlags |
| **预期结果** | Value() 返回 0，IsSampled() 返回 false |
| **测试类型** | 正向测试 |

### 3.2 ConstructFromByte
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceFlagsTest.ConstructFromByte |
| **测试目的** | 验证从字节值构造 TraceFlags |
| **前置条件** | 无 |
| **测试步骤** | 1. 使用 0x01 构造 TraceFlags |
| **预期结果** | IsSampled() 返回 true，Value() 返回 0x01 |
| **测试类型** | 正向测试 |

### 3.3 WithSampled
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceFlagsTest.WithSampled |
| **测试目的** | 验证 WithSampled 方法设置采样标志 |
| **前置条件** | TraceFlags 已创建 |
| **测试步骤** | 1. 创建默认 TraceFlags<br>2. 调用 WithSampled(true) 设置采样<br>3. 调用 WithSampled(false) 取消采样 |
| **预期结果** | 采样标志正确设置和取消 |
| **测试类型** | 正向测试 |

### 3.4 ToLowerBase16
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceFlagsTest.ToLowerBase16 |
| **测试目的** | 验证 TraceFlags 转换为十六进制字符串 |
| **前置条件** | 有效 TraceFlags |
| **测试步骤** | 1. 创建 TraceFlags(0x01) 和 TraceFlags(0xff)<br>2. 调用 ToLowerBase16() |
| **预期结果** | 返回 "01" 和 "ff" |
| **测试类型** | 正向测试 |

### 3.5 FromHex
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceFlagsTest.FromHex |
| **测试目的** | 验证从十六进制字符串解析 TraceFlags |
| **前置条件** | 有效十六进制字符串 |
| **测试步骤** | 1. 使用 "01" 解析 TraceFlags |
| **预期结果** | IsSampled() 返回 true，Value() 正确 |
| **测试类型** | 正向测试 |

### 3.6 ComparisonOperators
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceFlagsTest.ComparisonOperators |
| **测试目的** | 验证比较运算符 |
| **前置条件** | 已有多个 TraceFlags |
| **测试步骤** | 1. 创建 f1(0x01), f2(0x01), f3(0x02)<br>2. 执行比较运算 |
| **预期结果** | 比较结果正确 |
| **测试类型** | 正向测试 |

---

## 4. SpanContext 测试套件 (SpanContextTest)

### 4.1 DefaultConstructorCreatesInvalid
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanContextTest.DefaultConstructorCreatesInvalid |
| **测试目的** | 验证默认构造的 SpanContext 无效 |
| **前置条件** | 无 |
| **测试步骤** | 1. 使用默认构造函数创建 SpanContext |
| **预期结果** | IsValid() 返回 false |
| **测试类型** | 正向测试 |

### 4.2 ConstructWithTraceAndSpanId
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanContextTest.ConstructWithTraceAndSpanId |
| **测试目的** | 验证从 TraceId、SpanId、TraceFlags 构造有效 SpanContext |
| **前置条件** | 有效 TraceId、SpanId、TraceFlags |
| **测试步骤** | 1. 创建 TraceId、SpanId、TraceFlags<br>2. 构造 SpanContext |
| **预期结果** | IsValid() 返回 true，IsSampled() 返回 true |
| **测试类型** | 正向测试 |

### 4.3 IsRemote
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanContextTest.IsRemote |
| **测试目的** | 验证 IsRemote 属性 |
| **前置条件** | 有效 TraceId、SpanId |
| **测试步骤** | 1. 创建本地 SpanContext (is_remote=false)<br>2. 创建远程 SpanContext (is_remote=true) |
| **预期结果** | 本地 IsRemote() 返回 false，远程返回 true |
| **测试类型** | 正向测试 |

### 4.4 WithRemote
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanContextTest.WithRemote |
| **测试目的** | 验证 WithRemote 方法设置远程属性 |
| **前置条件** | 本地 SpanContext 已创建 |
| **测试步骤** | 1. 创建本地 SpanContext<br>2. 调用 WithRemote(true) |
| **预期结果** | 返回的 SpanContext IsRemote() 返回 true，ID 不变 |
| **测试类型** | 正向测试 |

### 4.5 ComparisonOperators
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanContextTest.ComparisonOperators |
| **测试目的** | 验证比较运算符 |
| **前置条件** | 已有多个 SpanContext |
| **测试步骤** | 1. 创建相同和不同的 SpanContext<br>2. 执行比较运算 |
| **预期结果** | 比较结果正确 |
| **测试类型** | 正向测试 |

### 4.6 GetInvalid
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanContextTest.GetInvalid |
| **测试目的** | 验证 GetInvalid() 返回无效 SpanContext |
| **前置条件** | 无 |
| **测试步骤** | 1. 调用 SpanContext::GetInvalid() |
| **预期结果** | IsValid() 返回 false |
| **测试类型** | 正向测试 |

---

## 5. Timestamp 测试套件 (TimestampTest)

### 5.1 DefaultConstructorCreatesInvalid
| 项目 | 内容 |
|------|------|
| **测试名称** | TimestampTest.DefaultConstructorCreatesInvalid |
| **测试目的** | 验证默认构造的 Timestamp 无效/为零 |
| **前置条件** | 无 |
| **测试步骤** | 1. 使用默认构造函数创建 Timestamp |
| **预期结果** | IsValid() 返回 false，IsZero() 返回 true |
| **测试类型** | 正向测试 |

### 5.2 ConstructFromNanoseconds
| 项目 | 内容 |
|------|------|
| **测试名称** | TimestampTest.ConstructFromNanoseconds |
| **测试目的** | 验证从纳秒构造 Timestamp |
| **前置条件** | 无 |
| **测试步骤** | 1. 使用 1234567890 纳秒构造 Timestamp |
| **预期结果** | NanosecondsSinceEpoch() 返回正确值，IsValid() 返回 true |
| **测试类型** | 正向测试 |

### 5.3 Now
| 项目 | 内容 |
|------|------|
| **测试名称** | TimestampTest.Now |
| **测试目的** | 验证 Timestamp::Now() 获取当前时间 |
| **前置条件** | 无 |
| **测试步骤** | 1. 获取 ts1 = Timestamp::Now()<br>2. 等待 10ms<br>3. 获取 ts2 = Timestamp::Now() |
| **预期结果** | 两个 Timestamp 都有效，ts1 < ts2 |
| **测试类型** | 正向测试 |

### 5.4 FromMilliseconds
| 项目 | 内容 |
|------|------|
| **测试名称** | TimestampTest.FromMilliseconds |
| **测试目的** | 验证 FromMilliseconds 工厂方法 |
| **前置条件** | 无 |
| **测试步骤** | 1. 调用 FromMilliseconds(1000) |
| **预期结果** | MillisecondsSinceEpoch() 返回 1000，纳秒值正确 |
| **测试类型** | 正向测试 |

### 5.5 FromMicroseconds
| 项目 | 内容 |
|------|------|
| **测试名称** | TimestampTest.FromMicroseconds |
| **测试目的** | 验证 FromMicroseconds 工厂方法 |
| **前置条件** | 无 |
| **测试步骤** | 1. 调用 FromMicroseconds(1000) |
| **预期结果** | MicrosecondsSinceEpoch() 返回 1000，纳秒值正确 |
| **测试类型** | 正向测试 |

### 5.6 ArithmeticOperators
| 项目 | 内容 |
|------|------|
| **测试名称** | TimestampTest.ArithmeticOperators |
| **测试目的** | 验证算术运算符 (+, -) |
| **前置条件** | 有效 Timestamp |
| **测试步骤** | 1. 创建 ts1(1000000000)<br>2. ts2 = ts1 + 500ms<br>3. ts3 = ts2 - 500ms |
| **预期结果** | ts2 纳秒值为 1500000000，ts3 == ts1 |
| **测试类型** | 正向测试 |

### 5.7 ComparisonOperators
| 项目 | 内容 |
|------|------|
| **测试名称** | TimestampTest.ComparisonOperators |
| **测试目的** | 验证比较运算符 |
| **前置条件** | 已有多个 Timestamp |
| **测试步骤** | 1. 创建 ts1(1000), ts2(1000), ts3(2000)<br>2. 执行比较运算 |
| **预期结果** | 比较结果正确 |
| **测试类型** | 正向测试 |

### 5.8 ToISO8601
| 项目 | 内容 |
|------|------|
| **测试名称** | TimestampTest.ToISO8601 |
| **测试目的** | 验证转换为 ISO 8601 格式字符串 |
| **前置条件** | 有效 Timestamp |
| **测试步骤** | 1. 创建 Timestamp(2021-01-01 00:00:00.123456789 UTC)<br>2. 调用 ToISO8601() |
| **预期结果** | 字符串包含 "2021-01-01"、"00:00:00"、"123456789Z" |
| **测试类型** | 正向测试 |

---

## 6. Duration 测试套件 (DurationTest)

### 6.1 DefaultConstructor
| 项目 | 内容 |
|------|------|
| **测试名称** | DurationTest.DefaultConstructor |
| **测试目的** | 验证默认构造的 Duration 为零 |
| **前置条件** | 无 |
| **测试步骤** | 1. 使用默认构造函数创建 Duration |
| **预期结果** | IsZero() 返回 true |
| **测试类型** | 正向测试 |

### 6.2 FactoryMethods
| 项目 | 内容 |
|------|------|
| **测试名称** | DurationTest.FactoryMethods |
| **测试目的** | 验证各工厂方法 (Nanoseconds, Microseconds, Milliseconds, Seconds) |
| **前置条件** | 无 |
| **测试步骤** | 1. 创建各单位的 Duration<br>2. 验证各单位转换正确 |
| **预期结果** | 各单位值正确，纳秒转换正确 |
| **测试类型** | 正向测试 |

### 6.3 ArithmeticOperators
| 项目 | 内容 |
|------|------|
| **测试名称** | DurationTest.ArithmeticOperators |
| **测试目的** | 验证算术运算符 (+, -, -) |
| **前置条件** | 有效 Duration |
| **测试步骤** | 1. 创建 d1(500ms), d2(300ms)<br>2. 计算 sum, diff, neg |
| **预期结果** | sum=800ms, diff=200ms, neg 为负 |
| **测试类型** | 正向测试 |

### 6.4 ComparisonOperators
| 项目 | 内容 |
|------|------|
| **测试名称** | DurationTest.ComparisonOperators |
| **测试目的** | 验证比较运算符 |
| **前置条件** | 已有多个 Duration |
| **测试步骤** | 1. 创建 d1(500ms), d2(500ms), d3(1000ms)<br>2. 执行比较运算 |
| **预期结果** | 比较结果正确 |
| **测试类型** | 正向测试 |

---

## 7. AttributeValue 测试套件 (AttributeValueTest)

### 7.1 DefaultConstructor
| 项目 | 内容 |
|------|------|
| **测试名称** | AttributeValueTest.DefaultConstructor |
| **测试目的** | 验证默认构造的 AttributeValue 为 null |
| **前置条件** | 无 |
| **测试步骤** | 1. 使用默认构造函数创建 AttributeValue |
| **预期结果** | IsNull() 返回 true，GetType() 返回 kNull |
| **测试类型** | 正向测试 |

### 7.2 BoolValue
| 项目 | 内容 |
|------|------|
| **测试名称** | AttributeValueTest.BoolValue |
| **测试目的** | 验证布尔类型 AttributeValue |
| **前置条件** | 无 |
| **测试步骤** | 1. 创建 AttributeValue(true) |
| **预期结果** | GetType() 返回 kBool，GetBool() 返回 true |
| **测试类型** | 正向测试 |

### 7.3 IntValue
| 项目 | 内容 |
|------|------|
| **测试名称** | AttributeValueTest.IntValue |
| **测试目的** | 验证 int 类型 AttributeValue |
| **前置条件** | 无 |
| **测试步骤** | 1. 创建 AttributeValue(42) |
| **预期结果** | GetType() 返回 kInt，GetInt() 返回 42 |
| **测试类型** | 正向测试 |

### 7.4 Int64Value
| 项目 | 内容 |
|------|------|
| **测试名称** | AttributeValueTest.Int64Value |
| **测试目的** | 验证 int64 类型 AttributeValue |
| **前置条件** | 无 |
| **测试步骤** | 1. 创建 AttributeValue(12345678901234LL) |
| **预期结果** | GetType() 返回 kInt64，GetInt64() 正确 |
| **测试类型** | 正向测试 |

### 7.5 DoubleValue
| 项目 | 内容 |
|------|------|
| **测试名称** | AttributeValueTest.DoubleValue |
| **测试目的** | 验证 double 类型 AttributeValue |
| **前置条件** | 无 |
| **测试步骤** | 1. 创建 AttributeValue(3.14159) |
| **预期结果** | GetType() 返回 kDouble，GetDouble() 正确 |
| **测试类型** | 正向测试 |

### 7.6 StringValue
| 项目 | 内容 |
|------|------|
| **测试名称** | AttributeValueTest.StringValue |
| **测试目的** | 验证字符串类型 AttributeValue |
| **前置条件** | 无 |
| **测试步骤** | 1. 创建 AttributeValue(std::string("hello")) |
| **预期结果** | GetType() 返回 kString，GetString() 返回 "hello" |
| **测试类型** | 正向测试 |

### 7.7 CStringValue
| 项目 | 内容 |
|------|------|
| **测试名称** | AttributeValueTest.CStringValue |
| **测试目的** | 验证 C 字符串类型 AttributeValue |
| **前置条件** | 无 |
| **测试步骤** | 1. 创建 AttributeValue("world") |
| **预期结果** | GetType() 返回 kString，GetString() 返回 "world" |
| **测试类型** | 正向测试 |

### 7.8 CopyConstructor
| 项目 | 内容 |
|------|------|
| **测试名称** | AttributeValueTest.CopyConstructor |
| **测试目的** | 验证拷贝构造函数 |
| **前置条件** | 已有 AttributeValue |
| **测试步骤** | 1. 创建 val1("test")<br>2. 创建 val2(val1) |
| **预期结果** | val1 == val2 |
| **测试类型** | 正向测试 |

### 7.9 MoveConstructor
| 项目 | 内容 |
|------|------|
| **测试名称** | AttributeValueTest.MoveConstructor |
| **测试目的** | 验证移动构造函数 |
| **前置条件** | 已有 AttributeValue |
| **测试步骤** | 1. 创建 val1("test")<br>2. 创建 val2(std::move(val1)) |
| **预期结果** | val2.GetString() 返回 "test" |
| **测试类型** | 正向测试 |

### 7.10 AssignmentOperators
| 项目 | 内容 |
|------|------|
| **测试名称** | AttributeValueTest.AssignmentOperators |
| **测试目的** | 验证赋值运算符 |
| **前置条件** | 已有 AttributeValue |
| **测试步骤** | 1. 创建 val1(42)<br>2. 创建默认 val2<br>3. 执行 val2 = val1 |
| **预期结果** | val1 == val2 |
| **测试类型** | 正向测试 |

---

## 8. Stopwatch 测试套件 (StopwatchTest)

### 8.1 BasicElapsed
| 项目 | 内容 |
|------|------|
| **测试名称** | StopwatchTest.BasicElapsed |
| **测试目的** | 验证 Stopwatch 计时功能 |
| **前置条件** | Stopwatch 已创建 |
| **测试步骤** | 1. 创建 Stopwatch<br>2. 等待 50ms<br>3. 获取 Elapsed() |
| **预期结果** | Elapsed 毫秒值 >= 40 且 < 200 (容忍误差) |
| **测试类型** | 正向测试 |

### 8.2 Reset
| 项目 | 内容 |
|------|------|
| **测试名称** | StopwatchTest.Reset |
| **测试目的** | 验证 Stopwatch Reset 功能 |
| **前置条件** | Stopwatch 已创建并运行一段时间 |
| **测试步骤** | 1. 创建 Stopwatch<br>2. 等待 50ms<br>3. 调用 Reset()<br>4. 获取 Elapsed() |
| **预期结果** | Reset 后 Elapsed < 50ms |
| **测试类型** | 正向测试 |

---

## 9. TracerProvider 测试套件 (TracerProviderTest)

### 9.1 GetTracer
| 项目 | 内容 |
|------|------|
| **测试名称** | TracerProviderTest.GetTracer |
| **测试目的** | 验证 TracerProvider 能正确创建并返回 Tracer |
| **前置条件** | TracerProviderImpl 已创建 |
| **测试步骤** | 1. 创建 TracerProviderImpl<br>2. 调用 GetTracer("test-service", "1.0.0") |
| **预期结果** | 返回的 Tracer 指针不为空 |
| **测试类型** | 正向测试 |

### 9.2 GetSameTracer
| 项目 | 内容 |
|------|------|
| **测试名称** | TracerProviderTest.GetSameTracer |
| **测试目的** | 验证相同名称版本返回相同 Tracer |
| **前置条件** | TracerProviderImpl 已创建 |
| **测试步骤** | 1. 获取 tracer1("test-service", "1.0.0")<br>2. 获取 tracer2("test-service", "1.0.0") |
| **预期结果** | tracer1 == tracer2 |
| **测试类型** | 正向测试 |

### 9.3 GetDifferentTracers
| 项目 | 内容 |
|------|------|
| **测试名称** | TracerProviderTest.GetDifferentTracers |
| **测试目的** | 验证不同名称返回不同 Tracer |
| **前置条件** | TracerProviderImpl 已创建 |
| **测试步骤** | 1. 获取 tracer1("service-a")<br>2. 获取 tracer2("service-b") |
| **预期结果** | tracer1 != tracer2 |
| **测试类型** | 正向测试 |

### 9.4 Shutdown
| 项目 | 内容 |
|------|------|
| **测试名称** | TracerProviderTest.Shutdown |
| **测试目的** | 验证 Shutdown 功能 |
| **前置条件** | TracerProviderImpl 已创建 |
| **测试步骤** | 1. 调用 Shutdown()<br>2. 再次调用 Shutdown() |
| **预期结果** | 两次调用都返回 true |
| **测试类型** | 正向测试 |

### 9.5 ForceFlush
| 项目 | 内容 |
|------|------|
| **测试名称** | TracerProviderTest.ForceFlush |
| **测试目的** | 验证 ForceFlush 功能 |
| **前置条件** | TracerProviderImpl 已创建 |
| **测试步骤** | 1. 调用 ForceFlush(1000ms) |
| **预期结果** | 返回 true |
| **测试类型** | 正向测试 |

---

## 10. Tracer 测试套件 (TracerTest)

### 10.1 StartSpan
| 项目 | 内容 |
|------|------|
| **测试名称** | TracerTest.StartSpan |
| **测试目的** | 验证 Tracer 能创建 Span |
| **前置条件** | TracerProvider 和 Tracer 已创建 |
| **测试步骤** | 1. 调用 StartSpan("test-span") |
| **预期结果** | Span 不为空，IsRecording() 返回 true |
| **测试类型** | 正向测试 |

### 10.2 StartSpanWithAttributes
| 项目 | 内容 |
|------|------|
| **测试名称** | TracerTest.StartSpanWithAttributes |
| **测试目的** | 验证带属性的 Span 创建 |
| **前置条件** | TracerProvider 和 Tracer 已创建 |
| **测试步骤** | 1. 设置 StartSpanOptions 属性<br>2. 调用 StartSpan |
| **预期结果** | Span 不为空 |
| **测试类型** | 正向测试 |

### 10.3 StartSpanWithKind
| 项目 | 内容 |
|------|------|
| **测试名称** | TracerTest.StartSpanWithKind |
| **测试目的** | 验证带 SpanKind 的 Span 创建 |
| **前置条件** | TracerProvider 和 Tracer 已创建 |
| **测试步骤** | 1. 设置 StartSpanOptions.kind = kServer<br>2. 调用 StartSpan("server-span") |
| **预期结果** | Span 不为空 |
| **测试类型** | 正向测试 |

### 10.4 StartRootSpan
| 项目 | 内容 |
|------|------|
| **测试名称** | TracerTest.StartRootSpan |
| **测试目的** | 验证创建根 Span |
| **前置条件** | TracerProvider 和 Tracer 已创建 |
| **测试步骤** | 1. 设置 StartSpanOptions.root_span = true<br>2. 调用 StartSpan("root-span") |
| **预期结果** | Span 不为空 |
| **测试类型** | 正向测试 |

---

## 11. Span 测试套件 (SpanTest)

### 11.1 SetAttribute
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanTest.SetAttribute |
| **测试目的** | 验证 Span 设置各种类型属性 |
| **前置条件** | Span 已创建 |
| **测试步骤** | 1. 设置字符串、int、double、bool 属性 |
| **预期结果** | 所有属性设置成功 |
| **测试类型** | 正向测试 |

### 11.2 AddEvent
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanTest.AddEvent |
| **测试目的** | 验证 Span 添加事件 |
| **前置条件** | Span 已创建 |
| **测试步骤** | 1. 添加事件 "event1"<br>2. 添加带时间戳的事件<br>3. 添加带属性的事件 |
| **预期结果** | 所有事件添加成功 |
| **测试类型** | 正向测试 |

### 11.3 SetStatus
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanTest.SetStatus |
| **测试目的** | 验证 Span 设置状态 |
| **前置条件** | Span 已创建 |
| **测试步骤** | 1. 设置 StatusCode::kOk<br>2. 设置 StatusCode::kError 带描述 |
| **预期结果** | 状态设置成功 |
| **测试类型** | 正向测试 |

### 11.4 SetName
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanTest.SetName |
| **测试目的** | 验证 Span 重命名 |
| **前置条件** | Span 已创建 |
| **测试步骤** | 1. 调用 SetName("new-name") |
| **预期结果** | 名称修改成功 |
| **测试类型** | 正向测试 |

### 11.5 End
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanTest.End |
| **测试目的** | 验证 Span 结束 |
| **前置条件** | Span 已创建且正在记录 |
| **测试步骤** | 1. 验证 IsRecording() 为 true<br>2. 调用 End()<br>3. 验证 IsRecording() 为 false |
| **预期结果** | End 后 IsRecording() 返回 false |
| **测试类型** | 正向测试 |

### 11.6 EndOnlyOnce
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanTest.EndOnlyOnce |
| **测试目的** | 验证 End() 是幂等的 |
| **前置条件** | Span 已创建 |
| **测试步骤** | 1. 调用 End()<br>2. 再次调用 End() |
| **预期结果** | 多次调用 End() 无副作用 |
| **测试类型** | 正向测试 |

### 11.7 GetContext
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanTest.GetContext |
| **测试目的** | 验证 Span 获取 SpanContext |
| **前置条件** | Span 已创建 |
| **测试步骤** | 1. 调用 GetContext() |
| **预期结果** | SpanContext 有效 |
| **测试类型** | 正向测试 |

### 11.8 RecordException
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanTest.RecordException |
| **测试目的** | 验证 Span 记录异常 |
| **前置条件** | Span 已创建 |
| **测试步骤** | 1. 记录异常带类型和消息<br>2. 记录异常带堆栈跟踪 |
| **预期结果** | 异常记录成功 |
| **测试类型** | 正向测试 |

### 11.9 OperationsAfterEndAreNoOp
| 项目 | 内容 |
|------|------|
| **测试名称** | SpanTest.OperationsAfterEndAreNoOp |
| **测试目的** | 验证 End() 后的操作为无操作 |
| **前置条件** | Span 已创建 |
| **测试步骤** | 1. 调用 End()<br>2. 执行 SetAttribute、AddEvent、SetStatus、SetName |
| **预期结果** | 操作无副作用 |
| **测试类型** | 正向测试 |

---

## 12. Sampler 测试套件 (SamplerTest)

### 12.1 AlwaysOnSampler
| 项目 | 内容 |
|------|------|
| **测试名称** | SamplerTest.AlwaysOnSampler |
| **测试目的** | 验证 AlwaysOnSampler 总是采样 |
| **前置条件** | Sampler 已创建 |
| **测试步骤** | 1. 创建 AlwaysOnSampler<br>2. 调用 ShouldSample |
| **预期结果** | 决策为 kRecordAndSample |
| **测试类型** | 正向测试 |

### 12.2 AlwaysOffSampler
| 项目 | 内容 |
|------|------|
| **测试名称** | SamplerTest.AlwaysOffSampler |
| **测试目的** | 验证 AlwaysOffSampler 总是不采样 |
| **前置条件** | Sampler 已创建 |
| **测试步骤** | 1. 创建 AlwaysOffSampler<br>2. 调用 ShouldSample |
| **预期结果** | 决策为 kDrop |
| **测试类型** | 正向测试 |

### 12.3 TraceIdRatioBasedSampler
| 项目 | 内容 |
|------|------|
| **测试名称** | SamplerTest.TraceIdRatioBasedSampler |
| **测试目的** | 验证基于 TraceID 比例的采样器 |
| **前置条件** | Sampler 已创建 |
| **测试步骤** | 1. 创建 100% 采样器，验证 kRecordAndSample<br>2. 创建 0% 采样器，验证 kDrop |
| **预期结果** | 采样比例正确 |
| **测试类型** | 正向测试 |

---

## 13. Processor 测试套件 (ProcessorTest)

### 13.1 SimpleSpanProcessor
| 项目 | 内容 |
|------|------|
| **测试名称** | ProcessorTest.SimpleSpanProcessor |
| **测试目的** | 验证 SimpleSpanProcessor 功能 |
| **前置条件** | MockSpanProcessor 已创建 |
| **测试步骤** | 1. 创建 TracerProvider 带 processor<br>2. 创建和结束 Span<br>3. Shutdown |
| **预期结果** | Processor 正常工作 |
| **测试类型** | 正向测试 |

### 13.2 BatchSpanProcessor
| 项目 | 内容 |
|------|------|
| **测试名称** | ProcessorTest.BatchSpanProcessor |
| **测试目的** | 验证 BatchSpanProcessor 配置 |
| **前置条件** | BatchSpanProcessorOptions 已设置 |
| **测试步骤** | 1. 设置队列大小和调度延迟 |
| **预期结果** | 配置正确 |
| **测试类型** | 正向测试 |

---

## 14. Trace 集成测试套件 (TraceIntegrationTest)

### 14.1 CreateNestedSpans
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIntegrationTest.CreateNestedSpans |
| **测试目的** | 验证创建嵌套 Span |
| **前置条件** | TracerProvider 和 Tracer 已创建 |
| **测试步骤** | 1. 创建 parent Span<br>2. 创建 child Span，设置属性并结束<br>3. 设置 parent 属性并结束 |
| **预期结果** | 嵌套 Span 正常创建 |
| **测试类型** | 集成测试 |

### 14.2 SpanWithEvents
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIntegrationTest.SpanWithEvents |
| **测试目的** | 验证带事件的 Span |
| **前置条件** | TracerProvider 和 Tracer 已创建 |
| **测试步骤** | 1. 创建 Span<br>2. 添加多个事件<br>3. 设置状态并结束 |
| **预期结果** | Span 和事件正常 |
| **测试类型** | 集成测试 |

### 14.3 SpanWithError
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIntegrationTest.SpanWithError |
| **测试目的** | 验证带错误的 Span |
| **前置条件** | TracerProvider 和 Tracer 已创建 |
| **测试步骤** | 1. 创建 Span<br>2. 模拟异常，记录异常并设置 Error 状态 |
| **预期结果** | 错误正确记录 |
| **测试类型** | 集成测试 |

### 14.4 MultipleSpansInSequence
| 项目 | 内容 |
|------|------|
| **测试名称** | TraceIntegrationTest.MultipleSpansInSequence |
| **测试目的** | 验证顺序创建多个 Span |
| **前置条件** | TracerProvider 和 Tracer 已创建 |
| **测试步骤** | 1. 循环创建 5 个 Span<br>2. ForceFlush 和 Shutdown |
| **预期结果** | 所有 Span 正常 |
| **测试类型** | 集成测试 |

---

## 测试统计
- **测试套件总数**: 14
- **测试用例总数**: 62
- **正向测试**: 58
- **边界测试**: 2
- **集成测试**: 4