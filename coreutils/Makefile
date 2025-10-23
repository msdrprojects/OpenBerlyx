# BerlyxCoreUtils - OpenBerlyx Core Utilities

CC = gcc
CFLAGS = -std=c99 -ffreestanding -O2 -Wall -Wextra -nostdlib -fno-stack-protector
LDFLAGS = -L../build/libc -lberlyx

UTILS = ls cat echo cp mv rm mkdir rmdir pwd cd grep wc head tail sort uniq

BUILD_DIR ?= ../build/coreutils

all: $(addprefix $(BUILD_DIR)/, $(UTILS))

$(BUILD_DIR)/%: %.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

clean:
	rm -f $(addprefix $(BUILD_DIR)/, $(UTILS))
