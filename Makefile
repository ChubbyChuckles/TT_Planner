# TT_Planner Makefile

# Compiler settings
CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -Iinclude `sdl2-config --cflags`
LDFLAGS = `sdl2-config --libs` -lSDL2_ttf -lcjson -lm

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
TEST_DIR = tests

# Source files
SRCS = $(wildcard $(SRC_DIR)/*.c)
# Exclude main.c for test builds
MAIN_SRC = $(SRC_DIR)/main.c
OTHER_SRCS = $(filter-out $(MAIN_SRC), $(SRCS))
# Test source files
TEST_SRCS = $(wildcard $(TEST_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))
DEPS = $(wildcard $(INC_DIR)/*.h)

# Test files
TEST_SRCS = $(wildcard $(TEST_DIR)/*.c)
TEST_OBJS = $(patsubst $(TEST_DIR)/%.c, $(BUILD_DIR)/%.o, $(TEST_SRCS))

# Target executable
TARGET = $(BUILD_DIR)/tt_planner
TEST_TARGET = $(BUILD_DIR)/test_runner

# Main test file (use the new one)
MAIN_TEST_SRC = $(TEST_DIR)/test_main_new.c

# Default target
all: directories $(TARGET)

# Core target without GUI dependencies
core: CFLAGS = -Wall -Wextra -Werror -std=c11 -Iinclude
core: LDFLAGS = -lm
core: directories $(TARGET)

# Create necessary directories
directories:
	mkdir -p $(BUILD_DIR)

# Link object files to create executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

# Compile source files to object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(DEPS)
	$(CC) $(CFLAGS) -c $< -o $@

# Test target
test: directories $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(BUILD_DIR)/test_main_new.o $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(OTHER_SRCS))
	$(CC) $^ -o $@ -lm -lcunit

$(BUILD_DIR)/%.o: $(TEST_DIR)/%.c $(DEPS)
	$(CC) -Wall -Wextra -Werror -std=c11 -Iinclude -c $< -o $@

# Special rule for test_main_new.c to include test files
$(BUILD_DIR)/test_main_new.o: $(TEST_DIR)/test_main_new.c $(TEST_DIR)/test_basic.c $(TEST_DIR)/test_data.c $(TEST_DIR)/test_nodes.c $(TEST_DIR)/test_constraints.c $(TEST_DIR)/test_scheduler.c $(DEPS)
	$(CC) -Wall -Wextra -Werror -std=c11 -Iinclude -c $< -o $@

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)/*.o $(TARGET) $(TEST_TARGET)

# Install target (optional)
install: all
	cp $(TARGET) /usr/local/bin/

# Uninstall target (optional)
uninstall:
	rm -f /usr/local/bin/tt_planner

# Debug build
debug: CFLAGS += -g -O0
debug: all

# Release build
release: CFLAGS += -O3 -DNDEBUG
release: all

# Help target
help:
	@echo "Available targets:"
	@echo "  all      - Build the main executable"
	@echo "  test     - Build and run tests"
	@echo "  clean    - Remove build artifacts"
	@echo "  debug    - Build with debug flags"
	@echo "  release  - Build optimized release"
	@echo "  install  - Install to /usr/local/bin"
	@echo "  help     - Show this help message"

.PHONY: all directories test clean install uninstall debug release help