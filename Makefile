CC = gcc
INCLUDE_DIR = include
CFLAGS = -std=c17 -Wall -Wextra -g  -Wpedantic -Wconversion -Wshadow
CPPFLAGS = -I$(INCLUDE_DIR)

TARGET = main

SRC_DIR = src

SRCS = main.c $(wildcard $(SRC_DIR)/*.c)
TEST_TARGET = runner
TEST_SRCS = runner.c $(wildcard $(SRC_DIR)/*.c)
HEADERS = $(wildcard $(INCLUDE_DIR)/*.h)

$(TARGET): $(SRCS) $(HEADERS)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(SRCS) -o $(TARGET)

$(TEST_TARGET): $(TEST_SRCS) $(HEADERS)
	$(CC) $(CFLAGS) $(CPPFLAGS) -UNDEBUG $(TEST_SRCS) -o $(TEST_TARGET)

.PHONY: run test clean

test: $(TEST_TARGET)
	./$(TEST_TARGET)

run : $(TARGET)
	./$(TARGET)

clean :
	rm -f $(TARGET) $(TEST_TARGET)
