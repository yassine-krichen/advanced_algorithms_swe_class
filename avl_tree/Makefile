################################################################################
# Makefile for AVL Tree Library
#
# Professional build system for organized project structure
#
# USAGE:
#   make all       - Build all programs
#   make test      - Build and run comprehensive test suite
#   make example   - Build and run usage examples
#   make perf      - Build and run performance comparison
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
AVL_SRC = $(SRC_DIR)/avl_tree.c
AVL_HDR = $(SRC_DIR)/avl_tree.h

# Test files
COMP_TEST_SRC = $(TEST_DIR)/comprehensive_test.c
SIMPLE_TEST_SRC = $(TEST_DIR)/simple_test.c
PERF_TEST_SRC = $(TEST_DIR)/performance_test.c

# Example files
EXAMPLE_SRC = $(EXAMPLE_DIR)/example_usage.c

# Output executables
COMP_TEST = $(BUILD_DIR)/comp_test
SIMPLE_TEST = $(BUILD_DIR)/simple_test
PERF_TEST = $(BUILD_DIR)/perf
EXAMPLE = $(BUILD_DIR)/example

################################################################################
# TARGETS
################################################################################

# Default target: build all programs
all: $(BUILD_DIR) $(COMP_TEST) $(SIMPLE_TEST) $(PERF_TEST) $(EXAMPLE)
	@echo ""
	@echo "╔════════════════════════════════════════╗"
	@echo "║  Build successful!                     ║"
	@echo "╚════════════════════════════════════════╝"
	@echo ""
	@echo "Programs built in $(BUILD_DIR)/:"
	@echo "  comp_test    - Comprehensive test suite (72 tests)"
	@echo "  example      - Usage demonstrations"
	@echo "  simple_test  - Quick sanity check"
	@echo "  perf         - Performance comparison"
	@echo ""
	@echo "Quick commands:"
	@echo "  make test    - Run comprehensive tests"
	@echo "  make example - Run usage examples"
	@echo "  make perf    - Run performance benchmark"
	@echo ""

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Build comprehensive test suite
$(COMP_TEST): $(AVL_SRC) $(COMP_TEST_SRC) $(AVL_HDR) | $(BUILD_DIR)
	@echo "Building comprehensive test suite..."
	$(CC) $(CFLAGS) $(AVL_SRC) $(COMP_TEST_SRC) -o $(COMP_TEST) $(LDFLAGS)

# Build simple test
$(SIMPLE_TEST): $(AVL_SRC) $(SIMPLE_TEST_SRC) $(AVL_HDR) | $(BUILD_DIR)
	@echo "Building simple test..."
	$(CC) $(CFLAGS) $(AVL_SRC) $(SIMPLE_TEST_SRC) -o $(SIMPLE_TEST) $(LDFLAGS)

# Build performance test
$(PERF_TEST): $(AVL_SRC) $(PERF_TEST_SRC) $(AVL_HDR) | $(BUILD_DIR)
	@echo "Building performance test..."
	$(CC) $(CFLAGS) $(AVL_SRC) $(PERF_TEST_SRC) -o $(PERF_TEST) $(LDFLAGS)

# Build example program
$(EXAMPLE): $(AVL_SRC) $(EXAMPLE_SRC) $(AVL_HDR) | $(BUILD_DIR)
	@echo "Building example program..."
	$(CC) $(CFLAGS) $(AVL_SRC) $(EXAMPLE_SRC) -o $(EXAMPLE) $(LDFLAGS)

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

# Run performance comparison
perf: $(PERF_TEST)
	@echo ""
	@echo "╔════════════════════════════════════════╗"
	@echo "║  Running Performance Comparison...     ║"
	@echo "╚════════════════════════════════════════╝"
	@echo ""
	@$(PERF_TEST)

# Run simple test
quicktest: $(SIMPLE_TEST)
	@echo ""
	@echo "╔════════════════════════════════════════╗"
	@echo "║  Running Simple Test...                ║"
	@echo "╚════════════════════════════════════════╝"
	@echo ""
	@$(SIMPLE_TEST)

# Clean up build artifacts
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BUILD_DIR)
	@rm -f *.o *.exe *.out
	@echo "Clean complete!"

# Help command
help:
	@echo ""
	@echo "AVL Tree Library - Makefile Commands"
	@echo "===================================="
	@echo ""
	@echo "Build commands:"
	@echo "  make all       - Build all programs (default)"
	@echo "  make test      - Build and run comprehensive test suite"
	@echo "  make example   - Build and run usage examples"
	@echo "  make perf      - Build and run performance comparison"
	@echo "  make quicktest - Build and run simple test"
	@echo "  make clean     - Remove all build artifacts"
	@echo "  make help      - Show this help message"
	@echo ""
	@echo "Project structure:"
	@echo "  src/           - Source code (avl_tree.c, avl_tree.h)"
	@echo "  tests/         - Test programs"
	@echo "  examples/      - Usage examples"
	@echo "  build/         - Compiled executables"
	@echo ""
	@echo "Output programs (in build/ directory):"
	@echo "  comp_test      - Comprehensive test suite (72 tests)"
	@echo "  example        - Usage demonstrations"
	@echo "  simple_test    - Quick sanity check"
	@echo "  perf           - Performance benchmark"
	@echo ""

# Phony targets (not actual files)
.PHONY: all test example perf quicktest clean help
