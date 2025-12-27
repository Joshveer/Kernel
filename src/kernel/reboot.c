#include <stdint.h>
#include "reboot.h"

extern void terminal_writestring(const char* data);

void reboot(void) {
    uint8_t good = 0x02;
    while (good & 0x02) {
        __asm__ __volatile__("inb $0x64, %0" : "=a"(good) : : "memory");
    }
    __asm__ __volatile__("outb %0, $0x64" : : "a"((uint8_t)0xFE) : "memory");
    while (1) {
        __asm__ __volatile__("cli; hlt");
    }
}

void shutdown(void) {
    __asm__ __volatile__("cli");
    terminal_writestring("Shutting down...\n");
    __asm__ __volatile__("outb %0, $0xf4" : : "a"((uint8_t)0x00) : "memory");
    terminal_writestring("System halted. Press Ctrl+Alt+Q to exit QEMU.\n");
    while (1) {
        __asm__ __volatile__("hlt");
    }
}
