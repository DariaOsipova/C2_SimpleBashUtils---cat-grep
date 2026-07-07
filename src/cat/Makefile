CC = gcc
CFLAGS = -std=gnu11 -Wall -Werror -Wextra
TARGET = s21_cat
SOURCES = s21_cat.c
HEADERS = s21_cat.h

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
	@if [ -f s21_cat_tests.sh ]; then ./s21_cat_tests.sh; else echo "Test script not found"; fi

.PHONY: all build rebuild clean test