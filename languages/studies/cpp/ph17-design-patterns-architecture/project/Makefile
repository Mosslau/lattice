CXX := clang++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
OUT_DIR ?= /tmp/ph17-proj
TARGET := $(OUT_DIR)/edgedemo

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): main.cpp signal.cpp pipeline.cpp runtime.cpp signal.h pipeline.h runtime.h | $(OUT_DIR)
	$(CXX) $(CXXFLAGS) main.cpp signal.cpp pipeline.cpp runtime.cpp -o $@

$(OUT_DIR):
	mkdir -p $(OUT_DIR)

run: $(TARGET)
	$(TARGET)

test: $(TARGET)
	$(TARGET)

clean:
	rm -rf $(OUT_DIR)
