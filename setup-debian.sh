#!/bin/bash
# OpenBerlyx Debian Setup Script
# Automatically installs dependencies and sets up build environment

set -e

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Function to print colored output
print_status() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Check if running as root
if [ "$EUID" -eq 0 ]; then
    print_error "Please do not run this script as root"
    exit 1
fi

# Check if running on Debian/Ubuntu
if ! command -v apt &> /dev/null; then
    print_error "This script is designed for Debian/Ubuntu systems"
    exit 1
fi

print_status "Setting up OpenBerlyx build environment on Debian..."

# Update package lists
print_status "Updating package lists..."
sudo apt update

# Install essential build tools
print_status "Installing essential build tools..."
sudo apt install -y \
    build-essential \
    gcc g++ make nasm \
    gcc-multilib g++-multilib \
    git

# Install ISO creation tools
print_status "Installing ISO creation tools..."
sudo apt install -y \
    genisoimage \
    xorriso

# Install QEMU for testing
print_status "Installing QEMU for testing..."
sudo apt install -y \
    qemu-system-x86 \
    qemu-utils

# Install development tools
print_status "Installing development tools..."
sudo apt install -y \
    gdb \
    valgrind \
    strace \
    ltrace

# Install additional tools
print_status "Installing additional tools..."
sudo apt install -y \
    pkg-config \
    libc6-dev \
    linux-headers-$(uname -r)

# Create limine directory and placeholder files
print_status "Setting up Limine bootloader..."
mkdir -p limine
touch limine/limine.sys
touch limine/limine-cd.bin
touch limine/limine-cd-efi.bin
touch limine/limine-deploy
chmod +x limine/limine-deploy

# Make build script executable
print_status "Setting up build scripts..."
chmod +x build.sh

# Test compilation
print_status "Testing compilation..."
if make kernel; then
    print_success "Kernel compilation test passed"
else
    print_warning "Kernel compilation test failed - check dependencies"
fi

# Clean up test build
make clean

print_success "OpenBerlyx build environment setup complete!"
print_status "You can now build OpenBerlyx with:"
print_status "  ./build.sh build"
print_status "  ./build.sh iso"
print_status ""
print_status "To test with QEMU:"
print_status "  qemu-system-x86_64 -cdrom build/openberlyx.iso -m 512M"

