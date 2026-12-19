CC ?= cc
CFLAGS ?= -Wall -Wextra -std=c11 -O2
LDLIBS ?= -lm
OUT_DIR ?= /tmp/ph16c-proj
TARGET := $(OUT_DIR)/edge_can_monitor
SRCS := main.c ring.c dbc.c trip.c quant.c
OBJS := $(patsubst %.c,$(OUT_DIR)/%.o,$(SRCS))

.PHONY: all test demo clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDLIBS)

$(OUT_DIR)/%.o: %.c | $(OUT_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_DIR):
	mkdir -p $(OUT_DIR)

test: $(TARGET)
	$(TARGET) test

demo: $(TARGET)
	$(TARGET) demo

clean:
	rm -rf $(OUT_DIR)
