# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -g -fPIC
LDFLAGS = 

# Directories
SRC_DIR = src
LIB_DIR = lib
OBJ_DIR = obj
BIN_DIR = bin

# Source files
SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/shell.c $(SRC_DIR)/commands.c $(SRC_DIR)/builtins.c
LIB_SRCS = $(LIB_DIR)/shell_utils.c

# Object files
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
LIB_OBJS = $(LIB_SRCS:$(LIB_DIR)/%.c=$(OBJ_DIR)/%.o)

# Targets
STATIC_TARGET = $(BIN_DIR)/shell_static
DYNAMIC_TARGET = $(BIN_DIR)/shell_dynamic
LIB_STATIC = $(OBJ_DIR)/libshell_utils.a
LIB_DYNAMIC = $(OBJ_DIR)/libshell_utils.so

# Default target
all: static dynamic

# Create directories
$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

# Static linking version
static: $(STATIC_TARGET)

$(STATIC_TARGET): $(OBJS) $(LIB_STATIC) | $(BIN_DIR)
	$(CC) $(OBJS) -L$(OBJ_DIR) -lshell_utils -o $@
	@echo "Static linked shell created: $@"

# Dynamic linking version
dynamic: $(DYNAMIC_TARGET)

$(DYNAMIC_TARGET): $(OBJS) $(LIB_DYNAMIC) | $(BIN_DIR)
	$(CC) $(OBJS) -L$(OBJ_DIR) -lshell_utils -o $@
	@echo "Dynamic linked shell created: $@"

# Static library
$(LIB_STATIC): $(LIB_OBJS) | $(OBJ_DIR)
	ar rcs $@ $(LIB_OBJS)
	@echo "Static library created: $@"

# Dynamic library
$(LIB_DYNAMIC): $(LIB_OBJS) | $(OBJ_DIR)
	$(CC) -shared -o $@ $(LIB_OBJS)
	@echo "Dynamic library created: $@"

# Object files from source
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(LIB_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Test commands
test: all
	@echo "Testing static version:"
	@file $(STATIC_TARGET)
	@echo -e "\nTesting dynamic version:"
	@file $(DYNAMIC_TARGET)
	@ldd $(DYNAMIC_TARGET) 2>/dev/null || echo "Dynamic library info not available"

# Run examples
run-static: static
	./$(STATIC_TARGET)

run-dynamic: dynamic
	./$(DYNAMIC_TARGET)

.PHONY: all static dynamic clean test run-static run-dynamic
