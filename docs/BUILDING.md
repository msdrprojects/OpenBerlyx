# Building OpenBerlyx

## Prerequisites

### Required Tools
- GCC (GNU Compiler Collection) 9.0 or later
- NASM (Netwide Assembler) 2.14 or later
- GNU Make 4.0 or later
- Limine Bootloader
- QEMU (for testing)

### Optional Tools
- Git (for version control)
- GDB (for debugging)
- Valgrind (for memory debugging)

## Building the System

### 1. Clone the Repository
```bash
git clone https://github.com/openberlyx/openberlyx.git
cd openberlyx
```

### 2. Build All Components
```bash
make all
```

### 3. Create Bootable ISO
```bash
make iso
```

### 4. Test with QEMU
```bash
qemu-system-x86_64 -cdrom build/openberlyx.iso
```

## Component Building

### Kernel
```bash
make kernel
```

### BerlyxLibC
```bash
make libc
```

### BerlyxCoreUtils
```bash
make coreutils
```

### BerlyxShell
```bash
make shell
```

### Device Drivers
```bash
make drivers
```

### BerlyxFS
```bash
make filesystem
```

## Build Configuration

### Environment Variables
- `CC`: C compiler (default: gcc)
- `AS`: Assembler (default: nasm)
- `LD`: Linker (default: ld)
- `CFLAGS`: C compiler flags
- `LDFLAGS`: Linker flags

### Build Options
- `DEBUG=1`: Enable debug symbols
- `OPTIMIZE=1`: Enable optimizations
- `VERBOSE=1`: Verbose build output

## Cross-Compilation

### For x86_64
```bash
make CC=x86_64-linux-gnu-gcc
```

### For ARM64
```bash
make CC=aarch64-linux-gnu-gcc
```

## Debugging

### Enable Debug Symbols
```bash
make DEBUG=1
```

### Run with GDB
```bash
qemu-system-x86_64 -cdrom build/openberlyx.iso -s -S
gdb build/kernel/kernel.elf
```

## Testing

### Unit Tests
```bash
make test
```

### Integration Tests
```bash
make test-integration
```

### Performance Tests
```bash
make test-performance
```

## Troubleshooting

### Common Issues

#### Build Failures
- Check tool versions
- Verify dependencies
- Check build logs

#### Runtime Issues
- Verify ISO creation
- Check QEMU configuration
- Review kernel logs

#### Memory Issues
- Check heap allocation
- Verify memory management
- Use debugging tools

### Getting Help
- Check documentation
- Review issue tracker
- Join community forums
- Contact developers

## Advanced Building

### Custom Configuration
```bash
make CFLAGS="-O3 -march=native" LDFLAGS="-Wl,--gc-sections"
```

### Parallel Building
```bash
make -j$(nproc)
```

### Clean Build
```bash
make clean && make all
```

## Distribution

### Creating Release
```bash
make release
```

### Package Creation
```bash
make package
```

### Installation
```bash
make install
```
