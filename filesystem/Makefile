# BerlyxFS - OpenBerlyx Filesystem

CC = gcc
CFLAGS = -std=c99 -ffreestanding -O2 -Wall -Wextra -nostdlib -fno-stack-protector

FILESYSTEM_SOURCES = berlyxfs.c inode.c superblock.c directory.c
FILESYSTEM_OBJECTS = $(FILESYSTEM_SOURCES:.c=.o)

BUILD_DIR ?= ../build/filesystem

all: $(BUILD_DIR)/libberlyxfs.a

$(BUILD_DIR)/libberlyxfs.a: $(FILESYSTEM_OBJECTS)
	@mkdir -p $(BUILD_DIR)
	ar rcs $@ $^
	@echo "BerlyxFS built: $@"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(BUILD_DIR)/libberlyxfs.a
