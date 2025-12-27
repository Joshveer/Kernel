#include <stdint.h>
#include <stddef.h>
#include "keyboard.h"
#include "pic.h"
#include "shell.h"

extern void terminal_writestring(const char* data);
extern void terminal_backspace(void);

#define KEYBOARD_BUFFER_SIZE 256
static char keyboard_buffer[KEYBOARD_BUFFER_SIZE];
static size_t keyboard_buffer_index = 0;

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ __volatile__("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static inline void outb_keyboard(uint16_t port, uint8_t val) {
    __asm__ __volatile__("outb %0, %1" : : "a"(val), "Nd"(port));
}

static const char scancode_to_ascii[128] = {
    0,   27,  '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b', '\t',
    'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', 0,  'a', 's',
    'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0,  '\\', 'z', 'x', 'c', 'v',
    'b', 'n', 'm', ',', '.', '/', 0,  '*', 0,  ' ', 0,  0,  0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0
};

static void keyboard_clear_buffer(void) {
    keyboard_buffer_index = 0;
    keyboard_buffer[0] = '\0';
}

static void process_scancode(uint8_t scancode) {
    if (scancode == 0xE0 || scancode == 0xF0) {
        return;
    }
    if (scancode >= 128) {
        return;
    }
    char ascii = scancode_to_ascii[scancode];
    if (ascii == '\b') {
        if (keyboard_buffer_index > 0) {
            keyboard_buffer_index--;
            keyboard_buffer[keyboard_buffer_index] = '\0';
            terminal_backspace();
        }
    } else if (ascii == '\n') {
        keyboard_buffer[keyboard_buffer_index] = '\0';
        terminal_writestring("\n");
        shell_execute_command(keyboard_buffer);
        keyboard_clear_buffer();
    } else if (ascii != 0) {
        if (keyboard_buffer_index < KEYBOARD_BUFFER_SIZE - 1) {
            keyboard_buffer[keyboard_buffer_index] = ascii;
            keyboard_buffer_index++;
            keyboard_buffer[keyboard_buffer_index] = '\0';
            char str[2] = {ascii, '\0'};
            terminal_writestring(str);
        }
    }
}

void keyboard_handler(void) {
    uint8_t scancode = inb(KEYBOARD_DATA_PORT);
    process_scancode(scancode);
    pic_send_eoi(1);
}

void keyboard_poll(void) {
    uint8_t status = inb(KEYBOARD_STATUS_PORT);
    if (status & 0x01) {
        uint8_t scancode = inb(KEYBOARD_DATA_PORT);
        if (scancode != 0xAA && scancode != 0xFA && scancode != 0xFE) {
            process_scancode(scancode);
        }
    }
}

void keyboard_init(void) {
    uint8_t status;
    uint8_t temp;
    do {
        status = inb(KEYBOARD_STATUS_PORT);
    } while (status & 0x02);
    outb_keyboard(KEYBOARD_DATA_PORT, 0xF4);
    do {
        status = inb(KEYBOARD_STATUS_PORT);
        if (status & 0x01) {
            temp = inb(KEYBOARD_DATA_PORT);
            (void)temp;
        }
    } while (status & 0x02);
    status = inb(KEYBOARD_STATUS_PORT);
    while (status & 0x01) {
        temp = inb(KEYBOARD_DATA_PORT);
        (void)temp;
        status = inb(KEYBOARD_STATUS_PORT);
    }
}
