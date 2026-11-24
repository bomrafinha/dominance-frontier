CC ?= gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -O2 -Iinclude
SRC_DIR = src
INC_DIR = include
BIN_DIR = bin
TARGET = $(BIN_DIR)/df_engine

# Detecta se o ambiente e Windows ou Unix
ifeq ($(OS),Windows_NT)
    TARGET := $(TARGET).exe
    LDFLAGS = -static
    MKDIR = if not exist $(BIN_DIR) mkdir $(BIN_DIR)
    RM = del /Q /F
else
    LDFLAGS =
    MKDIR = mkdir -p $(BIN_DIR)
    RM = rm -rf
endif

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(BIN_DIR)/%.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@$(MKDIR)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS)

$(BIN_DIR)/%.o: $(SRC_DIR)/%.c
	@$(MKDIR)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
ifeq ($(OS),Windows_NT)
	@if not exist ..\output mkdir ..\output
	$(TARGET) ..\examples\grafo.txt ..\output\grafo.txt
else
	@mkdir -p ../output
	./$(TARGET) ../examples/grafo.txt ../output/grafo.txt
endif

sanitize:
	@$(MKDIR)
	$(CC) -std=c11 -Wall -Wextra -pedantic -g -O1 -fsanitize=address,undefined -Iinclude $(SRCS) -o $(BIN_DIR)/df_engine_asan

clean:
ifeq ($(OS),Windows_NT)
	@if exist $(BIN_DIR) rmdir /S /Q $(BIN_DIR)
	@if exist saida_*.txt del /Q saida_*.txt
else
	$(RM) $(BIN_DIR) saida_*.txt
endif

.PHONY: all run sanitize clean

