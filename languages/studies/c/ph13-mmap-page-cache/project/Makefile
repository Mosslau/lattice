CC ?= cc
CFLAGS ?= -Wall -Wextra -std=c11 -O2
OUT_DIR ?= /tmp/ph13-proj
TARGET := $(OUT_DIR)/slog_tool

.PHONY: all test demo clean

all: $(TARGET)

$(TARGET): main.c slog.c slog.h | $(OUT_DIR)
	$(CC) $(CFLAGS) main.c slog.c -o $@

$(OUT_DIR):
	mkdir -p $(OUT_DIR)

test: $(TARGET)
	$(TARGET) test

demo: $(TARGET)
	$(TARGET) demo

clean:
	rm -rf $(OUT_DIR)
