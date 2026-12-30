# Lattice 全局学习进度

[教学方案](./learning-guide.md) · [路线与教材入口](./roadmap.md)

> 初始空表。尚未进行能力测评。下方的首课是建议起点，已有基础可以通过独立测验确认。Markdown 不会自动更新，完成学习后按文末步骤维护。

## 1. 下次从这里继续

```yaml
period: studies
stage: S01
lesson: L01
topic: 六门语言的设计背景
language: 全部
step: 01 阶段导学
status: 未开始
last_session: null
last_evidence: null
blocker: null
next_action: 比较模拟日志分析和受限设备采集的约束，写下语言选择及理由
```

| 统计项 | 已通过 | 总数 |
|---|---:|---:|
| 统一学习阶段 | 0 | 20 |
| 原教材阶段 | 0 | 126 |
| 设计解剖专题 | 0 | 20 |

**状态约定**　○ 未开始　◐ 进行中　△ 待补或待复测　✓ 已通过。分数和日期中的「—」表示尚无记录。复测时保留旧结果。

## 2. 六语言对照进度

每个语言格表示本轮共同题及该语言应交内容的完成情况。即使本轮没有新章节，也须完成对照题。最后一列单独记录统一阶段验收。

| 阶段 | C | C++ | Python | Java | Go | Rust | 总分 | 验收 |
|---|---|---|---|---|---|---|---|---|
| S01 基础语法 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S02 函数与作用域 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S03 基础数据结构 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S04 内存与生命周期 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S05 复合类型与对象 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S06 抽象与多态 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S07 错误处理 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S08 模块化与包管理 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S09 文件与输入输出 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S10 泛型与类型系统 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S11 标准库与集合 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S12 函数式编程 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S13 并发编程 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S14 网络编程 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S15 系统编程与存储 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S16 编译与运行时 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S17 工程化 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S18 性能优化 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S19 跨语言互操作 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |
| S20 综合工程实践 | ○ | ○ | ○ | ○ | ○ | ○ | — | ○ |

## 3. S01 逐课进度

L01 先完成共同讨论，再按语言逐个补充理由。S02 起可复制表头，按实际课题增行，保留已经完成的历史。

| 课次 | 验收证据 | C | C++ | Python | Java | Go | Rust |
|---|---|---|---|---|---|---|---|
| L01 六门语言的设计背景 | 选出一种适合分析日志的语言和一种适合受限设备的语言，说明验证依据 | ○ | ○ | ○ | ○ | ○ | ○ |
| L02 开发环境与工具链 | 记录六套环境版本及最小运行命令 | ○ | ○ | ○ | ○ | ○ | ○ |
| L03 Hello World | 六份程序输出相同文本 | ○ | ○ | ○ | ○ | ○ | ○ |
| L04 程序入口与执行过程 | 解释从源文件到输出的路径和退出状态 | ○ | ○ | ○ | ○ | ○ | ○ |
| L05 变量与常量 | 尝试重新赋值并记录限制出现的位置 | ○ | ○ | ○ | ○ | ○ | ○ |
| L06 基本数据类型 | 给车速、电压、启动状态选择类型并说明理由 | ○ | ○ | ○ | ○ | ○ | ○ |
| L07 整数与浮点数 | 比较 5 除以 2 的结果，解释取整和精度 | ○ | ○ | ○ | ○ | ○ | ○ |
| L08 类型转换与推断 | 预测混合类型运算结果，区分静态推断和动态绑定 | ○ | ○ | ○ | ○ | ○ | ○ |
| L09 运算符 | 用括号与短路求值验证预测 | ○ | ○ | ○ | ○ | ○ | ○ |
| L10 条件控制 | 验证速度边界 -1、0、240、241 | ○ | ○ | ○ | ○ | ○ | ○ |
| L11 循环控制 | 单次遍历完成累计，不重复计数 | ○ | ○ | ○ | ○ | ○ | ○ |
| L12 标准输入输出 | 读入单个整数，区分合法与非法输入 | ○ | ○ | ○ | ○ | ○ | ○ |
| L13 综合练习 | 按各语言原练习要求独立作答，再核对参考实现 | ○ | ○ | ○ | ○ | ○ | ○ |
| L14 阶段项目 | 完成共同统计题与六个原阶段项目的验收 | ○ | ○ | ○ | ○ | ○ | ○ |
| L15 阶段考试与复盘 | 完成陌生变式、跨语言复述和错题复测 | ○ | ○ | ○ | ○ | ○ | ○ |

## 4. 原教材验收清单

一项对应一个原目录。将方框改为 [x] 表示本章原练习、项目和验收要求均已满足，有证据可查。按 S 分组，原题链接见路线图第 3 节。

### S01 基础语法

- [ ] [C ph01 · 基础语法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph01-basic-syntax/01-basic-syntax.md)
- [ ] [C++ ph01 · C++ 基础语法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph01-basic-syntax/01-basic-syntax.md)
- [ ] [Python ph01 · Python 基础语法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph01-basic-syntax/01-basic-syntax.md)
- [ ] [Java ph01 · Java 基础语法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph01-basic-syntax/01-basic-syntax.md)
- [ ] [Go ph01 · Go 基础语法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph01-basic-syntax/01-basic-syntax.md)
- [ ] [Rust ph01 · Rust 基础语法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph01-basic-syntax/01-basic-syntax.md)

### S02 函数与作用域

- [ ] [C ph02 · 函数与模块化阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph02-func-module/02-func-module.md)
- [ ] [Python ph03 · 函数与模块化阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph03-func-module/03-func-module.md)
- [ ] [Go ph02 · 函数与错误处理阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph02-func-error/02-func-error.md)

### S03 基础数据结构

- [ ] [C ph03 · 数组、字符串、指针阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph03-array-str-ptr/03-array-str-ptr.md)
- [ ] [Python ph02 · 数据结构阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph02-data-structure/02-data-structure.md)
- [ ] [Java ph03 · Java 常用类阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph03-common-classes/03-common-classes.md)
- [ ] [Go ph03 · Slice、Map、Struct 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph03-slice-map-struct/03-slice-map-struct.md)
- [ ] [Rust ph03 · 基础数据结构阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph03-data-structure/03-data-structure.md)

### S04 内存与生命周期

- [ ] [C ph04 · 内存管理阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph04-memory-mgmt/04-memory-mgmt.md)
- [ ] [C ph10 · 未定义行为 UB 与常见坑阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph10-ub/10-ub.md)
- [ ] [C++ ph03 · C++ 内存模型阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph03-memory-model/03-memory-model.md)
- [ ] [C++ ph12 · 对象生命周期、值类别与所有权深入阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph12-lifetime-value/12-lifetime-value.md)
- [ ] [C++ ph13 · Rule of 0 / 3 / 5 与 RAII 进阶阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph13-rule-of-035-raii/13-rule-of-035-raii.md)
- [ ] [C++ ph15 · 未定义行为 UB 与内存安全阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph15-ub-memory-safety/15-ub-memory-safety.md)
- [ ] [Rust ph02 · 所有权 Ownership 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph02-ownership/02-ownership.md)
- [ ] [Rust ph08 · 生命周期 Lifetime 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph08-lifetimes/08-lifetimes.md)
- [ ] [Rust ph10 · 智能指针阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph10-smart-pointers/10-smart-pointers.md)
- [ ] [Rust ph18 · Borrow Checker 调试专项阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph18-borrow-checker-debug/18-borrow-checker-debug.md)

### S05 复合类型与对象

- [ ] [C ph05 · 结构体与数据结构阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph05-struct-datastruct/05-struct-datastruct.md)
- [ ] [C++ ph02 · 面向对象 OOP 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph02-oop/02-oop.md)
- [ ] [Python ph04 · 面向对象 OOP 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph04-oop/04-oop.md)
- [ ] [Java ph02 · 面向对象 OOP 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph02-oop/02-oop.md)

### S06 抽象与多态

- [ ] [C++ ph14 · const 正确性与接口设计阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph14-const-correctness/14-const-correctness.md)
- [ ] [Go ph04 · 方法与接口阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph04-method-interface/04-method-interface.md)

### S07 错误处理

- [ ] [C++ ph07 · 异常、安全与工程规范阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph07-exception-safety/07-exception-safety.md)
- [ ] [Java ph06 · 异常处理阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph06-exception/06-exception.md)
- [ ] [Rust ph04 · Option 和 Result 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph04-option-result/04-option-result.md)
- [ ] [Rust ph05 · 模式匹配与枚举阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph05-pattern-match/05-pattern-match.md)
- [ ] [Rust ph11 · 错误处理与工程质量阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph11-error-handling/11-error-handling.md)

### S08 模块化与包管理

- [ ] [Python ph07 · 虚拟环境与包管理阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph07-venv-packaging/07-venv-packaging.md)
- [ ] [Java ph11 · Maven / Gradle 与工程化阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph11-build-tooling/11-build-tooling.md)
- [ ] [Go ph05 · 包管理与工程结构阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph05-pkg-structure/05-pkg-structure.md)
- [ ] [Rust ph06 · 模块化与 Cargo 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph06-cargo-module/06-cargo-module.md)

### S09 文件与输入输出

- [ ] [C ph06 · 文件操作阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph06-file-io/06-file-io.md)
- [ ] [Python ph05 · 文件操作与异常处理阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph05-file-exception/05-file-exception.md)
- [ ] [Python ph12 · 自动化脚本阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph12-automation/12-automation.md)
- [ ] [Java ph07 · IO 与文件操作阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph07-io-file/07-io-file.md)

### S10 泛型与类型系统

- [ ] [C++ ph05 · 模板与泛型编程、元编程阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph05-templates/05-templates.md)
- [ ] [Java ph05 · 泛型阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph05-generics/05-generics.md)
- [ ] [Go ph14 · 高级 Go 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph14-advanced-go/14-advanced-go.md)
- [ ] [Rust ph07 · Trait 与泛型阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph07-trait-generics/07-trait-generics.md)
- [ ] [Rust ph15 · 宏与元编程阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph15-macros-metaprogramming/15-macros-metaprogramming.md)

### S11 标准库与集合

- [ ] [C++ ph04 · STL 标准库阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph04-stl/04-stl.md)
- [ ] [C++ ph21 · 数据结构与算法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph21-data-structures-algorithms/21-data-structures-algorithms.md)
- [ ] [Python ph06 · Python 标准库阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph06-stdlib/06-stdlib.md)
- [ ] [Python ph08 · 第三方库阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph08-third-party/08-third-party.md)
- [ ] [Python ph09 · 数据分析阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph09-data-analysis/09-data-analysis.md)
- [ ] [Java ph04 · 集合框架阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph04-collections/04-collections.md)
- [ ] [Go ph07 · 标准库阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph07-stdlib/07-stdlib.md)
- [ ] [Rust ph17 · Crate 生态选择与常用库阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph17-crate-ecosystem/17-crate-ecosystem.md)

### S12 函数式编程

- [ ] [C++ ph06 · 现代 C++（C++11~C++23）阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph06-modern-cpp/06-modern-cpp.md)
- [ ] [Python ph17 · 高级 Python 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph17-advanced-python/17-advanced-python.md)
- [ ] [Java ph08 · Lambda 与 Stream 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph08-lambda-stream/08-lambda-stream.md)
- [ ] [Rust ph09 · 集合、迭代器与函数式写法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph09-collections-iterators/09-collections-iterators.md)

### S13 并发编程

- [ ] [C++ ph08 · 并发编程阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph08-concurrency/08-concurrency.md)
- [ ] [Python ph14 · 并发、并行与异步阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph14-concurrency-async/14-concurrency-async.md)
- [ ] [Java ph09 · 多线程与并发阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph09-concurrency/09-concurrency.md)
- [ ] [Go ph06 · 并发编程 Goroutine 与 Channel 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph06-concurrency/06-concurrency.md)
- [ ] [Rust ph12 · 并发与异步阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph12-concurrency-async/12-concurrency-async.md)

### S14 网络编程

- [ ] [Python ph10 · Web 后端开发阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph10-web-backend/10-web-backend.md)
- [ ] [Java ph14 · Web 后端开发阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph14-web-backend/14-web-backend.md)
- [ ] [Java ph15 · Spring 全家桶阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph15-spring-family/15-spring-family.md)
- [ ] [Go ph09 · Web 后端开发阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph09-web-backend/09-web-backend.md)
- [ ] [Go ph11 · 微服务与 RPC 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph11-microservice-rpc/11-microservice-rpc.md)
- [ ] [Go ph18 · API 设计与兼容性阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph18-api-design-compat/18-api-design-compat.md)

### S15 系统编程与存储

- [ ] [C ph08 · Linux 系统编程阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph08-linux-sysprog/08-linux-sysprog.md)
- [ ] [C ph12 · 字节序、内存对齐与二进制格式解析阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph12-endian-binary/12-endian-binary.md)
- [ ] [C ph13 · mmap、Page Cache 与可靠文件 IO 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph13-mmap-page-cache/13-mmap-page-cache.md)
- [ ] [C++ ph09 · 文件、网络与系统编程阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph09-files-network/09-files-network.md)
- [ ] [Python ph11 · 数据库与缓存阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph11-database/11-database.md)
- [ ] [Java ph13 · 数据库阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph13-database/13-database.md)
- [ ] [Go ph10 · 数据库阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph10-database/10-database.md)
- [ ] [Rust ph13 · 文件、网络与系统编程阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph13-file-network-sys/13-file-network-sys.md)
- [ ] [Rust ph14 · Unsafe Rust 与安全抽象阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph14-unsafe-safety-abstraction/14-unsafe-safety-abstraction.md)
- [ ] [Rust ph19 · 内存布局、零拷贝与协议解析阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph19-memory-layout-zero-copy/19-memory-layout-zero-copy.md)

### S16 编译与运行时

- [ ] [C ph09 · C 标准、编译器与可移植性阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph09-portability/09-portability.md)
- [ ] [C++ ph11 · C++ 标准、编译器与可移植性阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph11-portability/11-portability.md)
- [ ] [Java ph10 · JVM 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph10-jvm/10-jvm.md)
- [ ] [Java ph20 · 高级 Java 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph20-advanced-java/20-advanced-java.md)
- [ ] [Go ph15 · Go 版本、工具链阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph15-version-toolchain/15-version-toolchain.md)
- [ ] [Rust ph16 · Rust Edition、工具链与版本管理阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph16-edition-toolchain/16-edition-toolchain.md)

### S17 工程化

- [ ] [C ph07 · 编译、调试与工程化阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph07-build-debug/07-build-debug.md)
- [ ] [C ph11 · Sanitizer / 静态分析 / 单元测试阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph11-sanitizer-testing/11-sanitizer-testing.md)
- [ ] [C ph15 · 高级 C 与代码质量阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph15-code-quality/15-code-quality.md)
- [ ] [C++ ph10 · 构建、调试与工具链阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph10-build-toolchain/10-build-toolchain.md)
- [ ] [C++ ph16 · 测试、静态分析与代码规范阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph16-testing-quality/16-testing-quality.md)
- [ ] [Python ph13 · 测试与工程质量阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph13-testing-quality/13-testing-quality.md)
- [ ] [Python ph16 · 部署与 DevOps 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph16-deploy-devops/16-deploy-devops.md)
- [ ] [Java ph12 · 单元测试与工程质量阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph12-testing-quality/12-testing-quality.md)
- [ ] [Java ph19 · DevOps 与部署阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph19-devops-deploy/19-devops-deploy.md)
- [ ] [Go ph08 · 测试与工程质量阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph08-testing/08-testing.md)
- [ ] [Go ph12 · 云原生与部署阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph12-cloud-native/12-cloud-native.md)
- [ ] [Go ph20 · 配置管理与发布策略阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph20-config-release/20-config-release.md)
- [ ] [Rust ph20 · 测试体系进阶阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph20-testing-advanced/20-testing-advanced.md)
- [ ] [Rust ph21 · Clippy、rustfmt、CI 与代码质量阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph21-code-quality-ci/21-code-quality-ci.md)
- [ ] [Rust ph24 · 安全、供应链与发布阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph24-supply-chain-release/24-supply-chain-release.md)

### S18 性能优化

- [ ] [C++ ph18 · 性能优化与 Profiling 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph18-perf-profiling/18-perf-profiling.md)
- [ ] [Java ph18 · 缓存与高并发阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph18-cache-concurrency/18-cache-concurrency.md)
- [ ] [Go ph13 · 性能优化阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph13-perf-optimization/13-perf-optimization.md)
- [ ] [Go ph16 · PGO 与高级性能优化阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph16-pgo-advanced-perf/16-pgo-advanced-perf.md)
- [ ] [Rust ph22 · 性能优化与 Profiling 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph22-perf-profiling/22-perf-profiling.md)

### S19 跨语言互操作

- [ ] [C ph14 · C 与 C++ / Python / Rust 互操作阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph14-ffi-interop/14-ffi-interop.md)
- [ ] [C++ ph19 · ABI、动态库与插件机制阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph19-abi-dynamic-libs-plugins/19-abi-dynamic-libs-plugins.md)
- [ ] [C++ ph20 · C++ 与 C / Python / Rust 互操作阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph20-ffi-python-rust/20-ffi-python-rust.md)
- [ ] [Rust ph23 · Rust FFI 与跨语言接口设计阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph23-ffi-interop/23-ffi-interop.md)

### S20 综合工程实践

- [ ] [C ph16 · 嵌入式、车载与端侧 AI 基础阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph16-embedded-automotive-ai/16-embedded-automotive-ai.md)
- [ ] [C++ ph17 · 设计模式与架构能力阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph17-design-patterns-architecture/17-design-patterns-architecture.md)
- [ ] [C++ ph22 · 嵌入式、车载与端侧 AI 工程阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph22-embedded-automotive-ai/22-embedded-automotive-ai.md)
- [ ] [C++ ph23 · 向量检索与 AI 推理引擎阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph23-vector-search-ai-inference/23-vector-search-ai-inference.md)
- [ ] [Python ph15 · AI / 机器学习阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph15-ai-ml/15-ai-ml.md)
- [ ] [Python ph18 · 数据平台分析 / 自动化方向阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph18-data-platform-automation/18-data-platform-automation.md)
- [ ] [Java ph16 · 微服务与分布式阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph16-microservices/16-microservices.md)
- [ ] [Java ph17 · 消息队列与搜索阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph17-mq-search/17-mq-search.md)
- [ ] [Java ph21 · 数据平台 / 数据中心后端方向 Java 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph21-data-platform/21-data-platform.md)
- [ ] [Java ph22 · AI 平台 / 训练与推理调度方向 Java 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph22-ai-platform/22-ai-platform.md)
- [ ] [Java ph23 · 湖仓与数据编排方向 Java 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph23-lakehouse-orchestration/23-lakehouse-orchestration.md)
- [ ] [Go ph17 · 架构设计与代码分层阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph17-architecture-layering/17-architecture-layering.md)
- [ ] [Go ph19 · 消息队列与事件驱动深入阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph19-mq-event-driven/19-mq-event-driven.md)
- [ ] [Go ph21 · 通用数据采集与接入网关方向 Go 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph21-data-ingest-gateway/21-data-ingest-gateway.md)
- [ ] [Rust ph25 · Rust 数据基础设施专项阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph25-data-infrastructure/25-data-infrastructure.md)

## 5. 设计解剖进度

每题保留一次可复现实验和一条 Tenet 取舍。结论可以是采用、调整、放弃或待验证。

| 编号 | 语言 | 专题 | 状态 | 实验记录 | Tenet 取舍 | 复测日期 |
|---|---|---|---|---|---|---|
| A01 | C++ | [RAII 资源管理](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/cpp/notes/01-raii.md) | ○ | — | — | — |
| A02 | C++ | [移动语义与右值引用](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/cpp/notes/02-move-semantics.md) | ○ | — | — | — |
| A03 | C++ | [多范式设计](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/cpp/notes/03-multiparadigm.md) | ○ | — | — | — |
| A04 | C++ | [STL 设计](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/cpp/notes/04-stl-design.md) | ○ | — | — | — |
| A05 | C++ | [constexpr 编译期计算](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/cpp/notes/05-constexpr.md) | ○ | — | — | — |
| A06 | Java | [垃圾回收与自动内存管理](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/java/notes/01-gc-memory.md) | ○ | — | — | — |
| A07 | Java | [类型系统：装箱与泛型擦除](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/java/notes/02-type-system.md) | ○ | — | — | — |
| A08 | Java | [单继承与接口](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/java/notes/03-inheritance-interface.md) | ○ | — | — | — |
| A09 | Java | [受检异常](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/java/notes/04-exception-handling.md) | ○ | — | — | — |
| A10 | Java | [内存模型与并发原语](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/java/notes/05-memory-model.md) | ○ | — | — | — |
| A11 | Python | [动态类型与鸭子类型](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/py/notes/01-dynamic-typing.md) | ○ | — | — | — |
| A12 | Python | [数据模型（魔术方法）](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/py/notes/02-data-model.md) | ○ | — | — | — |
| A13 | Python | [装饰器与闭包](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/py/notes/03-decorators.md) | ○ | — | — | — |
| A14 | Python | [生成器与迭代器](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/py/notes/04-generators.md) | ○ | — | — | — |
| A15 | Python | [上下文管理器](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/py/notes/05-context-managers.md) | ○ | — | — | — |
| A16 | Rust | [所有权与借用](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/rs/notes/01-ownership.md) | ○ | — | — | — |
| A17 | Rust | [生命周期](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/rs/notes/02-lifetimes.md) | ○ | — | — | — |
| A18 | Rust | [trait 与泛型](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/rs/notes/03-trait-generics.md) | ○ | — | — | — |
| A19 | Rust | [Option/Result 错误处理](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/rs/notes/04-option-result.md) | ○ | — | — | — |
| A20 | Rust | [Send/Sync 并发安全](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/rs/notes/05-send-sync.md) | ○ | — | — | — |

## 6. 会话与复习记录

每次追加一行。证据可写代码路径、提交号、测试结果或对应笔记标题。没有证据时保持进行中。

| 日期 | 阶段 / 课次 | 语言与原章节 | 完成内容与证据 | 问题编号 | 下次动作 |
|---|---|---|---|---|---|
| — | — | — | — | — | — |


| 问题编号 | 首次日期 | 复测题 | 计划复测 | 实际结果 | 状态 |
|---|---|---|---|---|---|
| — | — | — | — | — | ○ |

## 7. 每次结束时

1. 更新本次涉及的语言格与课次，给未解决的问题分配编号，例如 S01-C-001。
2. 在原阶段目录补充笔记和错题。通过原验收才勾选第 4 节。共同主题与原章节分开记录。
3. 阶段验收时将六语言结果、总分和补考结论写入第 2 节。第 1 节三个计数分别取自第 2 节验收列、第 4 节已勾选项和第 5 节通过项。
4. 追加会话记录，将顶部定位信息改成下一次要做的具体动作。切换对话时先读取最新版本。
