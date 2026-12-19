# ph21 project Makefile —— SkipList 有序信号索引（内存有序结构）
# 验证环境：Apple clang，C++20
CXX := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -I.
TARGET := /tmp/ph21-project-signal-index

.PHONY: all test clean

all: $(TARGET)

$(TARGET): signal_index_demo.cpp skip_list.h
	$(CXX) $(CXXFLAGS) signal_index_demo.cpp -o $@

test: all
	$(TARGET)

clean:
	rm -f $(TARGET)
