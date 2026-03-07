CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -pedantic
SRC_DIR = src
BUILD_DIR = build

.PHONY: all clean run run-fix

all: $(BUILD_DIR)/float_errors $(BUILD_DIR)/float_fix

$(BUILD_DIR)/float_errors: $(SRC_DIR)/main.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR)/float_fix: $(SRC_DIR)/fix.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@ -lgmp

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(BUILD_DIR)/float_errors
	./$(BUILD_DIR)/float_errors

run-fix: $(BUILD_DIR)/float_fix
	./$(BUILD_DIR)/float_fix

clean:
	rm -rf $(BUILD_DIR)
