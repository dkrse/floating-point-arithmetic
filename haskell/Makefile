GHC       = ghc
GHCFLAGS  = -Wall
SRC_DIR   = src
BUILD_DIR = build

.PHONY: all clean run run-fix

all: $(BUILD_DIR)/float_errors $(BUILD_DIR)/float_fix

$(BUILD_DIR)/float_errors: $(SRC_DIR)/Main.hs | $(BUILD_DIR)
	$(GHC) $(GHCFLAGS) -outputdir $(BUILD_DIR) -o $@ $<

$(BUILD_DIR)/float_fix: $(SRC_DIR)/Fix.hs | $(BUILD_DIR)
	$(GHC) $(GHCFLAGS) -outputdir $(BUILD_DIR) -o $@ $<

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(BUILD_DIR)/float_errors
	./$(BUILD_DIR)/float_errors

run-fix: $(BUILD_DIR)/float_fix
	./$(BUILD_DIR)/float_fix

clean:
	rm -rf $(BUILD_DIR)
