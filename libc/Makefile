# BerlyxLibC - OpenBerlyx C Standard Library

CC = gcc
AR = ar

CFLAGS = -std=c99 -ffreestanding -O2 -Wall -Wextra -nostdlib -fno-stack-protector
ARFLAGS = rcs

LIBC_SOURCES = $(wildcard *.c)
LIBC_OBJECTS = $(LIBC_SOURCES:.c=.o)

BUILD_DIR ?= ../build/libc

all: $(BUILD_DIR)/libberlyx.a

$(BUILD_DIR)/libberlyx.a: $(LIBC_OBJECTS)
	@mkdir -p $(BUILD_DIR)
	$(AR) $(ARFLAGS) $@ $^
	@echo "BerlyxLibC built: $@"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(BUILD_DIR)/libberlyx.a
