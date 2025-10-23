# OpenBerlyx Build System
# Full BSD-like Operating System

CC = gcc
AS = nasm
LD = ld
OBJCOPY = objcopy

CFLAGS = -std=c99 -ffreestanding -O2 -Wall -Wextra -nostdlib -fno-stack-protector
ASFLAGS = -f elf64
LDFLAGS = -T linker.ld -nostdlib

KERNEL_DIR = kernel
LIBC_DIR = libc
COREUTILS_DIR = coreutils
SHELL_DIR = shell
DRIVERS_DIR = drivers
FILESYSTEM_DIR = filesystem
BOOT_DIR = boot
INSTALLER_DIR = installer
PACKAGE_DIR = package
COMPILER_DIR = compiler
BUILD_DIR = build

.PHONY: all clean kernel libc coreutils shell drivers filesystem boot installer package compiler

all: kernel libc coreutils shell drivers filesystem boot installer package compiler
	@echo "OpenBerlyx build complete!"

kernel:
	@echo "Building kernel..."
	@mkdir -p $(BUILD_DIR)/kernel
	$(MAKE) -C $(KERNEL_DIR) BUILD_DIR=../$(BUILD_DIR)/kernel

libc:
	@echo "Building BerlyxLibC..."
	@mkdir -p $(BUILD_DIR)/libc
	$(MAKE) -C $(LIBC_DIR) BUILD_DIR=../$(BUILD_DIR)/libc

coreutils:
	@echo "Building BerlyxCoreUtils..."
	@mkdir -p $(BUILD_DIR)/coreutils
	$(MAKE) -C $(COREUTILS_DIR) BUILD_DIR=../$(BUILD_DIR)/coreutils

shell:
	@echo "Building BerlyxShell..."
	@mkdir -p $(BUILD_DIR)/shell
	$(MAKE) -C $(SHELL_DIR) BUILD_DIR=../$(BUILD_DIR)/shell

drivers:
	@echo "Building device drivers..."
	@mkdir -p $(BUILD_DIR)/drivers
	$(MAKE) -C $(DRIVERS_DIR) BUILD_DIR=../$(BUILD_DIR)/drivers

filesystem:
	@echo "Building BerlyxFS..."
	@mkdir -p $(BUILD_DIR)/filesystem
	$(MAKE) -C $(FILESYSTEM_DIR) BUILD_DIR=../$(BUILD_DIR)/filesystem

boot:
	@echo "Setting up boot configuration..."
	@mkdir -p $(BUILD_DIR)/boot
	$(MAKE) -C $(BOOT_DIR) BUILD_DIR=../$(BUILD_DIR)/boot

installer:
	@echo "Building installer..."
	@mkdir -p $(BUILD_DIR)/installer
	$(MAKE) -C $(INSTALLER_DIR) BUILD_DIR=../$(BUILD_DIR)/installer

package:
	@echo "Building package manager..."
	@mkdir -p $(BUILD_DIR)/package
	$(MAKE) -C $(PACKAGE_DIR) BUILD_DIR=../$(BUILD_DIR)/package

compiler:
	@echo "Building tiny C compiler..."
	@mkdir -p $(BUILD_DIR)/compiler
	$(MAKE) -C $(COMPILER_DIR) BUILD_DIR=../$(BUILD_DIR)/compiler

clean:
	@echo "Cleaning build artifacts..."
	rm -rf $(BUILD_DIR)
	$(MAKE) -C $(KERNEL_DIR) clean
	$(MAKE) -C $(LIBC_DIR) clean
	$(MAKE) -C $(COREUTILS_DIR) clean
	$(MAKE) -C $(SHELL_DIR) clean
	$(MAKE) -C $(DRIVERS_DIR) clean
	$(MAKE) -C $(FILESYSTEM_DIR) clean
	$(MAKE) -C $(BOOT_DIR) clean
	$(MAKE) -C $(INSTALLER_DIR) clean
	$(MAKE) -C $(PACKAGE_DIR) clean
	$(MAKE) -C $(COMPILER_DIR) clean

iso: all
	@echo "Creating OpenBerlyx ISO..."
	@mkdir -p $(BUILD_DIR)/iso/boot
	cp $(BUILD_DIR)/kernel/kernel.elf $(BUILD_DIR)/iso/boot/
	cp $(BUILD_DIR)/boot/limine.cfg $(BUILD_DIR)/iso/
	cp limine/limine.sys $(BUILD_DIR)/iso/boot/
	cp limine/limine-cd.bin $(BUILD_DIR)/iso/
	cp limine/limine-cd-efi.bin $(BUILD_DIR)/iso/
	genisoimage -b limine-cd.bin -no-emul-boot -boot-load-size 4 -boot-info-table \
		--efi-boot limine-cd-efi.bin -efi-boot-part --efi-boot-image --protective-msdos-label \
		$(BUILD_DIR)/iso -o $(BUILD_DIR)/openberlyx.iso
	limine/limine-deploy $(BUILD_DIR)/openberlyx.iso
	@echo "OpenBerlyx ISO created: $(BUILD_DIR)/openberlyx.iso"
