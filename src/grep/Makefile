CC = gcc
CFLAGS = -Wall -Werror -Wextra
TARGET = s21_grep
SOURCES = s21_grep.c
HEADERS = s21_grep.h

all: build

build: $(TARGET)

rebuild: clean build

$(TARGET): $(SOURCES:.c=.o)
	$(CC) $^ -o $@

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET)

test: build
	@if [ -f s21_grep_test.sh ]; then ./s21_grep_test.sh; else echo "Test script not found"; fi

.PHONY: all build rebuild clean test
