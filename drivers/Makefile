# OpenBerlyx Device Drivers

CC = gcc
CFLAGS = -std=c99 -ffreestanding -O2 -Wall -Wextra -nostdlib -fno-stack-protector

DRIVER_SOURCES = vga.c keyboard.c serial.c timer.c
DRIVER_OBJECTS = $(DRIVER_SOURCES:.c=.o)

BUILD_DIR ?= ../build/drivers

all: $(BUILD_DIR)/libdrivers.a

$(BUILD_DIR)/libdrivers.a: $(DRIVER_OBJECTS)
	@mkdir -p $(BUILD_DIR)
	ar rcs $@ $^
	@echo "Device drivers built: $@"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(BUILD_DIR)/libdrivers.a
