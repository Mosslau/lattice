# Lattice

## 项目整体定位

Lattice 是一个以智能电动车算法为主线的学习与工程实践仓库。三年内，通过 12 个季度项目，从处理第一份 CAN 日志开始，逐步掌握车辆算法建模、云端训练、车端推理和模型发布，最终集成一套能回传数据、更新模型并验证回滚的车云 AI 系统。

[三年成长路线](roadmap/ph01-路线图/智能电动车算法技术成长路线.md)

```mermaid
flowchart TD
    A["Lattice 智能电动车技术体系"]
    A --> B["车辆算法工程"]
    A --> C["平台工程"]
    A --> D["技术成长路线"]
    A --> E["编程语言体系"]
    A --> F["汽车电子专家团"]

    B --> B0["vehicle-lab 智能小车实验室"]
    B --> B1["车辆数据、机器学习、深度学习"]
    B1 --> B2["车辆算法、车辆 AI、端侧 AI"]

    C --> C1["统一门户、业务平台、技术中台"]
    C1 --> C2["车云协同与模型迭代"]

    D --> D1["36 个月、12 个季度、12 个项目"]
    E --> E1["六门语言、语言设计、编译器"]
    F --> F1["汽车电子领域智能体协作"]
```

### 仓库结构

```text
Lattice
├── vehicle-data/ … projects/    车辆算法工程：8 个技术领域 + 项目实践
├── vehicle-lab/                 智能小车实验室：实物、仿真与公开数据
├── engineering/                 平台工程：1 门户 + 2 平台 + 3 中台 + 公共规范
├── roadmap/                     路线文档：ph01 车辆路线、ph02 能力系列
├── languages/                   独立仓：6 门语言 + Tenet + 书单 + 站点
├── auto-electronics/            对话式封装：汽车电子专家团（不产出文档）
└── .agents/                     技能：find-skills
```

## 车辆算法工程

八个技术领域提供学习材料和练习，[projects/](projects/) 汇集跨领域项目。各领域的 README 说明学习内容、预期产出和验收方式。

| 目录 | 技术方向 | 重点季度 |
|---|---|---|
| [vehicle-data/](vehicle-data/) | CAN、BMS、GPS、DTC 与车辆时序数据 | Q1 |
| [mathematics/](mathematics/) | 线性代数、概率统计、优化 | Q1 |
| [machine-learning/](machine-learning/) | 回归、分类、聚类、异常检测与模型评价 | Q2 |
| [vehicle-algorithms/](vehicle-algorithms/) | 驾驶行为、能耗与续航、故障诊断、电池健康 | Q3–Q4、Q7 |
| [deep-learning/](deep-learning/) | PyTorch、CNN、LSTM、TCN、Transformer | Q5–Q6 |
| [vehicle-ai/](vehicle-ai/) | 时序 AI、多模态、诊断 Agent 与评估 | Q6、Q8 |
| [embedded-ai/](embedded-ai/) | C++、Linux、ARM、ONNX、量化与端侧部署 | Q9–Q10 |
| [automotive/](automotive/) | ECU、CAN、AUTOSAR 与整车电子架构 | Q11 |
| [projects/](projects/) | A–K 各有独立目录，L 汇总前 11 个项目的产物并做跨平台验收 | Q1–Q12 |

## 智能小车实验室

[vehicle-lab/](vehicle-lab/) 为没有实车的个人开发者提供分阶段搭建方案。从 STM32 轮速采集开始，逐步接入车云遥测、端侧推理与模型回滚。可按[季度实验表](vehicle-lab/docs/roadmap.md)选择小车、仿真或公开数据完成对应实验。

### 智能小车与 Lattice 各模块的关系

```mermaid
flowchart TD
    R["三年成长路线"] -->|安排季度任务| P["项目 A–L"]
    P -->|定义实验与验收指标| V["智能小车实验室"]
    V -->|采集日志与运行反馈| E["平台工程"]
    E -->|提供训练与评估数据| M["车辆算法与 AI"]
    M -->|提交模型与评估结果| E
    E -->|发布模型与配置| V
    V -->|提交实测结果| P
```

以轮速实验为例，小车记录编码器数据，[项目 A](projects/vehicle-data-analysis/) 用日志复算里程。后续项目可以复用采集链路，验证模型在车端的运行效果。详见[小车系统架构](vehicle-lab/README.md#系统架构)。

## 平台工程

平台按 **1 个统一门户、2 个业务平台、3 个中台** 设计。各季度随算法项目逐步建设对应能力。阶段定义和验收进度见[平台工程](engineering/)，环境、数据契约、监控与身份配置见[公共规范](engineering/common/)。

```mermaid
flowchart TD
    A["统一门户"] --> B["AI 应用平台"]
    A --> C["车联网中台 TSP"]
    A --> D["数据中台"]
    A --> E["算法中台"]

    F["车端运行平台"] -->|"实时数据上报"| C
    C -->|"解析与转发"| D
    D -->|"训练数据与特征"| E
    E -->|"模型预测"| B
    D -->|"车辆数据"| B
    E -->|"模型发布"| C
    C -->|"OTA 下发"| F
```

| 模块 | 核心职责 |
|---|---|
| [统一门户](engineering/unified-portal/) | 单点登录、会话、微前端导航和控制台入口 |
| [车端运行平台](engineering/vehicle-runtime-platform/) | 采集和解码信号，计算特征、执行推理，缓存与补传数据，验签并激活模型 |
| [车联网中台 TSP](engineering/vehicle-telematics-platform/) | 管理车辆和设备，接入 MQTT 消息、解析 Protobuf、转发遥测，编排 OTA 并跟踪实际运行版本 |
| [数据中台](engineering/vehicle-data-platform/) | 校验与对齐时序数据，实时计算、入湖，管理样本、标签、特征和数据集版本 |
| [算法中台](engineering/vehicle-algorithm-platform/) | 训练与评估、模型登记、量化和硬件验证、签名制包、发布审批、推理与监控 |
| [AI 应用平台](engineering/ai-application-platform/) | 电池健康分析、异常告警、故障预警、续航预估和车辆诊断 Agent |

<details>
<summary>各平台的服务清单</summary>

```text
统一门户(unified-portal)
├── 统一登录与会话（对接身份服务，提供 SSO）
└── 微前端容器、导航与平台控制台入口

车端运行平台(vehicle-runtime-platform)
├── 车辆信号采集服务（如 TCU）
├── 端侧特征计算与模型推理服务
├── 模型 OTA 客户端与本地版本管理
├── 本地规则引擎服务
└── 本地缓存、断网续传与设备安全

车联网中台TSP(vehicle-telematics-platform)
├── 车辆资产与设备管理服务
├── MQTT / HTTPS 接入、上报消息解析与转发
├── 车辆状态与模型版本管理（下发目标、激活结果、实际运行版本）
├── 车辆指令服务
├── 固件与模型 OTA 任务编排（选车、灰度、暂停、回滚）
├── 故障与远程诊断
└── 设备安全与权限管理

数据中台(vehicle-data-platform)
├── 数据接入、信号解析与标准化
├── 消息总线（如 Kafka）与实时计算
├── 时序存储与数据湖仓
├── 数据质量、资产与治理
├── 样本和标签管理、数据集构建与版本管理
└── 特征集与数据服务 API

算法中台(vehicle-algorithm-platform)
├── 样本口径、标签规则与特征定义
├── 模型训练、评估与模型仓库
├── 模型转换、量化与目标硬件验证
├── 模型制包与签名
├── 模型版本晋级与发布审批
├── 云端推理服务
└── 模型运行与效果监控

AI 应用平台(ai-application-platform)
├── 电池健康趋势与电池异常告警
├── 电机故障预警
├── 续航预估
├── 车辆智能问诊
└── AI Agent
```

</details>

### 云端和端侧如何协同

**数据回流与模型迭代**

```text
车端采集车辆信号 → 计算特征并推理 → 按策略回传指标、预测结果和异常片段
    ↓
TSP 接收并转发回流数据 → 数据中台校验、解析与存储
    ↓
关联诊断结果、维修记录或人工复核 → 生成带版本的训练与评估数据集
    ↓
算法中台评估当前模型 → 训练和评估候选模型 → 通过离线评估后进入发布流程
```

回传数据关联车辆、时间窗口和实际运行的模型包版本。延迟、错误率和输入漂移可根据运行数据监控。准确率、召回率、误报率等效果指标在可用标签回流后计算。

**模型发布与车队反馈**

```text
算法中台：注册已通过离线评估的候选模型 → 转换与量化
    ↓
算法中台：在目标硬件上验证精度、延迟和资源占用 → 签名制包 → 批准发布
    ↓
TSP：按车型与硬件选车 → 分批创建 OTA 任务
    ↓
车端运行平台：下载 → 验签和兼容性检查 → 激活 → 回报状态与实际运行版本
    ↓
TSP：根据安装与激活状态、运行反馈决定扩大批次、暂停或回滚
```

模型仓库版本、模型包版本、OTA 目标版本和车端实际运行版本分别记录，便于追踪发布、诊断和回滚。

## 三年项目与交付成果

第一年从车辆数据和传统算法入手，第二年训练深度学习模型并构建诊断 Agent，第三年把模型部署到车端，完成车云集成。

| 季度 | 项目 | 计划交付 |
|---|---|---|
| Q1 | [A · 车辆时序分析](projects/vehicle-data-analysis/) | 从原始日志一键生成行程和指标报告 |
| Q2 | [B · 驾驶行为识别](projects/vehicle-driving-behavior/) | 行为识别与评分模型、可复现实验 |
| Q3 | [C · 能耗与续航预测](projects/vehicle-energy/) | 预测 API 与评估报告 |
| Q4 | [D · 故障预测与诊断](projects/vehicle-diagnostics/) | 故障风险名单及可追溯的模型版本 |
| Q5 | [E · 车辆运行状态分类](projects/vehicle-state-classification/) | 传统机器学习与深度学习的分类效果对比 |
| Q6 | [F · 多变量时序异常检测](projects/vehicle-anomaly-detection/) | 异常检测模型、PR-AUC 与检测延迟 |
| Q7 | [G · 电池健康与寿命预测](projects/battery-ai/) | 电池健康状态（SOH）模型与模型卡 |
| Q8 | [H · 大模型车辆诊断 Agent](projects/vehicle-agent/) | 可调用工具、引用证据并回放审计记录的诊断演示 |
| Q9 | [I · C++ 实时数据处理](projects/cpp-vehicle-stream/) | CAN 数据流回放与实时推理 |
| Q10 | [J · 端侧 AI 推理](projects/edge-ai/) | 量化模型及延迟、内存、精度对比 |
| Q11 | [K · 车端 AI 系统原型](projects/vehicle-edge-system/) | 车端系统原型与模型下发记录 |
| Q12 | [L · 车云 AI 系统集成](engineering/vehicle-telematics-platform/README.md) | 从车端推理、数据回流到再训练的演示，以及 OTA 回滚演练 |

## 语言学习

独立仓：自带 VitePress 站点与构建脚本，文档只引用本目录。

三条路线：学（6门语言）、析（语言设计解剖）、合（Tenet语言与编译器），外加一份计算机经典书单。

## 路线文档

[`ph01-路线图/`](roadmap/ph01-路线图/)：车辆算法三年成长路线、技术全景、成长路线能力要求表、路线图总览

[`ph02-AI能力/`](roadmap/ph02-AI能力/)：「从个人 AI 能力到企业底座」五篇（个人 → FDE → 企业 → 数据底座 → 一人公司）。

## 工具与插件

下面两个目录不承载文档内容，是跑在 AI 编码环境里的能力封装，不属于上面四块叙事：

| 目录 | 内容 | 说明 |
|---|---|---|
| [`auto-electronics/`](auto-electronics/AGENTS.md) | 汽车电子专家团：1 位主理人 + 5 位领域专家 | 纯文件团队（`AGENTS.md` + `agents/*.md`），DSH / Claude Code / WorkBuddy 等直接读取；只回答工程问题，不产出或改写仓库文档 |
| [`.agents/`](.agents/skills/find-skills/SKILL.md) | `find-skills` 技能 | 依赖版本锁定在 [`skills-lock.json`](skills-lock.json) |

这两个目录是两类不同用途的能力封装：`auto-electronics/` 是 agent 团队（`AGENTS.md` 编排），`.agents/` 是技能包（`SKILL.md`）。不要合并，也不要互相引用：

| 维度 | `auto-electronics/` | `.agents/` |
|---|---|---|
| 约定 | `AGENTS.md` + `agents/*.md`（纯文件团队） | Agent Skills（`SKILL.md`） |
| 入口 | `AGENTS.md` | `SKILL.md` frontmatter |
| 版本 | 跟仓库走 | `skills-lock.json` 锁 commit + hash |
| 触发 | agent 读 `AGENTS.md`，按 SOP 调度；无子代理时顺序扮演 | 客户端按 `description` 自动匹配 |
| 位置 | 仓内直接使用 | 仓内 `.agents/skills/` |

新增能力时先判断归属：专家团放 `auto-electronics/`，通用技能放 `.agents/skills/`。
