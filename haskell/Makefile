GHC       = ghc
GHCFLAGS  = -Wall
SRC_DIR   = src
BUILD_DIR = build
TARGET    = $(BUILD_DIR)/float_errors

SRCS = $(wildcard $(SRC_DIR)/*.hs)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRCS) | $(BUILD_DIR)
	$(GHC) $(GHCFLAGS) -outputdir $(BUILD_DIR) -o $(TARGET) $(SRC_DIR)/Main.hs

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)
