CXX := clang++
CXXFLAGS ?= -std=c++20 -Wall -Wextra -O2
OUT_DIR ?= /tmp/ph22-proj
TARGET := $(OUT_DIR)/edge_runtime

.PHONY: all test demo clean

all: $(TARGET)

$(TARGET): main.cpp dbc.hpp ring.hpp quant.hpp ota.hpp telemetry.hpp | $(OUT_DIR)
	$(CXX) $(CXXFLAGS) main.cpp -o $@

$(OUT_DIR):
	mkdir -p $(OUT_DIR)

test: $(TARGET)
	$(TARGET) test

demo: $(TARGET)
	$(TARGET) demo

clean:
	rm -rf $(OUT_DIR)
