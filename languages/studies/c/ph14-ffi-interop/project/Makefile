# ph14 阶段项目 Makefile —— sigdb: 车载信号缓存 C ABI 库
# 验证环境: Apple clang + Python 3 + rustc, macOS arm64
# 产物一律写 /tmp/ph14-proj（仓库零残留）; make clean 清理
CC      = cc
CFLAGS  = -Wall -Wextra -std=c11 -O1 -g
RUSTC   = rustc
PY      = python3
BUILD   = /tmp/ph14-proj

all: dylib cli

dylib: sigdb.c sigdb.h
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -dynamiclib sigdb.c -o $(BUILD)/libsigdb.dylib

cli: cli.c sigdb.c sigdb.h
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) sigdb.c cli.c -o $(BUILD)/sigdb-cli

rs: dylib rs_sigdb.rs
	$(RUSTC) --edition 2021 -D warnings rs_sigdb.rs -L $(BUILD) -l sigdb \
	    -o $(BUILD)/rs_sigdb

test: dylib cli rs
	$(BUILD)/sigdb-cli
	$(PY) py_sigdb.py
	$(BUILD)/rs_sigdb
	@echo "== make test 全部通过 =="

clean:
	rm -rf $(BUILD)

.PHONY: all dylib cli rs test clean
