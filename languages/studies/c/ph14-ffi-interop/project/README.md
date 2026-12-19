# ph14 阶段项目：sigdb —— 车载信号缓存 C ABI 库

> 对应 roadmap ph14「推荐项目」三个之一体：**「C ABI 信号解码插件接口」**（库本身）+ **「Python 调用 C buffer 解析库」**（`py_sigdb.py` 用 ctypes 调用）+ **「Rust 调用 C 信号解码库」**（`rs_sigdb.rs` 用 `extern "C"` 调用）。一个 C ABI 库同时被 C CLI、Python、Rust 三方真实调用——把本阶段「简单稳定类型、opaque pointer、create/destroy、错误码与错误消息、所有权规则、ABI 稳定优先」全部落地成可运行代码。

## 需求

实现一个车载信号缓存库 `sigdb`，供 C / C++ / Python / Rust 通过动态库调用：

- **跨语言契约（`sigdb.h` 即契约）**：`sigdb_t` 为 opaque 句柄；`sigdb_create(err_out)` / `sigdb_destroy`；`sigdb_set(name, value)` 拷贝名字并写入/覆盖信号；`sigdb_get(name, out)` 写入调用方指针；`sigdb_count` / `sigdb_clear`
- **错误码与消息**：`SIGDB_OK=0`、`BADARG=-1`、`NOMEM=-2`、`FULL=-4`、`NOTFOUND=-5`；`sigdb_strerror` 返回静态字符串（借用，无需释放）
- **边界**：最大 256 条信号、名字长度 < 64；空名字/NULL/空输出返回 `BADARG`；未知信号返回 `NOTFOUND`
- **调用方**：`cli.c`（C 自测）、`py_sigdb.py`（ctypes 往返 + 错误路径）、`rs_sigdb.rs`（`extern "C"` 同一套断言）

## 功能清单

- [x] `sigdb.h/sigdb.c`：固定容量信号表、创建/销毁、set/get/count/clear、错误码
- [x] `cli.c`：C 调用方自测
- [x] `py_sigdb.py`：Python ctypes 调用方
- [x] `rs_sigdb.rs`：Rust `extern "C"` 调用方
- [x] `Makefile`：`make` / `make test` / `make clean`

## 验收标准

- [x] `make` 零警告（`-Wall -Wextra -std=c11`，Apple clang 实测）
- [x] `make test` 全部通过、退出码 0：C CLI 断言全过、`py_sigdb` 输出 `all assertions passed`、`rs_sigdb` 输出 `all assertions passed`
- [x] 覆盖写、`NOTFOUND`、`BADARG`（NULL/空名/空输出）与销毁后状态均被覆盖
- [x] `make clean` 删除 `/tmp/ph14-proj`，仓库零残留

## 验证

```bash
make            # 构建动态库与 C CLI
make test       # C + Python + Rust 三方调用验证
make clean
```
