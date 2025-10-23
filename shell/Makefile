# BerlyxShell - OpenBerlyx Shell

CC = gcc
CFLAGS = -std=c99 -ffreestanding -O2 -Wall -Wextra -nostdlib -fno-stack-protector
LDFLAGS = -L../build/libc -lberlyx

SHELL_SOURCES = shell.c parser.c executor.c builtins.c
SHELL_OBJECTS = $(SHELL_SOURCES:.c=.o)

BUILD_DIR ?= ../build/shell

all: $(BUILD_DIR)/berlyxshell

$(BUILD_DIR)/berlyxshell: $(SHELL_OBJECTS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(BUILD_DIR)/berlyxshell
