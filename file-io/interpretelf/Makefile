
CC = gcc

CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
CPPFLAGS = -Iinclude

TARGET = build/elf-read

# Automatically discover all C source files.
SOURCES := main.c $(shell find src -type f -name '*.c')

OBJECTS := $(patsubst %.c,build/%.o,$(SOURCES))
DEPENDS := $(OBJECTS:.o=.d)
LDFLAGS ?=
.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) $(OBJECTS) -o $@

build/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf build

-include $(DEPENDS)

