# 六语言并行学习路线与阶段映射

[教学方案](./learning-guide.md) · [更新进度](./progress.md) · [仓库说明](https://github.com/Mosslau/lattice/tree/HEAD/languages)

## 怎么读这张路线图

从 S01 开始。每次只选一个问题，依次用 C、C++、Python、Java、Go、Rust 回答。先看预测和实测差在哪里，再换下一个问题。六门语言同一轮都参与，练习可以分几天完成。

- **S01–S20** 是建议的并行学习顺序。**phNN** 是各语言原有目录编号，必须连同语言名使用。**A01–A20** 是后续独立的设计解剖专题。
- 表中编号表示该原阶段的主要验收位置。提前用到某个知识点时只做小实验，记录到对应原目录，不提前勾选整章。空格用「对照」标记，表示该语言做当轮对照题，没有新增整章验收。
- 每个原阶段只归属一个 S。遇到尚未满足的前置条件，可以先补后续章节的必要小节。原项目没有完成时保留“待补”，不因完成共同题而自动通过。
- 下表按学习主题重新编排，原教材顺序及标题不变。点击后面的章节标题可打开仓库默认分支的教材。这里的映射属于学习建议，不代表项目已经完成。

## 1. 六语言阶段矩阵

单元格中的 02 表示该列语言的 ph02。最后一列统计本轮验收的原阶段数，不能用来推算课时。

| 阶段 | C | C++ | Python | Java | Go | Rust | 计 |
|---|---|---|---|---|---|---|---|
| S01 基础语法 | 01 | 01 | 01 | 01 | 01 | 01 | 6 |
| S02 函数与作用域 | 02 | 对照 | 03 | 对照 | 02 | 对照 | 3 |
| S03 基础数据结构 | 03 | 对照 | 02 | 03 | 03 | 03 | 5 |
| S04 内存与生命周期 | 04, 10 | 03, 12, 13, 15 | 对照 | 对照 | 对照 | 02, 08, 10, 18 | 10 |
| S05 复合类型与对象 | 05 | 02 | 04 | 02 | 对照 | 对照 | 4 |
| S06 抽象与多态 | 对照 | 14 | 对照 | 对照 | 04 | 对照 | 2 |
| S07 错误处理 | 对照 | 07 | 对照 | 06 | 对照 | 04, 05, 11 | 5 |
| S08 模块化与包管理 | 对照 | 对照 | 07 | 11 | 05 | 06 | 4 |
| S09 文件与输入输出 | 06 | 对照 | 05, 12 | 07 | 对照 | 对照 | 4 |
| S10 泛型与类型系统 | 对照 | 05 | 对照 | 05 | 14 | 07, 15 | 5 |
| S11 标准库与集合 | 对照 | 04, 21 | 06, 08, 09 | 04 | 07 | 17 | 8 |
| S12 函数式编程 | 对照 | 06 | 17 | 08 | 对照 | 09 | 4 |
| S13 并发编程 | 对照 | 08 | 14 | 09 | 06 | 12 | 5 |
| S14 网络编程 | 对照 | 对照 | 10 | 14, 15 | 09, 11, 18 | 对照 | 6 |
| S15 系统编程与存储 | 08, 12, 13 | 09 | 11 | 13 | 10 | 13, 14, 19 | 10 |
| S16 编译与运行时 | 09 | 11 | 对照 | 10, 20 | 15 | 16 | 6 |
| S17 工程化 | 07, 11, 15 | 10, 16 | 13, 16 | 12, 19 | 08, 12, 20 | 20, 21, 24 | 15 |
| S18 性能优化 | 对照 | 18 | 对照 | 18 | 13, 16 | 22 | 5 |
| S19 跨语言互操作 | 14 | 19, 20 | 对照 | 对照 | 对照 | 23 | 4 |
| S20 综合工程实践 | 16 | 17, 22, 23 | 15, 18 | 16, 17, 21, 22, 23 | 17, 19, 21 | 25 | 15 |
| 合计 | 16 | 23 | 18 | 23 | 21 | 25 | 126 |

## 2. 每轮任务与前置知识

以下任务使用模拟车辆数据。各轮保留输入、预期、实际和复现命令。同一问题可以用不同语言惯用写法解决。

### S01 基础语法

**对照重点**　入口、类型、运算、分支与循环。

**共同任务**　六种实现处理同一批速度读数，核对有效数、越界数和均值。

**顺序提示**　先打通工具链。Rust 只借用字符串，Java 先用静态方法框架。

### S02 函数与作用域

**对照重点**　参数、返回值、作用域与副作用。

**共同任务**　实现单位换算和有效性判断，比较调用前后参数是否改变。

**顺序提示**　提前演示 C++ 引用、Java 值传递、Rust 借用。Go 先识别 error。

### S03 基础数据结构

**对照重点**　数组、字符串、切片、映射。

**共同任务**　按车辆统计样本数，测试空集、重复键及非 ASCII 标识。

**顺序提示**　C 先用固定容量数组，C++ 借用 vector，Java 提前用 Map。

### S04 内存与生命周期

**对照重点**　所有权、引用、对象销毁和 GC。

**共同任务**　画出缓冲区的所有者与释放时机，修复一个悬空引用设计。

**顺序提示**　先补最小类与析构、移动、生命周期标注和简单测试，区分回收内存与关闭文件。

### S05 复合类型与对象

**对照重点**　结构体、类、方法与不变量。

**共同任务**　构造一条遥测记录，拒绝无效值，说明复制和共享时的差别。

**顺序提示**　沿用 S04 的生命周期图，C 用结构体和函数组合。

### S06 抽象与多态

**对照重点**　接口、继承、组合与动态分派。

**共同任务**　替换两种数据输出方式，调用方保持不变。

**顺序提示**　先用单一接口，Rust 预习 trait，C 对照函数指针。

### S07 错误处理

**对照重点**　返回码、异常、枚举与错误传播。

**共同任务**　区分缺字段、格式错和超范围，检验错误后能继续解析下一条。

**顺序提示**　先读单行内存文本，Java 和 Python 的文件异常在 S09 回测。

### S08 模块化与包管理

**对照重点**　可见性、依赖、包与构建。

**共同任务**　把解析器和命令行入口拆开，在干净目录重建并运行。

**顺序提示**　S01 已准备工具链，这里记录依赖版本与最小构建命令。

### S09 文件与输入输出

**对照重点**　文本、二进制、缓冲与资源关闭。

**共同任务**　逐行读写日志，核对坏行号、空文件和最后一行无换行的情况。

**顺序提示**　复用 S07 错误分类，C++ 与 Rust 的系统调用部分留至 S15。

### S10 泛型与类型系统

**对照重点**　约束、类型推断、模板与泛型。

**共同任务**　实现支持两种数值类型的最大值函数，说明非法类型何时被拒绝。

**顺序提示**　C 用类型专用函数对照。Go 高级主题先补所需反射概念。

### S11 标准库与集合

**对照重点**　容器、算法、查找与统计。

**共同任务**　按车辆和时间排序去重，用同一输入核对六份结果。

**顺序提示**　先定义重复键保留策略，Python 再用数据分析库交叉核对。

### S12 函数式编程

**对照重点**　闭包、迭代器、惰性计算。

**共同任务**　先过滤再换算，统计只取前五项时实际消费的记录数。

**顺序提示**　C 用循环和回调作基线，明确哪些实现会提前求值。

### S13 并发编程

**对照重点**　线程、协程、异步、锁与队列。

**共同任务**　用有界队列处理日志，对照串行结果，验证结束信号和阻塞处理。

**顺序提示**　C 预习线程 API，Java 先讲可见性，Rust 先识别 Send 与 Sync。

### S14 网络编程

**对照重点**　请求、响应、超时与接口兼容。

**共同任务**　在本机实现上报与确认，用重复消息验证幂等性。

**顺序提示**　先用内存存储，框架需要持久化时先接最小数据库，C/C++ 可只做客户端。

### S15 系统编程与存储

**对照重点**　进程、系统调用、布局、文件和数据库。

**共同任务**　解析已知字节序的模拟帧，持久化并重读，核对截断帧和重复写入。

**顺序提示**　先定义字节格式和唯一键，托管语言对照数据库事务和文件接口。

### S16 编译与运行时

**对照重点**　编译、链接、字节码、解释器与工具链。

**共同任务**　追踪一条函数调用从源码到执行的路径，附版本和中间产物。

**顺序提示**　区分语言规范与具体实现行为，标注编译选项。

### S17 工程化

**对照重点**　构建、检查、测试、CI 与发布。

**共同任务**　一条命令运行正常及异常用例，故意破坏一条断言并验证能发现失败。

**顺序提示**　整理前期已有测试，补静态分析和构建环境说明。

### S18 性能优化

**对照重点**　基准、剖析、分配与缓存。

**共同任务**　固定机器、样本和输出，记录预热、重复次数、耗时分布及内存变化。

**顺序提示**　先核对正确性，只改变一个变量，保留原始结果。

### S19 跨语言互操作

**对照重点**　ABI、FFI、布局与释放责任。

**共同任务**　用 C 暴露批量统计函数，从另一语言调用，测试空输入、长度和释放约定。

**顺序提示**　先写接口契约，其他语言可提交绑定设计和边界测试，不强制六套完整绑定。

### S20 综合工程实践

**对照重点**　模块协作、数据平台、端侧与发布。

**共同任务**　回放模拟遥测，完成接入、解析、存储、分析和结果核对，提交可复现实验。

**顺序提示**　分批验收专业方向。集成演示不能代替各原阶段专项项目。

### S20 分批验收

1. **车端与接入**。C 生成模拟帧，C++ 做特征计算，Go 接收并去重。核对消息总数和异常数。
2. **存储与分析**。Rust 校验并写入，Python 汇总与建模，Java 编排任务。用固定样本复算结果，记录数据版本。
3. **专业方向**。分别验证嵌入式约束、向量检索、模型评估、消息重试、调度和湖仓任务。按下方各章节的原始要求补齐独立产物。
4. **集成回放**。模拟断开、重放和坏帧，核对最终有效记录与基线一致。提交启动步骤、测试报告、已知限制及各语言的独立验收证据。

## 3. 原教材索引与反向映射

按原目录查找章节。需要回补时，在本语言表内按 ph 编号定位，再回到对应 S 任务。

### C · [原路线](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/c.md)

| 目录 | 原章节 | 主验收 |
|---|---|---|
| ph01 | [基础语法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph01-basic-syntax/01-basic-syntax.md) | S01 基础语法 |
| ph02 | [函数与模块化阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph02-func-module/02-func-module.md) | S02 函数与作用域 |
| ph03 | [数组、字符串、指针阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph03-array-str-ptr/03-array-str-ptr.md) | S03 基础数据结构 |
| ph04 | [内存管理阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph04-memory-mgmt/04-memory-mgmt.md) | S04 内存与生命周期 |
| ph05 | [结构体与数据结构阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph05-struct-datastruct/05-struct-datastruct.md) | S05 复合类型与对象 |
| ph06 | [文件操作阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph06-file-io/06-file-io.md) | S09 文件与输入输出 |
| ph07 | [编译、调试与工程化阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph07-build-debug/07-build-debug.md) | S17 工程化 |
| ph08 | [Linux 系统编程阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph08-linux-sysprog/08-linux-sysprog.md) | S15 系统编程与存储 |
| ph09 | [C 标准、编译器与可移植性阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph09-portability/09-portability.md) | S16 编译与运行时 |
| ph10 | [未定义行为 UB 与常见坑阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph10-ub/10-ub.md) | S04 内存与生命周期 |
| ph11 | [Sanitizer / 静态分析 / 单元测试阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph11-sanitizer-testing/11-sanitizer-testing.md) | S17 工程化 |
| ph12 | [字节序、内存对齐与二进制格式解析阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph12-endian-binary/12-endian-binary.md) | S15 系统编程与存储 |
| ph13 | [mmap、Page Cache 与可靠文件 IO 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph13-mmap-page-cache/13-mmap-page-cache.md) | S15 系统编程与存储 |
| ph14 | [C 与 C++ / Python / Rust 互操作阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph14-ffi-interop/14-ffi-interop.md) | S19 跨语言互操作 |
| ph15 | [高级 C 与代码质量阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph15-code-quality/15-code-quality.md) | S17 工程化 |
| ph16 | [嵌入式、车载与端侧 AI 基础阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/c/ph16-embedded-automotive-ai/16-embedded-automotive-ai.md) | S20 综合工程实践 |


### C++ · [原路线](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/cpp.md)

| 目录 | 原章节 | 主验收 |
|---|---|---|
| ph01 | [C++ 基础语法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph01-basic-syntax/01-basic-syntax.md) | S01 基础语法 |
| ph02 | [面向对象 OOP 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph02-oop/02-oop.md) | S05 复合类型与对象 |
| ph03 | [C++ 内存模型阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph03-memory-model/03-memory-model.md) | S04 内存与生命周期 |
| ph04 | [STL 标准库阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph04-stl/04-stl.md) | S11 标准库与集合 |
| ph05 | [模板与泛型编程、元编程阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph05-templates/05-templates.md) | S10 泛型与类型系统 |
| ph06 | [现代 C++（C++11~C++23）阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph06-modern-cpp/06-modern-cpp.md) | S12 函数式编程 |
| ph07 | [异常、安全与工程规范阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph07-exception-safety/07-exception-safety.md) | S07 错误处理 |
| ph08 | [并发编程阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph08-concurrency/08-concurrency.md) | S13 并发编程 |
| ph09 | [文件、网络与系统编程阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph09-files-network/09-files-network.md) | S15 系统编程与存储 |
| ph10 | [构建、调试与工具链阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph10-build-toolchain/10-build-toolchain.md) | S17 工程化 |
| ph11 | [C++ 标准、编译器与可移植性阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph11-portability/11-portability.md) | S16 编译与运行时 |
| ph12 | [对象生命周期、值类别与所有权深入阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph12-lifetime-value/12-lifetime-value.md) | S04 内存与生命周期 |
| ph13 | [Rule of 0 / 3 / 5 与 RAII 进阶阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph13-rule-of-035-raii/13-rule-of-035-raii.md) | S04 内存与生命周期 |
| ph14 | [const 正确性与接口设计阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph14-const-correctness/14-const-correctness.md) | S06 抽象与多态 |
| ph15 | [未定义行为 UB 与内存安全阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph15-ub-memory-safety/15-ub-memory-safety.md) | S04 内存与生命周期 |
| ph16 | [测试、静态分析与代码规范阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph16-testing-quality/16-testing-quality.md) | S17 工程化 |
| ph17 | [设计模式与架构能力阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph17-design-patterns-architecture/17-design-patterns-architecture.md) | S20 综合工程实践 |
| ph18 | [性能优化与 Profiling 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph18-perf-profiling/18-perf-profiling.md) | S18 性能优化 |
| ph19 | [ABI、动态库与插件机制阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph19-abi-dynamic-libs-plugins/19-abi-dynamic-libs-plugins.md) | S19 跨语言互操作 |
| ph20 | [C++ 与 C / Python / Rust 互操作阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph20-ffi-python-rust/20-ffi-python-rust.md) | S19 跨语言互操作 |
| ph21 | [数据结构与算法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph21-data-structures-algorithms/21-data-structures-algorithms.md) | S11 标准库与集合 |
| ph22 | [嵌入式、车载与端侧 AI 工程阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph22-embedded-automotive-ai/22-embedded-automotive-ai.md) | S20 综合工程实践 |
| ph23 | [向量检索与 AI 推理引擎阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/cpp/ph23-vector-search-ai-inference/23-vector-search-ai-inference.md) | S20 综合工程实践 |


### Python · [原路线](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/python.md)

| 目录 | 原章节 | 主验收 |
|---|---|---|
| ph01 | [Python 基础语法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph01-basic-syntax/01-basic-syntax.md) | S01 基础语法 |
| ph02 | [数据结构阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph02-data-structure/02-data-structure.md) | S03 基础数据结构 |
| ph03 | [函数与模块化阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph03-func-module/03-func-module.md) | S02 函数与作用域 |
| ph04 | [面向对象 OOP 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph04-oop/04-oop.md) | S05 复合类型与对象 |
| ph05 | [文件操作与异常处理阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph05-file-exception/05-file-exception.md) | S09 文件与输入输出 |
| ph06 | [Python 标准库阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph06-stdlib/06-stdlib.md) | S11 标准库与集合 |
| ph07 | [虚拟环境与包管理阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph07-venv-packaging/07-venv-packaging.md) | S08 模块化与包管理 |
| ph08 | [第三方库阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph08-third-party/08-third-party.md) | S11 标准库与集合 |
| ph09 | [数据分析阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph09-data-analysis/09-data-analysis.md) | S11 标准库与集合 |
| ph10 | [Web 后端开发阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph10-web-backend/10-web-backend.md) | S14 网络编程 |
| ph11 | [数据库与缓存阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph11-database/11-database.md) | S15 系统编程与存储 |
| ph12 | [自动化脚本阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph12-automation/12-automation.md) | S09 文件与输入输出 |
| ph13 | [测试与工程质量阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph13-testing-quality/13-testing-quality.md) | S17 工程化 |
| ph14 | [并发、并行与异步阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph14-concurrency-async/14-concurrency-async.md) | S13 并发编程 |
| ph15 | [AI / 机器学习阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph15-ai-ml/15-ai-ml.md) | S20 综合工程实践 |
| ph16 | [部署与 DevOps 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph16-deploy-devops/16-deploy-devops.md) | S17 工程化 |
| ph17 | [高级 Python 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph17-advanced-python/17-advanced-python.md) | S12 函数式编程 |
| ph18 | [数据平台分析 / 自动化方向阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/py/ph18-data-platform-automation/18-data-platform-automation.md) | S20 综合工程实践 |


### Java · [原路线](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/java.md)

| 目录 | 原章节 | 主验收 |
|---|---|---|
| ph01 | [Java 基础语法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph01-basic-syntax/01-basic-syntax.md) | S01 基础语法 |
| ph02 | [面向对象 OOP 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph02-oop/02-oop.md) | S05 复合类型与对象 |
| ph03 | [Java 常用类阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph03-common-classes/03-common-classes.md) | S03 基础数据结构 |
| ph04 | [集合框架阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph04-collections/04-collections.md) | S11 标准库与集合 |
| ph05 | [泛型阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph05-generics/05-generics.md) | S10 泛型与类型系统 |
| ph06 | [异常处理阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph06-exception/06-exception.md) | S07 错误处理 |
| ph07 | [IO 与文件操作阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph07-io-file/07-io-file.md) | S09 文件与输入输出 |
| ph08 | [Lambda 与 Stream 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph08-lambda-stream/08-lambda-stream.md) | S12 函数式编程 |
| ph09 | [多线程与并发阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph09-concurrency/09-concurrency.md) | S13 并发编程 |
| ph10 | [JVM 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph10-jvm/10-jvm.md) | S16 编译与运行时 |
| ph11 | [Maven / Gradle 与工程化阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph11-build-tooling/11-build-tooling.md) | S08 模块化与包管理 |
| ph12 | [单元测试与工程质量阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph12-testing-quality/12-testing-quality.md) | S17 工程化 |
| ph13 | [数据库阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph13-database/13-database.md) | S15 系统编程与存储 |
| ph14 | [Web 后端开发阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph14-web-backend/14-web-backend.md) | S14 网络编程 |
| ph15 | [Spring 全家桶阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph15-spring-family/15-spring-family.md) | S14 网络编程 |
| ph16 | [微服务与分布式阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph16-microservices/16-microservices.md) | S20 综合工程实践 |
| ph17 | [消息队列与搜索阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph17-mq-search/17-mq-search.md) | S20 综合工程实践 |
| ph18 | [缓存与高并发阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph18-cache-concurrency/18-cache-concurrency.md) | S18 性能优化 |
| ph19 | [DevOps 与部署阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph19-devops-deploy/19-devops-deploy.md) | S17 工程化 |
| ph20 | [高级 Java 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph20-advanced-java/20-advanced-java.md) | S16 编译与运行时 |
| ph21 | [数据平台 / 数据中心后端方向 Java 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph21-data-platform/21-data-platform.md) | S20 综合工程实践 |
| ph22 | [AI 平台 / 训练与推理调度方向 Java 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph22-ai-platform/22-ai-platform.md) | S20 综合工程实践 |
| ph23 | [湖仓与数据编排方向 Java 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/java/ph23-lakehouse-orchestration/23-lakehouse-orchestration.md) | S20 综合工程实践 |


### Go · [原路线](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/go.md)

| 目录 | 原章节 | 主验收 |
|---|---|---|
| ph01 | [Go 基础语法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph01-basic-syntax/01-basic-syntax.md) | S01 基础语法 |
| ph02 | [函数与错误处理阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph02-func-error/02-func-error.md) | S02 函数与作用域 |
| ph03 | [Slice、Map、Struct 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph03-slice-map-struct/03-slice-map-struct.md) | S03 基础数据结构 |
| ph04 | [方法与接口阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph04-method-interface/04-method-interface.md) | S06 抽象与多态 |
| ph05 | [包管理与工程结构阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph05-pkg-structure/05-pkg-structure.md) | S08 模块化与包管理 |
| ph06 | [并发编程 Goroutine 与 Channel 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph06-concurrency/06-concurrency.md) | S13 并发编程 |
| ph07 | [标准库阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph07-stdlib/07-stdlib.md) | S11 标准库与集合 |
| ph08 | [测试与工程质量阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph08-testing/08-testing.md) | S17 工程化 |
| ph09 | [Web 后端开发阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph09-web-backend/09-web-backend.md) | S14 网络编程 |
| ph10 | [数据库阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph10-database/10-database.md) | S15 系统编程与存储 |
| ph11 | [微服务与 RPC 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph11-microservice-rpc/11-microservice-rpc.md) | S14 网络编程 |
| ph12 | [云原生与部署阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph12-cloud-native/12-cloud-native.md) | S17 工程化 |
| ph13 | [性能优化阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph13-perf-optimization/13-perf-optimization.md) | S18 性能优化 |
| ph14 | [高级 Go 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph14-advanced-go/14-advanced-go.md) | S10 泛型与类型系统 |
| ph15 | [Go 版本、工具链阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph15-version-toolchain/15-version-toolchain.md) | S16 编译与运行时 |
| ph16 | [PGO 与高级性能优化阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph16-pgo-advanced-perf/16-pgo-advanced-perf.md) | S18 性能优化 |
| ph17 | [架构设计与代码分层阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph17-architecture-layering/17-architecture-layering.md) | S20 综合工程实践 |
| ph18 | [API 设计与兼容性阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph18-api-design-compat/18-api-design-compat.md) | S14 网络编程 |
| ph19 | [消息队列与事件驱动深入阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph19-mq-event-driven/19-mq-event-driven.md) | S20 综合工程实践 |
| ph20 | [配置管理与发布策略阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph20-config-release/20-config-release.md) | S17 工程化 |
| ph21 | [通用数据采集与接入网关方向 Go 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/go/ph21-data-ingest-gateway/21-data-ingest-gateway.md) | S20 综合工程实践 |


### Rust · [原路线](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/rust.md)

| 目录 | 原章节 | 主验收 |
|---|---|---|
| ph01 | [Rust 基础语法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph01-basic-syntax/01-basic-syntax.md) | S01 基础语法 |
| ph02 | [所有权 Ownership 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph02-ownership/02-ownership.md) | S04 内存与生命周期 |
| ph03 | [基础数据结构阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph03-data-structure/03-data-structure.md) | S03 基础数据结构 |
| ph04 | [Option 和 Result 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph04-option-result/04-option-result.md) | S07 错误处理 |
| ph05 | [模式匹配与枚举阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph05-pattern-match/05-pattern-match.md) | S07 错误处理 |
| ph06 | [模块化与 Cargo 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph06-cargo-module/06-cargo-module.md) | S08 模块化与包管理 |
| ph07 | [Trait 与泛型阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph07-trait-generics/07-trait-generics.md) | S10 泛型与类型系统 |
| ph08 | [生命周期 Lifetime 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph08-lifetimes/08-lifetimes.md) | S04 内存与生命周期 |
| ph09 | [集合、迭代器与函数式写法阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph09-collections-iterators/09-collections-iterators.md) | S12 函数式编程 |
| ph10 | [智能指针阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph10-smart-pointers/10-smart-pointers.md) | S04 内存与生命周期 |
| ph11 | [错误处理与工程质量阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph11-error-handling/11-error-handling.md) | S07 错误处理 |
| ph12 | [并发与异步阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph12-concurrency-async/12-concurrency-async.md) | S13 并发编程 |
| ph13 | [文件、网络与系统编程阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph13-file-network-sys/13-file-network-sys.md) | S15 系统编程与存储 |
| ph14 | [Unsafe Rust 与安全抽象阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph14-unsafe-safety-abstraction/14-unsafe-safety-abstraction.md) | S15 系统编程与存储 |
| ph15 | [宏与元编程阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph15-macros-metaprogramming/15-macros-metaprogramming.md) | S10 泛型与类型系统 |
| ph16 | [Rust Edition、工具链与版本管理阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph16-edition-toolchain/16-edition-toolchain.md) | S16 编译与运行时 |
| ph17 | [Crate 生态选择与常用库阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph17-crate-ecosystem/17-crate-ecosystem.md) | S11 标准库与集合 |
| ph18 | [Borrow Checker 调试专项阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph18-borrow-checker-debug/18-borrow-checker-debug.md) | S04 内存与生命周期 |
| ph19 | [内存布局、零拷贝与协议解析阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph19-memory-layout-zero-copy/19-memory-layout-zero-copy.md) | S15 系统编程与存储 |
| ph20 | [测试体系进阶阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph20-testing-advanced/20-testing-advanced.md) | S17 工程化 |
| ph21 | [Clippy、rustfmt、CI 与代码质量阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph21-code-quality-ci/21-code-quality-ci.md) | S17 工程化 |
| ph22 | [性能优化与 Profiling 阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph22-perf-profiling/22-perf-profiling.md) | S18 性能优化 |
| ph23 | [Rust FFI 与跨语言接口设计阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph23-ffi-interop/23-ffi-interop.md) | S19 跨语言互操作 |
| ph24 | [安全、供应链与发布阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph24-supply-chain-release/24-supply-chain-release.md) | S17 工程化 |
| ph25 | [Rust 数据基础设施专项阶段](https://github.com/Mosslau/lattice/blob/HEAD/languages/studies/rs/ph25-data-infrastructure/25-data-infrastructure.md) | S20 综合工程实践 |

## 4. 设计解剖 · 4 门语言与 20 个专题

依次完成 C++、Java、Python、Rust，每次只做一题。先运行原文配套示例，再做表中的改动。C 和 Go 用作对照，不额外计入 20 题。

| 编号 | 语言 | 原文 | 实验问题 |
|---|---|---|---|
| A01 | C++ | [RAII 资源管理](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/cpp/notes/01-raii.md) | 提前返回时资源是否释放？比较析构日志与手动清理 |
| A02 | C++ | [移动语义与右值引用](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/cpp/notes/02-move-semantics.md) | 移动后源对象还能做什么？跟踪构造和析构，区分保证与偶然输出 |
| A03 | C++ | [多范式设计](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/cpp/notes/03-multiparadigm.md) | 同一筛选需求用过程式、面向对象和泛型各改一次，比较改动范围 |
| A04 | C++ | [STL 设计](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/cpp/notes/04-stl-design.md) | 替换容器后哪些算法仍可用？找出迭代器要求 |
| A05 | C++ | [constexpr 编译期计算](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/cpp/notes/05-constexpr.md) | 同一函数分别接受常量和运行时输入，验证何时必须编译期求值 |
| A06 | Java | [垃圾回收与自动内存管理](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/java/notes/01-gc-memory.md) | 对象不再可达与文件关闭有什么差别？用显式关闭日志说明 |
| A07 | Java | [类型系统：装箱与泛型擦除](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/java/notes/02-type-system.md) | 比较装箱和基本类型，再检查泛型编译后的字节码 |
| A08 | Java | [单继承与接口](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/java/notes/03-inheritance-interface.md) | 两个接口提供同名默认方法时如何消除歧义？ |
| A09 | Java | [受检异常](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/java/notes/04-exception-handling.md) | 将文件异常沿调用链传递，比较捕获、声明和包装 |
| A10 | Java | [内存模型与并发原语](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/java/notes/05-memory-model.md) | 用同步原语建立可见性保证，解释一次成功运行为何不足以证明正确 |
| A11 | Python | [动态类型与鸭子类型](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/py/notes/01-dynamic-typing.md) | 让两个无继承关系的对象满足同一调用，再移除一个方法 |
| A12 | Python | [数据模型（魔术方法）](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/py/notes/02-data-model.md) | 实现长度与迭代协议，观察内置函数如何调用对象 |
| A13 | Python | [装饰器与闭包](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/py/notes/03-decorators.md) | 跟踪装饰器创建与函数调用的时间，检查闭包捕获值 |
| A14 | Python | [生成器与迭代器](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/py/notes/04-generators.md) | 比较列表与生成器取前三项的实际求值次数 |
| A15 | Python | [上下文管理器](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/py/notes/05-context-managers.md) | 让代码块主动抛出异常，观察清理与异常传播 |
| A16 | Rust | [所有权与借用](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/rs/notes/01-ownership.md) | 保留同一所有者，比较转移和借用时的编译结果 |
| A17 | Rust | [生命周期](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/rs/notes/02-lifetimes.md) | 尝试返回局部变量的引用，说明生命周期标注为何无法延长存活时间 |
| A18 | Rust | [trait 与泛型](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/rs/notes/03-trait-generics.md) | 用相同接口比较泛型与 trait 对象的调用方式 |
| A19 | Rust | [Option/Result 错误处理](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/rs/notes/04-option-result.md) | 区分无数据和读入失败，追踪问号运算符的传播路径 |
| A20 | Rust | [Send/Sync 并发安全](https://github.com/Mosslau/lattice/blob/HEAD/languages/analysis/rs/notes/05-send-sync.md) | 对照 Rc 和 Arc 的跨线程使用，解释共享可变状态还需要什么 |


## 5. 从解剖到 Tenet

每完成一门语言，选出一个值得吸收的机制和一个暂不采用的机制。完成 A20 后，把四组结论按资源、类型、错误、并发重新排列。对照 [Tenet 现有设计](https://github.com/Mosslau/lattice/tree/HEAD/languages/tenet)，先区分已有能力与改进建议，再选一项写出正例、反例及预期诊断。仅在实现并验证后记录为已实现。
