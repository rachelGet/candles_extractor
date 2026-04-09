BUILD_DIR = build
BIN       = $(BUILD_DIR)/bin/CcxtExtractor

# ── Build ──

.PHONY: all build clean run

all: build

build:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug
	cmake --build $(BUILD_DIR)

release:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Release
	cmake --build $(BUILD_DIR)

# ── Run ──

run: build
	./$(BIN)

run-bybit: build
	./$(BIN) bybit BTC/USDT 5000

# ── Clean ──

clean:
	rm -rf $(BUILD_DIR)
