# ph19 阶段项目：C ABI 插件式信号解码后端 demo

> 对应 roadmap §19「推荐项目」第一个「C ABI 插件式推理后端 demo」/ 信号解码插件形态。**边界声明：本项目是「稳定 C ABI + 插件式后端」的机制 demo**——无完整 CAN 驱动、无模型推理运行时；真实车载/端侧系统实现属 [ph22 嵌入式、车载与端侧 AI 工程阶段](../../ph22-embedded-automotive-ai/22-embedded-automotive-ai.md)；本项目只回答一件事：**宿主如何通过一份稳定的 C ABI 功能表，在运行期加载能力不同的解码后端，并安全地管理它们的生命周期**。

## 需求

- **契约 `decoder_api.h`**：`decoder` 为 opaque 句柄；功能表 `decoder_api` 含 `api_major/api_minor`、`create`/`destroy`/`decode`/`describe`；错误码 `DECODER_OK`、`BADARG`、`UNSUPPORTED`、`RANGE`
- **两个插件**：
  - `raw_decoder.cpp`：解析十进制车速字符串（0..250），非数字返回 `UNSUPPORTED`
  - `dbc_decoder.cpp`：解析 4 位十六进制 DBC 原始值（大端 16 位，factor 0.01），长度/格式不符返回 `UNSUPPORTED`，超范围返回 `RANGE`
- **宿主 `main.cpp`**：`dlopen` → `dlsym("decoder_get_api")` → 校验 `api_major` → RAII `DecoderSession` 管理 `create/destroy` 与 `dlclose` 顺序 → 按错误码分支探测能力（不按文件名特判）

## 功能清单

- [x] `decoder_api.h`：C ABI 接口契约（C/C++ 双编译器可用）
- [x] `raw_decoder.cpp` / `dbc_decoder.cpp`：两个能力不同的插件
- [x] `main.cpp`：宿主与测试断言；`DlHandle`/`DecoderSession` RAII 生命周期
- [x] `Makefile`：`make` / `make run` / `make run-dbc` / `make test` / `make clean`

## 验收标准

- [x] `make` 零警告（`-std=c++20 -Wall -Wextra`，Apple clang 实测）
- [x] `make test` 退出码 0：raw 插件 36.5 成功、300 越界、`0C1C`/`abc` 不支持；dbc 插件 `0C1C→31.00`、`0020→0.32`、`36.5` 不支持、`FFFF` 越界
- [x] 能力差异通过错误码探测表达（`UNSUPPORTED`），不依赖插件名分支
- [x] `make clean` 清理 `/tmp/ph19-proj`，仓库零残留
