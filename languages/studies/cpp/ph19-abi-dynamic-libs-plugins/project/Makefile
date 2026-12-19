# Makefile —— C ABI 插件式信号解码后端 demo（ph19 project）
# 验证环境：Apple clang，C++20，macOS arm64
CXX       := clang++
CXXFLAGS  := -std=c++20 -Wall -Wextra
BUILD     := /tmp/ph19-proj
PLUGIN_DIR := $(BUILD)/plugins
HOST      := $(BUILD)/decoder_host
PLUGINS   := $(PLUGIN_DIR)/libraw_decoder.dylib $(PLUGIN_DIR)/libdbc_decoder.dylib

.PHONY: all run run-dbc test clean

all: $(HOST) $(PLUGINS)

$(BUILD) $(PLUGIN_DIR):
	mkdir -p $(PLUGIN_DIR)

$(HOST): main.cpp decoder_api.h | $(BUILD)
	$(CXX) $(CXXFLAGS) main.cpp -ldl -o $@

$(PLUGIN_DIR)/libraw_decoder.dylib: raw_decoder.cpp decoder_api.h | $(PLUGIN_DIR)
	$(CXX) $(CXXFLAGS) -dynamiclib raw_decoder.cpp -o $@

$(PLUGIN_DIR)/libdbc_decoder.dylib: dbc_decoder.cpp decoder_api.h | $(PLUGIN_DIR)
	$(CXX) $(CXXFLAGS) -dynamiclib dbc_decoder.cpp -o $@

run: all
	$(HOST) $(PLUGIN_DIR)/libraw_decoder.dylib

run-dbc: all
	$(HOST) $(PLUGIN_DIR)/libdbc_decoder.dylib

test: all
	@echo "===== 测试插件 1: raw_decoder ====="
	$(HOST) $(PLUGIN_DIR)/libraw_decoder.dylib
	@echo "===== 测试插件 2: dbc_decoder ====="
	$(HOST) $(PLUGIN_DIR)/libdbc_decoder.dylib

clean:
	rm -rf $(BUILD)
