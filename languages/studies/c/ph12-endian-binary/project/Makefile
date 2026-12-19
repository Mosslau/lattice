CC ?= cc
CFLAGS ?= -Wall -Wextra -std=c11 -O2
OUT_DIR ?= /tmp/ph12-proj
TARGET := $(OUT_DIR)/record_tool

.PHONY: all test demo clean

all: $(TARGET)

$(TARGET): main.c record.c record.h | $(OUT_DIR)
	$(CC) $(CFLAGS) main.c record.c -o $@

$(OUT_DIR):
	mkdir -p $(OUT_DIR)

test: $(TARGET)
	$(TARGET) test

demo: $(TARGET)
	$(TARGET) write /tmp/ph12-demo.bin 3 && $(TARGET) read /tmp/ph12-demo.bin
	rm -f /tmp/ph12-demo.bin

clean:
	rm -rf $(OUT_DIR)
