CC = gcc
CFLAGS = -Wall -Wextra -O3

SRC_DIR = src
BIN_DIR = bin

SRCS = $(wildcard $(SRC_DIR)/*.c)

TARGET = $(BIN_DIR)/mkdie

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) -o $@ $^

tcc: CC = tcc

tcc: $(TARGET)

clang: CC = clang

clang: $(TARGET)


clean:
	rm -f $(TARGET)

.PHONY: all clean
