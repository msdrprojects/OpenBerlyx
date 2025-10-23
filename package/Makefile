# OpenBerlyx Package Management

CC = gcc
CFLAGS = -std=c99 -ffreestanding -O2 -Wall -Wextra -nostdlib -fno-stack-protector
LDFLAGS = -L../build/libc -lberlyx

PACKAGE_SOURCES = berlyxpkg.c package.c repository.c dependency.c
PACKAGE_OBJECTS = $(PACKAGE_SOURCES:.c=.o)

BUILD_DIR ?= ../build/package

all: $(BUILD_DIR)/berlyxpkg

$(BUILD_DIR)/berlyxpkg: $(PACKAGE_OBJECTS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(BUILD_DIR)/berlyxpkg
