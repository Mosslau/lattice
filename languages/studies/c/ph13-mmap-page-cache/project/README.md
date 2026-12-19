# ph13 阶段项目：slog —— 车载采集 append-only 日志库

> 对应 roadmap ph13「推荐项目」第一个「append-only log」。一个带 magic + 长度 + CRC32 的 append-only 采集日志库与命令行工具，把本阶段「write 成功 ≠ 持久化（fsync 才是刷盘边界）、崩溃最多留下最后一条残记录、残记录被长度/CRC 识别后截掉即恢复」三条核心纪律落地成可运行代码。

## 需求

实现一个车载采集日志库 `slog` 与命令行工具：

- **记录格式（大端）**：`magic`（u32 = `"SLOG"`）+ `len`（u32，payload ≤ 4096）+ `payload[len]` + `crc32`（u32，覆盖 magic+len+payload）
- **写入路径**：`O_APPEND` + `write_full`（处理短写/EINTR）+ 可选 `fsync`（刷盘边界）
- **回放路径**：逐条校验长度 → magic → 上限 → 总长 → CRC；遇到半写/损坏残尾停在最后一条合法记录之后，报告 `valid_size` 与 `torn_off`
- **修复**：`ftruncate` 截断到合法偏移后可继续追加
- **命令行**：`test`（自测）/ `demo`（写入 → 注入残尾 → 回放 → 截断修复 → 再回放）

## 功能清单

- [x] `slog.h/slog.c`：追加、回放、截断修复、CRC32
- [x] `main.c`：CLI `test` / `demo`
- [x] `Makefile`：`make` / `make test` / `make demo` / `make clean`

## 验收标准

- [x] `make` 零警告（`-Wall -Wextra -std=c11`，Apple clang 实测）
- [x] `make test` 退出码 0，输出 `ph13-slog OK`：2 条记录往返、残尾识别、ftruncate 修复、修复后继续追加均通过
- [x] `make demo`：3 条记录写入 → 注入 5 字节残尾识别 `torn=valid` → 截断修复后 3 条记录可回放
- [x] `make clean` 零残留（产物在 `/tmp/ph13-proj`，数据在 `/tmp` 退出时自删）

## 验证

```bash
make            # 构建到 /tmp/ph13-proj/slog_tool
make test       # 自测
make demo       # 残尾与修复演示
make clean
```
