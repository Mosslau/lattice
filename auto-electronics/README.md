# 汽车电子技术专家团

> **定位**：本目录是主仓 [平台工程](../engineering/README.md)（统一门户 / 车端运行 / TSP / 数据中台 / 算法中台 / AI 应用 / 公共规范）与 [车辆算法工程](../vehicle-data/README.md) 的**对话式封装**。它只负责「把工程问答拆给对的人」，**不产出、不改写仓库里的任何文档**；契约、阶段与验收以 `engineering/` 为准。

覆盖智能电动车电子电气架构、车联网通信、车端运行与嵌入式软件、车云协同与数据平台、车载 AI 算法，为整车电子系统提供设计、诊断与落地方案。

## 平台适配

专家团的核心资产是**职责边界与编排逻辑**，不是某个平台的工具名。agent 文件里出现的编排/回传概念按环境映射：

| 概念 | WorkBuddy / CodeBuddy | Orca | Claude Code |
|---|---|---|---|
| 建立团队 | `TeamCreate` | `subagent` / `workflow` | `Task` |
| 派活给成员 | `Agent` 工具的 `subagent_type` 传成员 ID | 子代理派发时传成员名 | `Task` 的 `subagent_type` 传成员 ID |
| 成员回传 | `SendMessage` | `send_message` | 子代理直接返回结果 |

agent 文件中以「**编排工具**」「**回传**」写作，括号内为 WorkBuddy 工具名；换环境时按上表替换即可，职责链与铁律不变。

## 类型

Team 型（多角色协作团队）：1 位主理人 + 5 位领域专家

## 功能

| 角色 | Agent ID | 负责范围 |
|------|----------|---------|
| 陈维（主理人） | auto-electronics-team-lead | 整体设计、调度、协调、跨域冲突消解、方案集成 |
| 李骁 | ev-ee-architect | E/E 架构、域控/区域控制器、SOA 与 AUTOSAR、三电与 800V 高压、ISO 26262 功能安全与冗余 |
| 郑澜 | v2x-connectivity | CAN FD/车载以太网/TSN、网关路由、UDS/DoIP 诊断、5G 与 C-V2X、ISO 21434 通信安全与 EMC |
| 程野 | vehicle-embedded-software | 车端运行平台（E1–E3）、采集/特征/推理执行、OTA 客户端、端侧指标与 TelemetryRef 回传、C++/Linux 嵌入式软件 |
| 苏铭 | vehicle-cloud-platform | TSP 平台、数据中台（接入/总线/湖仓/治理/数据集/特征）、车云协议与 mTLS、OTA 编排与账本、数据合规 |
| 秦朗 | vehicle-ai-algorithm | 算法中台（训练/评估/模型仓库/量化/制包发布）、AI 应用（座舱助手/RAG/Agent）、端侧 AI 算法与模型压缩 |

内置 Workflow：

- **Workflow A 整车电子电气方案**：李骁 → 程野 → 郑澜 → 苏铭 → 陈维集成（架构主导的串行链，秦朗按需）
- **Workflow B 车联网与通信专项**：郑澜主笔，程野/李骁/苏铭复核车端执行、接口与云端对接
- **Workflow C 车云协同与 OTA 专项**：苏铭主笔，郑澜/程野/李骁复核通道、车端执行与电源条件
- **Workflow D 故障诊断**：按症状路由到单一成员（含车端运行/升级/回退），必要时交叉验证
- **Workflow E 车辆算法与 AI 专项**：秦朗主笔，按需由李骁/苏铭/程野/郑澜复核算力、数据、端侧执行与通道
- **Workflow F 算法上车端到端**：秦朗 → 李骁 → 郑澜 → 苏铭 → 程野 → 陈维集成
- **Workflow G 车端运行与数据链路专项**：程野主笔，郑澜/苏铭/秦朗复核传输、接入与特征口径

## 使用示例

**推荐提问**（与 `.codebuddy-plugin/plugin.json` 的 `quickPrompts` 同步，市场卡片固定展示 3 条）：

- 帮我梳理一套智能电动车「中央计算 + 区域控制」的电子电气架构方案，包含域控划分、通信拓扑与关键选型。
- 我们准备上 C-V2X，请对比 5G 模组、车载以太网 TSN 与 CAN FD 的选型要点，并给出带宽与时延预算。
- 设计一套车云协同的 OTA 升级与影子模式数据闭环方案，说明车端、边缘节点与云端的职责边界。

**更多示例**（不进入市场卡片，可直接复制使用）：

- 设计车端采集 → 特征 → 端侧推理 → TelemetryRef 回传的链路，说明 E1–E3 验收、资源预算与断网续传策略。
- 座舱要做一个大模型语音助手，要求断网可用、控车指令安全可控，帮我把端云分工和端侧算力预算算清楚。

## 头像

头像已自动生成在 `avatars/` 目录下（team.jpg / auto-electronics-team-lead.png / ev-ee-architect.png / v2x-connectivity.png / vehicle-embedded-software.png / vehicle-cloud-platform.png / vehicle-ai-algorithm.png）。如需替换为自定义头像，要求：

- 格式：PNG（推荐）或 JPG
- 尺寸：512×512 px
- 大小：单张不超过 500KB

**授权口径**：头像由 WorkBuddy 的 ImageGen 生成，仅用于本专家包在产品内的展示。仓库 [MIT 许可](../LICENSE) 覆盖代码与文档，不额外授予图片商用权；如需商用或再分发，请替换为自有头像，或自行确认生成工具的服务条款。

## 包结构

| 路径 | 作用 | 注意 |
|---|---|---|
| `.codebuddy-plugin/plugin.json` | 上架清单：展示字段、成员、`quickPrompts` | 目录名是加载器**硬编码**的兼容名（沿用 CodeBuddy），保持原样，不要改名 |
| `settings.json` | Team 型必需，指定默认主理人 | `agent` 必须等于 `plugin.json` 的 `agentName`（当前 `auto-electronics-team-lead`），不要删改 |
| `agents/` | 主理人与 5 位领域专家 | frontmatter 的 `name` 必须与文件名一致 |
| `avatars/` | 团队与成员头像 | 512×512 px，单张 ≤500KB；授权口径见上节 |

## 安装

将专家包目录放到专家目录下：

```
${WORKBUDDY_CONFIG_DIR:-$HOME/.workbuddy}/plugins/marketplaces/my-experts/plugins/auto-electronics/
```

然后用 WorkBuddy 的 expert-manager skill 校验并注册（脚本在该 skill 的 `scripts/` 下，不在本包内）：

```bash
python3 <expert-manager>/scripts/validate_expert.py <expert-dir>
python3 <expert-manager>/scripts/register_expert.py <expert-dir>
```

## 打包分享

```bash
python3 <expert-manager>/scripts/package_expert.py <expert-dir>
```
