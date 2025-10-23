# BerlyxTinyC - OpenBerlyx Tiny C Compiler

CC = gcc
CFLAGS = -std=c99 -ffreestanding -O2 -Wall -Wextra -nostdlib -fno-stack-protector
LDFLAGS = -L../build/libc -lberlyx

COMPILER_SOURCES = berlyxtinyc.c lexer.c parser.c codegen.c
COMPILER_OBJECTS = $(COMPILER_SOURCES:.c=.o)

BUILD_DIR ?= ../build/compiler

all: $(BUILD_DIR)/berlyxtinyc

$(BUILD_DIR)/berlyxtinyc: $(COMPILER_OBJECTS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(BUILD_DIR)/berlyxtinyc
