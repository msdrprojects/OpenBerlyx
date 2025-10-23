# OpenBerlyx Kernel Build System

CC = gcc
AS = nasm
LD = ld
OBJCOPY = objcopy

CFLAGS = -std=c99 -ffreestanding -O2 -Wall -Wextra -nostdlib -fno-stack-protector -mno-red-zone -mno-mmx -mno-sse -mno-sse2
ASFLAGS = -f elf64
LDFLAGS = -T linker.ld -nostdlib

KERNEL_SOURCES = $(wildcard *.c)
KERNEL_ASM = $(wildcard *.asm)
KERNEL_OBJECTS = $(KERNEL_SOURCES:.c=.o) $(KERNEL_ASM:.asm=.o)

BUILD_DIR ?= ../build/kernel

all: $(BUILD_DIR)/kernel.elf

$(BUILD_DIR)/kernel.elf: $(KERNEL_OBJECTS)
	@mkdir -p $(BUILD_DIR)
	$(LD) $(LDFLAGS) -o $@ $^
	@echo "Kernel built: $@"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.asm
	$(AS) $(ASFLAGS) $< -o $@

clean:
	rm -f *.o $(BUILD_DIR)/kernel.elf
