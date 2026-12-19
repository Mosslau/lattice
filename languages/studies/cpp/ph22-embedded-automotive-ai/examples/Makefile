CXX := clang++
CXXFLAGS ?= -std=c++20 -Wall -Wextra -O2
OUT_DIR ?= /tmp/ph22-ex

EXES := ex01-embedded-registers ex02-spsc-ring ex03-can-dbc-codec \
        ex04-ota-client ex05-int8-inference ex06-telemetry-batch

.PHONY: all clean $(EXES)

all: $(addprefix run-,$(EXES))

run-%: %
	@echo "==== $< ===="
	@$(OUT_DIR)/$<

$(EXES): %: %.cpp | $(OUT_DIR)
	$(CXX) $(CXXFLAGS) $< -o $(OUT_DIR)/$@

$(OUT_DIR):
	mkdir -p $(OUT_DIR)

clean:
	rm -rf $(OUT_DIR)
