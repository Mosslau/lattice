# ph12 阶段项目：车载 CAN 记录文件解析器

> 对应 roadmap ph12「推荐项目」中的「CAN 帧 / 二进制 record 解析器」。一个带 magic + 版本 + 类型 + 长度前缀 + CRC32 的二进制记录文件工具：写入、回放校验、损坏/截断/magic 检测——把本阶段「先校验长度再读字段、绝不强转结构体指针、格式契约（magic/版本/checksum）」三条核心纪律落地成可运行代码。

## 需求

实现一个车载 CAN 记录文件格式与命令行工具 `record_tool`：

- **文件头（8 字节，大端）**：`magic`（u32 = `"CANL"`，识别文件类型）+ `version`（u16 = 1，版本演进）+ `reserved`（u16，必须为 0）
- **记录格式（大端）**：
  `magic`（u32 = `"REC1"`）+ `kind`（u8：1=SPEED，2=IGN）+ `len`（u16，payload 长度 ≤ 256）+ `payload[len]` + `crc32`（u32，覆盖 magic 之后的整段记录头与 payload）
- **解析顺序**：先校验长度 → magic → version/reserved → 类型 → payload 总长 → CRC → 才返回字段；损坏与截断各自报出可区分的错误码（`LOG_ERR_CRC` / `LOG_ERR_TRUNC` / `LOG_ERR_MAGIC`）
- **命令行**：`write <file> <n>` / `read <file>` / `test`（自测套件，退出码即结果）

## 功能清单

- [x] `record.h/record.c`：大端编码/解码、文件头、记录追加、解析五步校验、CRC32
- [x] `main.c`：CLI 三个子命令 + 自测断言
- [x] `Makefile`：`make` / `make test` / `make demo` / `make clean`

## 验收标准

- [x] `make` 零警告（`-Wall -Wextra -std=c11`，Apple clang 实测）
- [x] `make test` 全部断言通过、退出码 0，输出 `ph12-record OK`
- [x] `make demo`：写入 3 条记录（SPEED/SPEED/IGN）并读回，文件头 `CANL version=1 header=8`，记录内容与类型正确
- [x] 损坏（翻转 payload 1 位 → `LOG_ERR_CRC`）、截断、magic 错误均被拦截
- [x] `make clean` 清理 `/tmp/ph12-proj`，仓库零残留

## 验证

```bash
make            # 构建
make test       # 自测
make demo       # 写入 3 条记录并读回
make clean      # 清理
```
