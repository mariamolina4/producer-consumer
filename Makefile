
CC = gcc

CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g -O0
LDFLAGS = -pthread

SRC_DIR = src
BUILD_DIR = build

TARGET = $(BUILD_DIR)/producer_consumer.exe

SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -Iinclude -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)
