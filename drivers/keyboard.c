/* OpenBerlyx Keyboard Driver
 * PS/2 keyboard driver for OpenBerlyx
 */

#include <stdint.h>
#include <stdbool.h>

// Keyboard constants
#define KEYBOARD_DATA_PORT 0x60
#define KEYBOARD_STATUS_PORT 0x64
#define KEYBOARD_COMMAND_PORT 0x64

// Key codes
#define KEY_ESC 0x01
#define KEY_ENTER 0x1C
#define KEY_BACKSPACE 0x0E
#define KEY_TAB 0x0F
#define KEY_SPACE 0x39
#define KEY_LSHIFT 0x2A
#define KEY_RSHIFT 0x36
#define KEY_CTRL 0x1D
#define KEY_ALT 0x38
#define KEY_CAPS_LOCK 0x3A
#define KEY_F1 0x3B
#define KEY_F2 0x3C
#define KEY_F3 0x3D
#define KEY_F4 0x3E
#define KEY_F5 0x3F
#define KEY_F6 0x40
#define KEY_F7 0x41
#define KEY_F8 0x42
#define KEY_F9 0x43
#define KEY_F10 0x44
#define KEY_F11 0x57
#define KEY_F12 0x58

// Keyboard state
static bool keyboard_initialized = false;
static bool shift_pressed = false;
#define KEYBOARD_BUFFER_SIZE 256
static char keyboard_buffer[KEYBOARD_BUFFER_SIZE];
static size_t keyboard_buffer_head = 0;
static size_t keyboard_buffer_tail = 0;

// Key mapping tables
static const char keymap_lowercase[128] = {
    0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', 0, 0,
    'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', 0, 0,
    'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\',
    'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, 0, 0, ' '
};

static const char keymap_uppercase[128] = {
    0, 0, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', 0, 0,
    'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', 0, 0,
    'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~', 0, '|',
    'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0, 0, 0, ' '
};

// Forward declarations
void keyboard_initialize(void);
void keyboard_interrupt_handler(void);
char keyboard_getchar(void);
bool keyboard_has_data(void);
void keyboard_clear_buffer(void);
uint8_t keyboard_read_status(void);
void keyboard_wait_for_input(void);
void keyboard_send_command(uint8_t command);

// Initialize keyboard driver
void keyboard_initialize(void) {
    keyboard_initialized = true;
    keyboard_buffer_head = 0;
    keyboard_buffer_tail = 0;
    shift_pressed = false;
    
    // Enable keyboard interrupts
    keyboard_send_command(0xAE);  // Enable keyboard
}

// Keyboard interrupt handler
void keyboard_interrupt_handler(void) {
    if (!keyboard_initialized) {
        return;
    }
    
    uint8_t scancode = keyboard_read_status();
    
    // Handle key press/release
    if (scancode & 0x80) {
        // Key released
        uint8_t key = scancode & 0x7F;
        if (key == KEY_LSHIFT || key == KEY_RSHIFT) {
            shift_pressed = false;
        }
    } else {
        // Key pressed
        uint8_t key = scancode;
        
        if (key == KEY_LSHIFT || key == KEY_RSHIFT) {
            shift_pressed = true;
        } else if (key == KEY_ENTER) {
            keyboard_buffer[keyboard_buffer_tail] = '\n';
            keyboard_buffer_tail = (keyboard_buffer_tail + 1) % KEYBOARD_BUFFER_SIZE;
        } else if (key == KEY_BACKSPACE) {
            keyboard_buffer[keyboard_buffer_tail] = '\b';
            keyboard_buffer_tail = (keyboard_buffer_tail + 1) % KEYBOARD_BUFFER_SIZE;
        } else if (key == KEY_TAB) {
            keyboard_buffer[keyboard_buffer_tail] = '\t';
            keyboard_buffer_tail = (keyboard_buffer_tail + 1) % KEYBOARD_BUFFER_SIZE;
        } else if (key < 128) {
            char character;
            if (shift_pressed) {
                character = keymap_uppercase[key];
            } else {
                character = keymap_lowercase[key];
            }
            
            if (character != 0) {
                keyboard_buffer[keyboard_buffer_tail] = character;
                keyboard_buffer_tail = (keyboard_buffer_tail + 1) % KEYBOARD_BUFFER_SIZE;
            }
        }
    }
}

// Get character from keyboard buffer
char keyboard_getchar(void) {
    if (!keyboard_initialized) {
        return 0;
    }
    
    if (keyboard_buffer_head == keyboard_buffer_tail) {
        return 0;  // No data available
    }
    
    char c = keyboard_buffer[keyboard_buffer_head];
    keyboard_buffer_head = (keyboard_buffer_head + 1) % KEYBOARD_BUFFER_SIZE;
    return c;
}

// Check if keyboard has data
bool keyboard_has_data(void) {
    return keyboard_initialized && (keyboard_buffer_head != keyboard_buffer_tail);
}

// Clear keyboard buffer
void keyboard_clear_buffer(void) {
    keyboard_buffer_head = keyboard_buffer_tail;
}

// Read keyboard status
uint8_t keyboard_read_status(void) {
    return inb(KEYBOARD_DATA_PORT);
}

// Wait for keyboard input
void keyboard_wait_for_input(void) {
    while (!keyboard_has_data()) {
        // Wait for input
    }
}

// Send command to keyboard
void keyboard_send_command(uint8_t command) {
    keyboard_wait_for_input();
    outb(KEYBOARD_COMMAND_PORT, command);
}

// Inline assembly functions
static inline uint8_t inb(uint16_t port) {
    uint8_t value;
    asm volatile ("inb %1, %0" : "=a" (value) : "Nd" (port));
    return value;
}

static inline void outb(uint16_t port, uint8_t value) {
    asm volatile ("outb %0, %1" : : "a" (value), "Nd" (port));
}
