# OpenBerlyx Installer

CC = gcc
CFLAGS = -std=c99 -ffreestanding -O2 -Wall -Wextra -nostdlib -fno-stack-protector
LDFLAGS = -L../build/libc -lberlyx

INSTALLER_SOURCES = installer.c disk.c partition.c filesystem.c package.c
INSTALLER_OBJECTS = $(INSTALLER_SOURCES:.c=.o)

BUILD_DIR ?= ../build/installer

all: $(BUILD_DIR)/berlyxinstaller

$(BUILD_DIR)/berlyxinstaller: $(INSTALLER_OBJECTS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(BUILD_DIR)/berlyxinstaller
