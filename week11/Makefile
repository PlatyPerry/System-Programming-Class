# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -O2

# Sources
SRCS = main.c math_utils.c
OBJS = $(SRCS:.c=.o)
TARGET = my_program

# Get short git commit if available
VERSION := $(shell git rev-parse --short HEAD 2>/dev/null || echo "local")
CFLAGS += -DVERSION=\"$(VERSION)\"

GREEN = \033[0;32m
NC = \033[0m

.PHONY: all clean run debug

all: $(TARGET)

$(TARGET): $(OBJS)
	@printf "$(GREEN)Linking statically...$(NC)\n"
	$(CC) $(CFLAGS) -static -o $@ $^
	@printf "$(GREEN)Built: $@$(NC)\n"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	@printf "$(GREEN)Running $(TARGET)...$(NC)\n"
	./$(TARGET)

debug:
	$(CC) $(CFLAGS) -g -static -o $(TARGET)_debug $(SRCS)

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET)_debug
