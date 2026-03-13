CC = gcc
CFLAGS = -Wall -Wextra -O3

SRC_DIR = src
BIN_DIR = bin

SRCS = $(wildcard $(SRC_DIR)/*.c)

TARGET = $(BIN_DIR)/mkdie

all: $(TARGET)

$(BIN_DIR):
	mkdir -p $@

$(TARGET): $(BIN_DIR) $(SRCS)
	$(CC) -o $@ $(filter-out $(BIN_DIR),$^)

tcc: CC = tcc

tcc: $(TARGET)

clang: CC = clang

clang: $(TARGET)


clean:
	rm -rf $(BIN_DIR)

.PHONY: all clean
