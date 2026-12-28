CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude
TARGET  := build/otel_rezervasyon
TESTBIN := build/test_service

SRCS := src/models.c src/file_manager.c src/hotel_service.c src/menu.c src/main.c
LIB_SRCS := src/models.c src/file_manager.c src/hotel_service.c

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(SRCS) | build
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

$(TESTBIN): $(LIB_SRCS) tests/test_service.c | build
	$(CC) $(CFLAGS) $(LIB_SRCS) tests/test_service.c -o $(TESTBIN)

build:
	mkdir -p build

run: $(TARGET)
	./$(TARGET)

test: $(TESTBIN)
	./$(TESTBIN)

clean:
	rm -rf build
