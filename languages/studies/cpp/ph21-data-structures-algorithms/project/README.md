# ph21 阶段项目：SkipList 有序信号索引

对应 roadmap §21「推荐项目」之一，**落地选择 SkipList 有序内存索引**（面向车载信号时间线按时间点查询）。roadmap §21 推荐了四个项目——LRU 缓存库（examples/ex03 + 练习 1）、Bloom Filter（后续检索/过滤场景练手）、HNSW toy implementation（属 [ph23 向量检索与 AI 推理引擎阶段](../../ph23-vector-search-ai-inference/23-vector-search-ai-inference.md)）、SkipList 有序索引（本 project）。**边界声明：本项目交付的是「内存有序结构」——把 Skip List 写成 RAII 的组件并证明它正确；不涉及持久化、归并与日志**。

## 需求

手写一个无 STL 等价物的有序键值结构：**Skip List**（William Pugh 1990 的概率平衡有序结构），用于按时间键组织信号样本（`t=10 -> speed=32.4`），并用「与 std::map 随机对拍 + 内部不变量校验」证明正确性。为什么选它而不选 `std::map`（红黑树）：Skip List 的层结构对并发改造更友好（可做无锁化），写路径简单——ph21 先把单线程正确版本做扎实，ph22 的无锁 SPSC 队列提供并发对照。

## 功能清单

- [x] `skip_list.h`：模板 `skip_list_map<K, V, Compare>`——`put`（存在则更新返回 false）/`erase`/`find_value`（返回非拥有指针，erase 前有效）/`contains`/`size`/`lower_bound` + `begin()/end()` 有序扫描迭代器
- [x] **RAII 内存模型**：level-0 真链由 `unique_ptr` 持有（插入/删除/析构自动回收，无裸 new/delete）；level≥1 的 skip 指针是 raw 非拥有快捷指针；拷贝禁用、移动默认
- [x] **概率平衡**：p=1/2 逐层提升、16 层上限；期望 O(log n)；内部随机种子可注入（确定性测试前提）
- [x] `signal_index_demo.cpp` 驱动三层验证：① 有序信号索引语义 + 边界（空表扫描、lower_bound 越界、erase 不存在、put 更新）；② 4000 次随机操作与 std::map 逐点对拍；③ 有序读出演示（按时间升序供滑窗/告警消费）

## 验收标准

- [x] `make clean && make test` 退出码 0，输出 `[1] signal index basic semantics`、`[2] random replay vs std::map: 4000 ops, all checkpoints passed`、`[3] ordered-read shape`、末行 `ph21-project-signal-index OK`（Apple clang 实测）
- [x] `-std=c++20 -Wall -Wextra` 编译零警告、断言全绿
- [ ] 能口头说清：Skip List 为什么是「概率平衡」、p=1/2 时期望高度 2、`find_value` 返回的指针为什么在 erase 前有效（节点不搬家）、`unique_ptr` 链如何让析构/删除自动回收、为什么拷贝要禁用
- [x] 能说明项目与 ph22 的接缝：有序迭代/边界测试思想迁移到固定容量容器、SPSC 环形缓冲与滑窗特征（[ph22 嵌入式、车载与端侧 AI 工程阶段](../../ph22-embedded-automotive-ai/22-embedded-automotive-ai.md)）

## 扩展方向

- **并发改造**：单节点锁 vs 无锁 skip-list——单线程正确性做扎实后再加锁，ph22 的 SPSC 队列可作对照
- **arena/内存池化**：练习 4 的固定块池 + `std::pmr`（或自定义分配器）把节点分配摊平成 slab——端侧固定内存预算的常用手法
- **对比 std::map 的实测**：用 `std::chrono` 对相同操作集计时（先测量后优化）——ph18 性能优化思路在本结构的应用
- 另三个 roadmap §21 推荐项目：LRU 缓存库 = examples/ex03 + 练习 1；Bloom Filter 作为过滤结构练习；HNSW toy implementation 归 [ph23 向量检索与 AI 推理引擎阶段](../../ph23-vector-search-ai-inference/23-vector-search-ai-inference.md)

## 验证

```bash
make            # 编译到 /tmp/ph21-project-signal-index
make test       # 运行自测
make clean      # 清理 /tmp 产物
```
