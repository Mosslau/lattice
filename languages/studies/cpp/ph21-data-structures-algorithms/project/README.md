# ph21 阶段项目：SkipList 有序内存 KV 结构

对应 roadmap §21「推荐项目」之一，**落地选择 SkipList 有序内存 KV 结构**：roadmap §21 推荐了四个项目——LRU 缓存库（已由 examples/ex03 + 练习 1 覆盖）、Bloom Filter（结构认知见主文档 3.2/5 节，后续检索/过滤场景练手）、HNSW toy implementation（属 [ph23 向量检索与 AI 推理引擎阶段](../../ph23-vector-search-ai-inference/23-vector-search-ai-inference.md)）、SkipList 有序索引（本 project）。**边界声明：本项目交付的是「内存有序结构」——把 Skip List 写成 RAII 的组件并证明它正确；不涉及持久化、归并与日志（那属后续数据基础设施方向，不在本 C++ 路线阶段内）**——结构的接口（put/get/erase + 有序扫描）为后续固定容器/环形缓冲与检索结构训练提供范式。

## 需求

手写一个无 STL 等价物的有序键值结构：**Skip List**（William Pugh 1990 的概率平衡有序结构），包装成 MemTable 语义的内存 KV 存储，并用「与 std::map 随机对拍 + 内部不变量校验」证明正确性。为什么选它而不选 `std::map`（红黑树）：MemTable 在生产存储引擎里选 Skip List 是因为它**层结构对并发友好**（可做无锁并发改造，RocksDB/LevelDB 的 MemTable 即 skip-list）且写路径简单——ph21 先把单线程正确版本做扎实，ph22 的并发层才有地基可加。

## 功能清单

- [x] `skip_list.h`：模板 `skip_list_map<K, V, Compare>`——`put`（存在则更新返回 false）/`erase`/`find_value`（返回非拥有指针，erase 前有效）/`contains`/`size`/`lower_bound` + `begin()/end()` 有序扫描迭代器
- [x] **RAII 内存模型**：level-0 真链由 `unique_ptr` 持有（插入/删除/析构全自动回收，无裸 new/delete，R.11）；level≥1 的 skip 指针是 raw 非拥有快捷指针；拷贝禁用、移动默认（C.21 注释说明）
- [x] **概率平衡**：p=1/2 逐层提升、16 层上限；期望 O(log n)；内部随机种子可注入（确定性测试的前提）
- [x] **复杂度与边界标注**：头文件注释写明各操作期望复杂度；`check_invariants()` 校验全部内部不变量（严格升序、层间子序列一致、fwd[0]==next、计数==size）
- [x] `memtable_demo.cpp` 驱动三层验证：① MemTable 基础语义 + 边界（空表扫描、lower_bound 越界、erase 不存在、put 更新）；② **4000 次随机操作与 std::map 逐点对拍**（插入/删除/查询结果一致 + 定期全量有序扫描一致 + 不变量全绿）；③ flush 读面演示（升序读出 = SSTable 有序输入，ph22 预告兑现）

## 验收标准

- [ ] `make clean && make test` 退出码 0，输出含 `[1] memtable basic semantics passed`、`[2] random replay vs std::map: 4000 ops, all checkpoints passed`、`[3] flush-read shape`、末行 `ph21-project-memtable OK`（已验证）
- [ ] Apple clang 21.0.0 与 Homebrew clang 21.1.8 双编译器 `-std=c++20 -Wall -Wextra` 零警告、断言全绿（`make cross`，已验证）
- [ ] 能口头说清：Skip List 为什么是「概率平衡」、p=1/2 时期望高度 2、`find_value` 返回的指针为什么在 erase 前有效（节点不搬家）、`unique_ptr` 链如何让析构/删除自动回收、为什么拷贝要禁用
- [ ] 能画出项目与 ph22 的接缝：本项目的固定容量/有序迭代/边界测试思想会迁移到固定容器、SPSC 环形缓冲与滑窗特征（[ph22 嵌入式、车载与端侧 AI 工程阶段](../../ph22-embedded-automotive-ai/22-embedded-automotive-ai.md)）

## 扩展方向（与 ph22/ph23 的关系）

- **持久化扩展**：给结构加 append-only 日志与重放（崩溃恢复）——属后续数据基础设施方向，不在本 C++ 路线阶段内
- **不可变快照**：把有序扫描结果按固定 block 写入不可变文件——本项目 `begin()/end()` 迭代器就是写入循环的骨架
- **Bloom Filter**：给点查加「可能不存在」过滤——用位数组 + 两个哈希
- **并发改造**：单节点锁 vs 无锁 skip-list——本项目把单线程正确性做扎实后再加锁，ph22 的 SPSC 队列可作对照
- **arena/内存池化**：练习 4 的固定块池 + `std::pmr`（或自定义分配器）把节点分配摊平成 slab——端侧固定内存预算的常用手法
- **对比 std::map 的实测**：用 `std::chrono` 对相同操作集计时（Per.6：先测再说），体验「红黑树 vs skip-list 常数因子」——属于 ph18 性能优化思路在本结构的应用
- 若选做另三个 roadmap §21 推荐项目：LRU 缓存库 = examples/ex03 + 练习 1 的收口形态；Bloom Filter 作为过滤结构练习；HNSW toy implementation 正式归 [ph23 向量检索与 AI 推理引擎阶段](../../ph23-vector-search-ai-inference/23-vector-search-ai-inference.md)

## 验证环境与状态

- 实测环境：macOS arm64，Apple clang 21.0.0（`/usr/bin/clang++`）+ Homebrew clang 21.1.8（`/opt/homebrew/opt/llvm/bin/clang++`），libc++，make 3.81+
- 构建：`make`（等价单行：`clang++ -std=c++20 -Wall -Wextra -I. memtable_demo.cpp -o /tmp/ph21-project-memtable`）
- 测试：`make clean && make test`（验收入口）；交叉核对：`make cross`；清理：`make clean`（产物一律在 /tmp，仓库不落二进制）
- 验证状态：**已验证**（`make clean && make test` 与 `make cross` 均退出码 0：双编译器编译零警告、MemTable 语义与边界断言全绿、4000 次随机操作与 std::map 逐点对拍一致、内部不变量全绿）
