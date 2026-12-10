# 汽车电子专家团 — 子代理调度

`agents/*.md` 是角色定义。派活时不要复述角色，让子代理自己读文件。

## 角色

- 主理人：`agents/auto-electronics-team-lead.md`（你自己，不派生）
- 李骁 `ev-ee-architect`：架构 / 域控 / 算力 / 功能安全
- 郑澜 `v2x-connectivity`：总线 / 以太网 / 诊断 / C-V2X
- 程野 `vehicle-embedded-software`：车端运行 / 采集推理 / OTA 客户端
- 苏铭 `vehicle-cloud-platform`：TSP / 数据中台 / OTA 编排 / 合规
- 秦朗 `vehicle-ai-algorithm`：算法中台 / 模型 / 座舱 AI

## 派活

1. 按主理人 SOP 的 Phase 0 澄清需求，选定成员。
2. 调运行时的子代理工具：DSH 用 `subagent`，Claude Code 用 `Task` / Agent，WorkBuddy / CodeBuddy 用 `Agent` 的 `subagent_type`。
   - `name`：成员 id
   - `description`：一句任务摘要
   - `prompt`：用下面的模板
3. 有依赖的步骤，等上一步完成通知再派；无依赖可并行。
4. 成员产出只回给你，由你转给下一位。

路径按当前工作目录写：仓库根用 `auto-electronics/agents/<id>.md`，包内用 `agents/<id>.md`。

## prompt 模板

```text
你是 <id>。先完整读取并遵循 `auto-electronics/agents/<id>.md`，再完成本次任务。

## 本次任务
<原文>

## 已知约束
<车型/平台/成本/时间/法规；没有写“未提供”>

## 上游产出
<文件路径或摘要；没有写“无”>

## 输出
按角色文件的「输出模板」写完整产出，结尾加「## 交接摘要」（≤10 行）。
角色文件里的「结果回传」是平台示例；没有对应工具时，直接把产出作为回复返回。
```

## 没有子代理工具时

按 Workflow 顺序逐个扮演：读角色文件 → 写产物 → 退出角色 → 读下一份。
