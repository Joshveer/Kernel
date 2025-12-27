#ifndef IDT_H
#define IDT_H

#include <stdint.h>

struct idt_entry {
    uint16_t base_low;
    uint16_t selector;
    uint8_t  always0;
    uint8_t  flags;
    uint16_t base_high;
} __attribute__((packed));

struct idt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

#define IDT_FLAG_PRESENT     (1 << 7)
#define IDT_FLAG_RING0      (0 << 5)
#define IDT_FLAG_RING3      (3 << 5)
#define IDT_FLAG_INTERRUPT  0x0E
#define IDT_FLAG_TRAP       0x0F

#define IDT_ENTRIES 256

void idt_init(void);
void idt_set_gate(uint8_t num, uint32_t base, uint16_t selector, uint8_t flags);

extern void idt_load(uint32_t idt_ptr);

#endif
