# 汽车电子技术专家团

覆盖智能电动车电子电气架构、车联网通信与车云协同，为整车电子系统提供设计、诊断与落地方案。

## 类型

Team 型（多角色协作团队）：1 位主理人 + 3 位领域专家

## 功能

| 角色 | Agent ID | 负责范围 |
|------|----------|---------|
| 陈维（主理人） | auto-electronics-team-lead | 需求分解、跨域冲突消解、方案集成 |
| 李骁 | ev-ee-architect | E/E 架构、域控/区域控制器、SOA 与 AUTOSAR、三电与 800V 高压、ISO 26262 功能安全与冗余 |
| 郑澜 | v2x-connectivity | CAN FD/车载以太网/TSN、网关路由、UDS/DoIP 诊断、5G 与 C-V2X、ISO 21434 通信安全与 EMC |
| 苏铭 | vehicle-cloud-platform | TSP 平台、车云协议与 mTLS、OTA 灰度与回滚、影子模式数据闭环、远程诊断、数据合规 |
| 秦朗 | vehicle-ai-algorithm | 云端算法（续航/电池/故障预测）、云端大模型 AI（座舱助手/RAG/Agent）、端侧 AI 与感知算法、模型压缩与车规部署 |

内置 Workflow：

- **Workflow A 整车电子电气方案**：李骁 → 郑澜 → 苏铭 → 陈维集成（架构主导的串行链）
- **Workflow B 车联网与通信专项**：郑澜主笔，李骁/苏铭复核接口
- **Workflow C 车云协同与 OTA 专项**：苏铭主笔，郑澜/李骁复核通道与车端条件
- **Workflow D 故障诊断**：按症状路由到单一成员，必要时交叉验证
- **Workflow E 车辆算法与 AI 专项**：秦朗主笔，按需由李骁/郑澜/苏铭复核算力、通道与数据边界
- **Workflow F 算法上车端到端**：秦朗 → 李骁 → 郑澜 → 苏铭 → 陈维集成

## 使用示例

- 帮我梳理一套智能电动车「中央计算 + 区域控制」的电子电气架构方案，包含域控划分、通信拓扑与关键选型。
- 我们准备上 C-V2X，请对比 5G 模组、车载以太网 TSN 与 CAN FD 的选型要点，并给出带宽与时延预算。
- 设计一套车云协同的 OTA 升级与影子模式数据闭环方案，说明车端、边缘节点与云端的职责边界。
- 座舱要做一个大模型语音助手，要求断网可用、控车指令安全可控，帮我把端云分工和端侧算力预算算清楚。

## 头像

头像已自动生成在 `avatars/` 目录下（team.jpg / auto-electronics-team-lead.png / ev-ee-architect.png / v2x-connectivity.png / vehicle-cloud-platform.png）。如需替换为自定义头像，要求：

- 格式：PNG（推荐）或 JPG
- 尺寸：512×512 px
- 大小：单张不超过 500KB

## 安装

将专家包目录放到专家目录下：

```
/Users/ninebot/.workbuddy/plugins/marketplaces/my-experts/plugins/auto-electronics/
```

然后运行注册命令使其可见：

```bash
python3 scripts/register_expert.py <expert-dir>
```

## 打包分享

```bash
python3 scripts/package_expert.py <expert-dir>
```
