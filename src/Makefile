CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Werror -Wpedantic
BUILD_DIR := ../build
TARGET := $(BUILD_DIR)/cipher
SOURCES := cipher.c

.PHONY: all cipher clean

all: cipher

cipher: $(TARGET)

$(TARGET): $(SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)
