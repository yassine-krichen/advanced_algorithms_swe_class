################################################################################
# Makefile for Min-Heap Priority Queue Library
#
# Professional build system for organized project structure
#
# USAGE:
#   make all       - Build all programs
#   make test      - Build and run comprehensive test suite
#   make example   - Build and run usage examples
#   make clean     - Remove all build artifacts
#   make help      - Show available commands
################################################################################

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS = 

# Directories
SRC_DIR = src
TEST_DIR = tests
EXAMPLE_DIR = examples
BUILD_DIR = build

# Source files
HEAP_SRC = $(SRC_DIR)/min_heap.c
HEAP_HDR = $(SRC_DIR)/min_heap.h

# Test files
COMP_TEST_SRC = $(TEST_DIR)/comprehensive_test.c

# Example files
EXAMPLE_SRC = $(EXAMPLE_DIR)/example_usage.c

# Output executables
COMP_TEST = $(BUILD_DIR)/test
EXAMPLE = $(BUILD_DIR)/example

################################################################################
# TARGETS
################################################################################

# Default target: build all programs
all: $(BUILD_DIR) $(COMP_TEST) $(EXAMPLE)
	@echo ""
	@echo "╔════════════════════════════════════════╗"
	@echo "║  Build successful!                     ║"
	@echo "╚════════════════════════════════════════╝"
	@echo ""
	@echo "Programs built in $(BUILD_DIR)/:"
	@echo "  test       - Comprehensive test suite (50+ tests)"
	@echo "  example    - Usage demonstrations"
	@echo ""
	@echo "Quick commands:"
	@echo "  make test    - Run comprehensive tests"
	@echo "  make example - Run usage examples"
	@echo ""

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Build comprehensive test suite
$(COMP_TEST): $(HEAP_SRC) $(COMP_TEST_SRC) $(HEAP_HDR) | $(BUILD_DIR)
	@echo "Building comprehensive test suite..."
	$(CC) $(CFLAGS) $(HEAP_SRC) $(COMP_TEST_SRC) -o $(COMP_TEST) $(LDFLAGS)

# Build example program
$(EXAMPLE): $(HEAP_SRC) $(EXAMPLE_SRC) $(HEAP_HDR) | $(BUILD_DIR)
	@echo "Building example program..."
	$(CC) $(CFLAGS) $(HEAP_SRC) $(EXAMPLE_SRC) -o $(EXAMPLE) $(LDFLAGS)

# Run comprehensive test suite
test: $(COMP_TEST)
	@echo ""
	@echo "╔════════════════════════════════════════╗"
	@echo "║  Running Comprehensive Test Suite...   ║"
	@echo "╚════════════════════════════════════════╝"
	@echo ""
	@$(COMP_TEST)

# Run example program
example: $(EXAMPLE)
	@echo ""
	@echo "╔════════════════════════════════════════╗"
	@echo "║  Running Usage Examples...             ║"
	@echo "╚════════════════════════════════════════╝"
	@echo ""
	@$(EXAMPLE)

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	rm -rf $(BUILD_DIR)/*
	@echo "Clean complete!"

# Help message
help:
	@echo ""
	@echo "╔════════════════════════════════════════════════════════════════╗"
	@echo "║         Min-Heap Priority Queue - Makefile Help              ║"
	@echo "╚════════════════════════════════════════════════════════════════╝"
	@echo ""
	@echo "Available targets:"
	@echo ""
	@echo "  make all       - Build all programs (test + examples)"
	@echo "  make test      - Build and run comprehensive test suite"
	@echo "  make example   - Build and run usage examples"
	@echo "  make clean     - Remove all build artifacts"
	@echo "  make help      - Show this help message"
	@echo ""
	@echo "Project structure:"
	@echo "  src/           - Source code (min_heap.h, min_heap.c)"
	@echo "  tests/         - Test files"
	@echo "  examples/      - Usage examples"
	@echo "  build/         - Compiled executables (created automatically)"
	@echo ""
	@echo "Compiler: $(CC)"
	@echo "Flags: $(CFLAGS)"
	@echo ""

# Phony targets (not actual files)
.PHONY: all test example clean help

################################################################################
# Advanced options (uncomment if needed)
################################################################################

# Optimization flags (for release builds)
# CFLAGS += -O3 -DNDEBUG

# Debug flags (for detailed debugging)
# CFLAGS += -ggdb3 -fsanitize=address

# Code coverage (for test coverage analysis)
# CFLAGS += --coverage
# LDFLAGS += --coverage
