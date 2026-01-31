# N-Puzzle Solver Makefile
# Compiles the A* search algorithm implementation for solving N-puzzles

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -O3 -march=native
DEBUG_FLAGS = -g -O0 -DDEBUG

# Directories
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj
BIN_DIR = .

# Target
NAME = npuzzle
TARGET = $(BIN_DIR)/$(NAME)

# Source files
SRCS = $(SRC_DIR)/main.cpp \
       $(SRC_DIR)/puzzle.cpp \
       $(SRC_DIR)/heuristics.cpp \
       $(SRC_DIR)/solver.cpp

# Object files
OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))

# Header files
HEADERS = $(INC_DIR)/puzzle.hpp \
          $(INC_DIR)/heuristics.hpp \
          $(INC_DIR)/solver.hpp

# Default target
all: $(TARGET)

# Create directories if needed
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

# Link object files to create executable
$(TARGET): $(OBJS)
	@echo "Linking $(TARGET)..."
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "Build complete: $(TARGET)"

# Compile source files to object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(HEADERS) | $(OBJ_DIR)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -I$(INC_DIR) -c -o $@ $<

# Debug build
debug: CXXFLAGS = -std=c++17 -Wall -Wextra $(DEBUG_FLAGS)
debug: re

# Clean object files
clean:
	@echo "Cleaning object files..."
	@rm -rf $(OBJ_DIR)

# Clean everything
fclean: clean
	@echo "Cleaning executable..."
	@rm -f $(TARGET)

# Rebuild
re: fclean all

# Run tests
test: $(TARGET)
	@echo "Running tests..."
	@echo ""
	@echo "=== Test 1: 3-puzzle with A* and Manhattan ==="
	./$(TARGET) -r 3 -a astar -h manhattan
	@echo ""
	@echo "=== Test 2: 3-puzzle with Greedy and Linear Conflict ==="
	./$(TARGET) -r 3 -a greedy -h linear
	@echo ""
	@echo "=== Test 3: 3-puzzle with Uniform Cost ==="
	./$(TARGET) -r 3 -a uniform

# Help
help:
	@echo "N-Puzzle Solver Makefile"
	@echo ""
	@echo "Targets:"
	@echo "  all     - Build the project (default)"
	@echo "  debug   - Build with debug symbols"
	@echo "  clean   - Remove object files"
	@echo "  fclean  - Remove object files and executable"
	@echo "  re      - Rebuild the project"
	@echo "  test    - Run basic tests"
	@echo "  help    - Show this help"

.PHONY: all debug clean fclean re test help
