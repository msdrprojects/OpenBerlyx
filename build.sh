#!/bin/bash
# OpenBerlyx Build Script
# Full BSD-like Operating System Build Script

set -e

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Build configuration
BUILD_DIR="build"
ISO_DIR="$BUILD_DIR/iso"
KERNEL_DIR="$BUILD_DIR/kernel"
LIBC_DIR="$BUILD_DIR/libc"
COREUTILS_DIR="$BUILD_DIR/coreutils"
SHELL_DIR="$BUILD_DIR/shell"
DRIVERS_DIR="$BUILD_DIR/drivers"
FILESYSTEM_DIR="$BUILD_DIR/filesystem"
BOOT_DIR="$BUILD_DIR/boot"
INSTALLER_DIR="$BUILD_DIR/installer"
PACKAGE_DIR="$BUILD_DIR/package"
COMPILER_DIR="$BUILD_DIR/compiler"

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

# Function to check dependencies
check_dependencies() {
    print_status "Checking dependencies..."
    
    local missing_deps=()
    
    if ! command -v gcc &> /dev/null; then
        missing_deps+=("gcc")
    fi
    
    if ! command -v nasm &> /dev/null; then
        missing_deps+=("nasm")
    fi
    
    if ! command -v make &> /dev/null; then
        missing_deps+=("make")
    fi
    
    if ! command -v ar &> /dev/null; then
        missing_deps+=("ar")
    fi
    
    if ! command -v ld &> /dev/null; then
        missing_deps+=("ld")
    fi
    
    if [ ${#missing_deps[@]} -ne 0 ]; then
        print_error "Missing dependencies: ${missing_deps[*]}"
        print_status "Please install the missing dependencies and try again."
        exit 1
    fi
    
    print_success "All dependencies found"
}

# Function to create build directories
create_directories() {
    print_status "Creating build directories..."
    
    mkdir -p "$BUILD_DIR"
    mkdir -p "$ISO_DIR/boot"
    mkdir -p "$KERNEL_DIR"
    mkdir -p "$LIBC_DIR"
    mkdir -p "$COREUTILS_DIR"
    mkdir -p "$SHELL_DIR"
    mkdir -p "$DRIVERS_DIR"
    mkdir -p "$FILESYSTEM_DIR"
    mkdir -p "$BOOT_DIR"
    mkdir -p "$INSTALLER_DIR"
    mkdir -p "$PACKAGE_DIR"
    mkdir -p "$COMPILER_DIR"
    
    print_success "Build directories created"
}

# Function to build kernel
build_kernel() {
    print_status "Building OpenBerlyx kernel..."
    
    cd kernel
    make BUILD_DIR=../$KERNEL_DIR
    cd ..
    
    if [ -f "$KERNEL_DIR/kernel.elf" ]; then
        print_success "Kernel built successfully"
    else
        print_error "Kernel build failed"
        exit 1
    fi
}

# Function to build BerlyxLibC
build_libc() {
    print_status "Building BerlyxLibC..."
    
    cd libc
    make BUILD_DIR=../$LIBC_DIR
    cd ..
    
    if [ -f "$LIBC_DIR/libberlyx.a" ]; then
        print_success "BerlyxLibC built successfully"
    else
        print_error "BerlyxLibC build failed"
        exit 1
    fi
}

# Function to build coreutils
build_coreutils() {
    print_status "Building BerlyxCoreUtils..."
    
    cd coreutils
    make BUILD_DIR=../$COREUTILS_DIR
    cd ..
    
    print_success "BerlyxCoreUtils built successfully"
}

# Function to build shell
build_shell() {
    print_status "Building BerlyxShell..."
    
    cd shell
    make BUILD_DIR=../$SHELL_DIR
    cd ..
    
    if [ -f "$SHELL_DIR/berlyxshell" ]; then
        print_success "BerlyxShell built successfully"
    else
        print_error "BerlyxShell build failed"
        exit 1
    fi
}

# Function to build drivers
build_drivers() {
    print_status "Building device drivers..."
    
    cd drivers
    make BUILD_DIR=../$DRIVERS_DIR
    cd ..
    
    if [ -f "$DRIVERS_DIR/libdrivers.a" ]; then
        print_success "Device drivers built successfully"
    else
        print_error "Device drivers build failed"
        exit 1
    fi
}

# Function to build filesystem
build_filesystem() {
    print_status "Building BerlyxFS..."
    
    cd filesystem
    make BUILD_DIR=../$FILESYSTEM_DIR
    cd ..
    
    if [ -f "$FILESYSTEM_DIR/libberlyxfs.a" ]; then
        print_success "BerlyxFS built successfully"
    else
        print_error "BerlyxFS build failed"
        exit 1
    fi
}

# Function to build installer
build_installer() {
    print_status "Building installer..."
    
    cd installer
    make BUILD_DIR=../$INSTALLER_DIR
    cd ..
    
    if [ -f "$INSTALLER_DIR/berlyxinstaller" ]; then
        print_success "Installer built successfully"
    else
        print_error "Installer build failed"
        exit 1
    fi
}

# Function to build package manager
build_package() {
    print_status "Building package manager..."
    
    cd package
    make BUILD_DIR=../$PACKAGE_DIR
    cd ..
    
    if [ -f "$PACKAGE_DIR/berlyxpkg" ]; then
        print_success "Package manager built successfully"
    else
        print_error "Package manager build failed"
        exit 1
    fi
}

# Function to build compiler
build_compiler() {
    print_status "Building tiny C compiler..."
    
    cd compiler
    make BUILD_DIR=../$COMPILER_DIR
    cd ..
    
    if [ -f "$COMPILER_DIR/berlyxtinyc" ]; then
        print_success "Tiny C compiler built successfully"
    else
        print_error "Tiny C compiler build failed"
        exit 1
    fi
}

# Function to setup boot configuration
setup_boot() {
    print_status "Setting up boot configuration..."
    
    cd boot
    make BUILD_DIR=../$BOOT_DIR
    cd ..
    
    if [ -f "$BOOT_DIR/limine.cfg" ]; then
        print_success "Boot configuration setup successfully"
    else
        print_error "Boot configuration setup failed"
        exit 1
    fi
}

# Function to create initrd
create_initrd() {
    print_status "Creating initial ramdisk..."
    
    # Create initrd directory
    local initrd_dir="$BUILD_DIR/initrd"
    mkdir -p "$initrd_dir"
    
    # Copy coreutils to initrd
    cp "$COREUTILS_DIR"/* "$initrd_dir/" 2>/dev/null || true
    
    # Copy shell to initrd
    cp "$SHELL_DIR/berlyxshell" "$initrd_dir/" 2>/dev/null || true
    
    # Create init script
    cat > "$initrd_dir/init" << 'EOF'
#!/bin/sh
echo "OpenBerlyx Init System Starting..."
echo "Mounting filesystems..."
echo "Starting system services..."
echo "Starting BerlyxShell..."
exec /berlyxshell
EOF
    
    chmod +x "$initrd_dir/init"
    
    # Create initrd archive
    cd "$initrd_dir"
    tar -cf "../initrd.tar" *
    cd ../..
    
    if [ -f "$BUILD_DIR/initrd.tar" ]; then
        print_success "Initial ramdisk created successfully"
    else
        print_error "Initial ramdisk creation failed"
        exit 1
    fi
}

# Function to create ISO
create_iso() {
    print_status "Creating OpenBerlyx ISO..."
    
    # Copy kernel to ISO
    cp "$KERNEL_DIR/kernel.elf" "$ISO_DIR/boot/"
    
    # Copy initrd to ISO
    cp "$BUILD_DIR/initrd.tar" "$ISO_DIR/boot/"
    
    # Copy boot configuration
    cp "$BOOT_DIR/limine.cfg" "$ISO_DIR/"
    
    # Create ISO
    if command -v genisoimage &> /dev/null; then
        genisoimage -b limine-cd.bin -no-emul-boot -boot-load-size 4 -boot-info-table \
            --efi-boot limine-cd-efi.bin -efi-boot-part --efi-boot-image --protective-msdos-label \
            "$ISO_DIR" -o "$BUILD_DIR/openberlyx.iso"
    elif command -v xorriso &> /dev/null; then
        xorriso -as mkisofs -b limine-cd.bin -no-emul-boot -boot-load-size 4 -boot-info-table \
            --efi-boot limine-cd-efi.bin -efi-boot-part --efi-boot-image --protective-msdos-label \
            "$ISO_DIR" -o "$BUILD_DIR/openberlyx.iso"
    else
        print_warning "No ISO creation tool found. Please install genisoimage or xorriso."
        return 1
    fi
    
    if [ -f "$BUILD_DIR/openberlyx.iso" ]; then
        print_success "OpenBerlyx ISO created: $BUILD_DIR/openberlyx.iso"
    else
        print_error "ISO creation failed"
        exit 1
    fi
}

# Function to clean build
clean_build() {
    print_status "Cleaning build artifacts..."
    
    rm -rf "$BUILD_DIR"
    
    # Clean individual components
    cd kernel && make clean && cd ..
    cd libc && make clean && cd ..
    cd coreutils && make clean && cd ..
    cd shell && make clean && cd ..
    cd drivers && make clean && cd ..
    cd filesystem && make clean && cd ..
    cd boot && make clean && cd ..
    
    print_success "Build cleaned"
}

# Function to show help
show_help() {
    echo "OpenBerlyx Build Script"
    echo "Usage: $0 [OPTIONS]"
    echo ""
    echo "Options:"
    echo "  build     Build all components (default)"
    echo "  clean     Clean build artifacts"
    echo "  kernel    Build kernel only"
    echo "  libc      Build BerlyxLibC only"
    echo "  coreutils Build coreutils only"
    echo "  shell     Build shell only"
    echo "  drivers   Build drivers only"
    echo "  filesystem Build filesystem only"
    echo "  iso       Create ISO image"
    echo "  help      Show this help"
    echo ""
    echo "Examples:"
    echo "  $0 build"
    echo "  $0 clean"
    echo "  $0 iso"
}

# Main function
main() {
    local action="${1:-build}"
    
    case "$action" in
        "build")
            check_dependencies
            create_directories
            build_kernel
            build_libc
            build_coreutils
            build_shell
            build_drivers
            build_filesystem
            build_installer
            build_package
            build_compiler
            setup_boot
            create_initrd
            create_iso
            print_success "OpenBerlyx build complete!"
            ;;
        "clean")
            clean_build
            ;;
        "kernel")
            check_dependencies
            create_directories
            build_kernel
            ;;
        "libc")
            check_dependencies
            create_directories
            build_libc
            ;;
        "coreutils")
            check_dependencies
            create_directories
            build_coreutils
            ;;
        "shell")
            check_dependencies
            create_directories
            build_shell
            ;;
        "drivers")
            check_dependencies
            create_directories
            build_drivers
            ;;
        "filesystem")
            check_dependencies
            create_directories
            build_filesystem
            ;;
        "iso")
            create_iso
            ;;
        "help")
            show_help
            ;;
        *)
            print_error "Unknown action: $action"
            show_help
            exit 1
            ;;
    esac
}

# Run main function
main "$@"
