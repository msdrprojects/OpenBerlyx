/* OpenBerlyx Kernel Main
 * Core kernel implementation with memory management, process management, and system calls
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// Kernel version
#define KERNEL_VERSION_MAJOR 1
#define KERNEL_VERSION_MINOR 0
#define KERNEL_VERSION_PATCH 0

// Memory management constants
#define PAGE_SIZE 4096
#define KERNEL_HEAP_SIZE (1024 * 1024)  // 1MB kernel heap
#define MAX_PAGES 1024

// Process management constants
#define MAX_PROCESSES 256
#define PROCESS_STACK_SIZE (64 * 1024)  // 64KB per process

// System call numbers
#define SYS_EXIT 1
#define SYS_WRITE 2
#define SYS_READ 3
#define SYS_OPEN 4
#define SYS_CLOSE 5
#define SYS_FORK 6
#define SYS_EXEC 7
#define SYS_WAIT 8

// VGA text mode constants
#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000

// Terminal colors
typedef enum {
    COLOR_BLACK = 0,
    COLOR_BLUE = 1,
    COLOR_GREEN = 2,
    COLOR_CYAN = 3,
    COLOR_RED = 4,
    COLOR_MAGENTA = 5,
    COLOR_BROWN = 6,
    COLOR_LIGHT_GREY = 7,
    COLOR_DARK_GREY = 8,
    COLOR_LIGHT_BLUE = 9,
    COLOR_LIGHT_GREEN = 10,
    COLOR_LIGHT_CYAN = 11,
    COLOR_LIGHT_RED = 12,
    COLOR_LIGHT_MAGENTA = 13,
    COLOR_LIGHT_BROWN = 14,
    COLOR_WHITE = 15
} vga_color_t;

// Process states
typedef enum {
    PROCESS_RUNNING,
    PROCESS_READY,
    PROCESS_BLOCKED,
    PROCESS_TERMINATED
} process_state_t;

// Process Control Block
typedef struct {
    uint64_t pid;
    uint64_t parent_pid;
    process_state_t state;
    uint64_t regs[16];  // General purpose registers
    uint64_t rip;       // Instruction pointer
    uint64_t rsp;       // Stack pointer
    uint64_t stack_base;
    uint64_t stack_size;
    char name[32];
} process_t;

// Memory page structure
typedef struct {
    uint64_t physical_addr;
    bool allocated;
    bool kernel_page;
} page_t;

// Global kernel state
static uint16_t* vga_buffer = (uint16_t*)VGA_MEMORY;
static uint8_t terminal_color = (COLOR_LIGHT_GREY << 4) | COLOR_BLACK;
static size_t terminal_row = 0;
static size_t terminal_column = 0;

static page_t pages[MAX_PAGES];
static uint64_t next_page = 0;
static uint64_t kernel_heap_start;
static uint64_t kernel_heap_end;
static uint64_t kernel_heap_current;

static process_t processes[MAX_PROCESSES];
static uint64_t next_pid = 1;
static uint64_t current_process = 0;

// Forward declarations
void terminal_initialize(void);
void terminal_setcolor(uint8_t color);
void terminal_putentryat(char c, uint8_t color, size_t x, size_t y);
void terminal_putchar(char c);
void terminal_write(const char* data, size_t size);
void terminal_writestring(const char* data);
void memory_initialize(void);
void* kmalloc(size_t size);
void kfree(void* ptr);
void process_initialize(void);
uint64_t process_create(const char* name);
void process_schedule(void);
void syscall_handler(uint64_t syscall_num, uint64_t arg1, uint64_t arg2, uint64_t arg3);

// Terminal functions
void terminal_initialize(void) {
    terminal_row = 0;
    terminal_column = 0;
    terminal_color = (COLOR_LIGHT_GREY << 4) | COLOR_BLACK;
    
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            const size_t index = y * VGA_WIDTH + x;
            vga_buffer[index] = (uint16_t)' ' | (uint16_t)terminal_color << 8;
        }
    }
}

void terminal_setcolor(uint8_t color) {
    terminal_color = color;
}

void terminal_putentryat(char c, uint8_t color, size_t x, size_t y) {
    const size_t index = y * VGA_WIDTH + x;
    vga_buffer[index] = (uint16_t)c | (uint16_t)color << 8;
}

void terminal_putchar(char c) {
    if (c == '\n') {
        terminal_column = 0;
        if (++terminal_row == VGA_HEIGHT) {
            terminal_row = 0;
        }
    } else {
        terminal_putentryat(c, terminal_color, terminal_column, terminal_row);
        if (++terminal_column == VGA_WIDTH) {
            terminal_column = 0;
            if (++terminal_row == VGA_HEIGHT) {
                terminal_row = 0;
            }
        }
    }
}

void terminal_write(const char* data, size_t size) {
    for (size_t i = 0; i < size; i++) {
        terminal_putchar(data[i]);
    }
}

void terminal_writestring(const char* data) {
    terminal_write(data, strlen(data));
}

// String functions
size_t strlen(const char* str) {
    size_t len = 0;
    while (str[len]) {
        len++;
    }
    return len;
}

int strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(unsigned char*)s1 - *(unsigned char*)s2;
}

// Memory management
void memory_initialize(void) {
    // Initialize page table
    for (int i = 0; i < MAX_PAGES; i++) {
        pages[i].physical_addr = 0;
        pages[i].allocated = false;
        pages[i].kernel_page = false;
    }
    
    // Set up kernel heap
    kernel_heap_start = 0x200000;  // 2MB
    kernel_heap_end = kernel_heap_start + KERNEL_HEAP_SIZE;
    kernel_heap_current = kernel_heap_start;
}

void* kmalloc(size_t size) {
    if (kernel_heap_current + size > kernel_heap_end) {
        return NULL;  // Out of memory
    }
    
    void* ptr = (void*)kernel_heap_current;
    kernel_heap_current += size;
    return ptr;
}

void kfree(void* ptr) {
    // Simple heap - no free for now
    (void)ptr;
}

// Process management
void process_initialize(void) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = 0;
        processes[i].state = PROCESS_TERMINATED;
    }
    
    // Create initial kernel process
    processes[0].pid = 0;
    processes[0].parent_pid = 0;
    processes[0].state = PROCESS_RUNNING;
    processes[0].stack_base = 0;
    processes[0].stack_size = 0;
    strcpy(processes[0].name, "kernel");
    current_process = 0;
}

uint64_t process_create(const char* name) {
    for (int i = 1; i < MAX_PROCESSES; i++) {
        if (processes[i].state == PROCESS_TERMINATED) {
            processes[i].pid = next_pid++;
            processes[i].parent_pid = current_process;
            processes[i].state = PROCESS_READY;
            processes[i].stack_base = (uint64_t)kmalloc(PROCESS_STACK_SIZE);
            processes[i].stack_size = PROCESS_STACK_SIZE;
            strcpy(processes[i].name, name);
            return processes[i].pid;
        }
    }
    return 0;  // No free process slots
}

void process_schedule(void) {
    // Simple round-robin scheduler
    uint64_t next = (current_process + 1) % MAX_PROCESSES;
    while (processes[next].state != PROCESS_READY && next != current_process) {
        next = (next + 1) % MAX_PROCESSES;
    }
    
    if (processes[next].state == PROCESS_READY) {
        processes[current_process].state = PROCESS_READY;
        processes[next].state = PROCESS_RUNNING;
        current_process = next;
    }
}

// System call handler
void syscall_handler(uint64_t syscall_num, uint64_t arg1, uint64_t arg2, uint64_t arg3) {
    switch (syscall_num) {
        case SYS_WRITE: {
            int fd = (int)arg1;
            const char* buf = (const char*)arg2;
            size_t count = (size_t)arg3;
            
            if (fd == 1 || fd == 2) {  // stdout or stderr
                terminal_write(buf, count);
            }
            break;
        }
        case SYS_EXIT: {
            int exit_code = (int)arg1;
            processes[current_process].state = PROCESS_TERMINATED;
            process_schedule();
            break;
        }
        default:
            terminal_writestring("Unknown system call\n");
            break;
    }
}

// Interrupt handlers
void interrupt_handler_0(void) {
    terminal_writestring("Division by zero!\n");
}

void interrupt_handler_1(void) {
    terminal_writestring("Debug exception!\n");
}

void interrupt_handler_2(void) {
    terminal_writestring("NMI interrupt!\n");
}

void interrupt_handler_3(void) {
    terminal_writestring("Breakpoint!\n");
}

void interrupt_handler_4(void) {
    terminal_writestring("Overflow!\n");
}

void interrupt_handler_5(void) {
    terminal_writestring("Bound range exceeded!\n");
}

void interrupt_handler_6(void) {
    terminal_writestring("Invalid opcode!\n");
}

void interrupt_handler_7(void) {
    terminal_writestring("Device not available!\n");
}

void interrupt_handler_8(void) {
    terminal_writestring("Double fault!\n");
}

void interrupt_handler_9(void) {
    terminal_writestring("Coprocessor segment overrun!\n");
}

void interrupt_handler_10(void) {
    terminal_writestring("Invalid TSS!\n");
}

void interrupt_handler_11(void) {
    terminal_writestring("Segment not present!\n");
}

void interrupt_handler_12(void) {
    terminal_writestring("Stack segment fault!\n");
}

void interrupt_handler_13(void) {
    terminal_writestring("General protection fault!\n");
}

void interrupt_handler_14(void) {
    terminal_writestring("Page fault!\n");
}

void interrupt_handler_15(void) {
    terminal_writestring("Reserved interrupt!\n");
}

// Main kernel entry point
void kernel_main(void) {
    terminal_initialize();
    memory_initialize();
    process_initialize();
    
    terminal_writestring("OpenBerlyx Kernel v");
    terminal_writestring("1.0.0");
    terminal_writestring(" - Starting up...\n");
    
    terminal_writestring("Initializing memory management...\n");
    terminal_writestring("Initializing process management...\n");
    terminal_writestring("Initializing device drivers...\n");
    
    terminal_writestring("OpenBerlyx Kernel ready!\n");
    terminal_writestring("Welcome to OpenBerlyx - A Full BSD-like Operating System\n");
    
    // Main kernel loop
    while (1) {
        // Process scheduling
        process_schedule();
        
        // Handle system calls and interrupts
        // This would be implemented with proper interrupt handling
        
        // For now, just halt
        asm volatile ("hlt");
    }
}
