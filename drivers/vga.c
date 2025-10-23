/* OpenBerlyx VGA Driver
 * VGA text mode driver for OpenBerlyx
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>

// VGA constants
#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000

// VGA colors
typedef enum {
    VGA_COLOR_BLACK = 0,
    VGA_COLOR_BLUE = 1,
    VGA_COLOR_GREEN = 2,
    VGA_COLOR_CYAN = 3,
    VGA_COLOR_RED = 4,
    VGA_COLOR_MAGENTA = 5,
    VGA_COLOR_BROWN = 6,
    VGA_COLOR_LIGHT_GREY = 7,
    VGA_COLOR_DARK_GREY = 8,
    VGA_COLOR_LIGHT_BLUE = 9,
    VGA_COLOR_LIGHT_GREEN = 10,
    VGA_COLOR_LIGHT_CYAN = 11,
    VGA_COLOR_LIGHT_RED = 12,
    VGA_COLOR_LIGHT_MAGENTA = 13,
    VGA_COLOR_LIGHT_BROWN = 14,
    VGA_COLOR_WHITE = 15
} vga_color_t;

// VGA entry structure
typedef struct {
    uint8_t character;
    uint8_t color;
} vga_entry_t;

// VGA driver state
static uint16_t* vga_buffer = (uint16_t*)VGA_MEMORY;
static uint8_t vga_color = (VGA_COLOR_LIGHT_GREY << 4) | VGA_COLOR_BLACK;
static size_t vga_row = 0;
static size_t vga_column = 0;
static bool vga_initialized = false;

// Forward declarations
void vga_initialize(void);
void vga_setcolor(uint8_t color);
uint8_t vga_entry_color(vga_color_t fg, vga_color_t bg);
uint16_t vga_entry(unsigned char uc, uint8_t color);
void vga_putentryat(char c, uint8_t color, size_t x, size_t y);
void vga_putchar(char c);
void vga_write(const char* data, size_t size);
void vga_writestring(const char* data);
void vga_clear(void);
void vga_scroll(void);
void vga_setcursor(size_t x, size_t y);
void vga_getcursor(size_t* x, size_t* y);

// Initialize VGA driver
void vga_initialize(void) {
    vga_row = 0;
    vga_column = 0;
    vga_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
    vga_initialized = true;
    
    // Clear screen
    vga_clear();
}

// Set VGA color
void vga_setcolor(uint8_t color) {
    vga_color = color;
}

// Create VGA color entry
uint8_t vga_entry_color(vga_color_t fg, vga_color_t bg) {
    return fg | bg << 4;
}

// Create VGA entry
uint16_t vga_entry(unsigned char uc, uint8_t color) {
    return (uint16_t)uc | (uint16_t)color << 8;
}

// Put character at specific position
void vga_putentryat(char c, uint8_t color, size_t x, size_t y) {
    if (x < VGA_WIDTH && y < VGA_HEIGHT) {
        const size_t index = y * VGA_WIDTH + x;
        vga_buffer[index] = vga_entry(c, color);
    }
}

// Put character at current position
void vga_putchar(char c) {
    if (!vga_initialized) {
        vga_initialize();
    }
    
    if (c == '\n') {
        vga_column = 0;
        if (++vga_row == VGA_HEIGHT) {
            vga_scroll();
        }
    } else if (c == '\r') {
        vga_column = 0;
    } else if (c == '\t') {
        vga_column = (vga_column + 8) & ~7;
        if (vga_column >= VGA_WIDTH) {
            vga_column = 0;
            if (++vga_row == VGA_HEIGHT) {
                vga_scroll();
            }
        }
    } else if (c == '\b') {
        if (vga_column > 0) {
            vga_column--;
        } else if (vga_row > 0) {
            vga_row--;
            vga_column = VGA_WIDTH - 1;
        }
        vga_putentryat(' ', vga_color, vga_column, vga_row);
    } else {
        vga_putentryat(c, vga_color, vga_column, vga_row);
        if (++vga_column == VGA_WIDTH) {
            vga_column = 0;
            if (++vga_row == VGA_HEIGHT) {
                vga_scroll();
            }
        }
    }
}

// Write data to VGA
void vga_write(const char* data, size_t size) {
    for (size_t i = 0; i < size; i++) {
        vga_putchar(data[i]);
    }
}

// Write string to VGA
void vga_writestring(const char* data) {
    vga_write(data, strlen(data));
}

// Clear VGA screen
void vga_clear(void) {
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            const size_t index = y * VGA_WIDTH + x;
            vga_buffer[index] = vga_entry(' ', vga_color);
        }
    }
    vga_row = 0;
    vga_column = 0;
}

// Scroll VGA screen
void vga_scroll(void) {
    // Move all lines up
    for (size_t y = 0; y < VGA_HEIGHT - 1; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            const size_t index = y * VGA_WIDTH + x;
            const size_t next_index = (y + 1) * VGA_WIDTH + x;
            vga_buffer[index] = vga_buffer[next_index];
        }
    }
    
    // Clear bottom line
    for (size_t x = 0; x < VGA_WIDTH; x++) {
        const size_t index = (VGA_HEIGHT - 1) * VGA_WIDTH + x;
        vga_buffer[index] = vga_entry(' ', vga_color);
    }
    
    vga_row = VGA_HEIGHT - 1;
}

// Set cursor position
void vga_setcursor(size_t x, size_t y) {
    if (x < VGA_WIDTH && y < VGA_HEIGHT) {
        vga_column = x;
        vga_row = y;
    }
}

// Get cursor position
void vga_getcursor(size_t* x, size_t* y) {
    if (x) *x = vga_column;
    if (y) *y = vga_row;
}

// VGA driver interface
typedef struct {
    void (*initialize)(void);
    void (*putchar)(char c);
    void (*write)(const char* data, size_t size);
    void (*writestring)(const char* data);
    void (*clear)(void);
    void (*setcolor)(uint8_t color);
    void (*setcursor)(size_t x, size_t y);
    void (*getcursor)(size_t* x, size_t* y);
} vga_driver_t;

// VGA driver instance
static vga_driver_t vga_driver = {
    .initialize = vga_initialize,
    .putchar = vga_putchar,
    .write = vga_write,
    .writestring = vga_writestring,
    .clear = vga_clear,
    .setcolor = vga_setcolor,
    .setcursor = vga_setcursor,
    .getcursor = vga_getcursor
};

// Get VGA driver
vga_driver_t* vga_get_driver(void) {
    return &vga_driver;
}
