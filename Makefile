CC = gcc
INCLUDE_DIR = include
CFLAGS = -std=c17 -Wall -Wextra -g  -Wpedantic -Wconversion -Wshadow
CPPFLAGS = -I$(INCLUDE_DIR)

TARGET = main

SRC_DIR = src

SRCS = main.c $(wildcard $(SRC_DIR)/*.c)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(SRCS) -o $(TARGET)

.PHONY: run clean

run : $(TARGET)
	./$(TARGET)

clean :
	rm -f $(TARGET)

