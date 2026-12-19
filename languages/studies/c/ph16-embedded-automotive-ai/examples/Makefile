CC ?= cc
CFLAGS ?= -Wall -Wextra -std=c11 -O2
LDLIBS ?= -lm
OUT_DIR ?= /tmp/ph16c-ex

EXES := ex01-register-bitops ex02-can-dbc-decode ex03-ring-window \
        ex04-quant-int8 ex05-vector-topk ex06-trip-dtc

.PHONY: all clean $(EXES)

all: $(addprefix run-,$(EXES))

run-%: %
	@echo "==== $< ===="
	@$(OUT_DIR)/$<

$(EXES): %: %.c | $(OUT_DIR)
	$(CC) $(CFLAGS) $< -o $(OUT_DIR)/$@ $(LDLIBS)

$(OUT_DIR):
	mkdir -p $(OUT_DIR)

clean:
	rm -rf $(OUT_DIR)
