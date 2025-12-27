#include <stdint.h>
#include "isr.h"
#include "keyboard.h"
#include "pic.h"
#include "timer.h"

extern void terminal_writestring(const char* data);

void isr_handler(registers_t* regs) {
    if (regs->int_no >= 32 && regs->int_no <= 47) {
        if (regs->int_no == 32) {
            timer_handler();
            pic_send_eoi(0);
            return;
        }
        if (regs->int_no == 33) {
            keyboard_handler();
            return;
        }
        pic_send_eoi(regs->int_no - 32);
        return;
    }
    terminal_writestring("Received Interrupt: ");
    char num_str[12];
    char* num_ptr = num_str + 11;
    *num_ptr = '\0';
    uint32_t num = regs->int_no;
    if (num == 0) {
        num_ptr--;
        *num_ptr = '0';
    } else {
        while (num > 0) {
            num_ptr--;
            *num_ptr = '0' + (num % 10);
            num /= 10;
        }
    }
    terminal_writestring(num_ptr);
    terminal_writestring("\n");
    while (1) {
        __asm__ __volatile__("cli; hlt");
    }
}
