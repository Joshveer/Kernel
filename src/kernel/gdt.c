#include <stdint.h>
#include "gdt.h"

#define GDT_ENTRIES 5
static struct gdt_entry gdt[GDT_ENTRIES];
static struct gdt_ptr gdt_ptr;

void gdt_set_entry(int index, uint32_t base, uint32_t limit, uint8_t access, uint8_t granularity) {
    gdt[index].limit_low = (limit & 0xFFFF);
    gdt[index].base_low = (base & 0xFFFF);
    gdt[index].base_middle = (base >> 16) & 0xFF;
    gdt[index].access = access;
    gdt[index].granularity = (granularity & 0xF0) | ((limit >> 16) & 0x0F);
    gdt[index].base_high = (base >> 24) & 0xFF;
}

void gdt_init(void) {
    gdt_ptr.limit = (sizeof(struct gdt_entry) * GDT_ENTRIES) - 1;
    gdt_ptr.base = (uint32_t) &gdt;
    gdt_set_entry(0, 0, 0, 0, 0);
    gdt_set_entry(1, 0x00000000, 0xFFFFFFFF,
                   GDT_ACCESS_PRESENT | GDT_ACCESS_RING0 | GDT_ACCESS_CODE_DATA | GDT_ACCESS_EXECUTABLE | GDT_ACCESS_READABLE,
                   GDT_GRANULARITY_4K | GDT_GRANULARITY_32BIT);
    gdt_set_entry(2, 0x00000000, 0xFFFFFFFF,
                   GDT_ACCESS_PRESENT | GDT_ACCESS_RING0 | GDT_ACCESS_CODE_DATA | GDT_ACCESS_WRITABLE,
                   GDT_GRANULARITY_4K | GDT_GRANULARITY_32BIT);
    gdt_set_entry(3, 0x00000000, 0xFFFFFFFF,
                   GDT_ACCESS_PRESENT | GDT_ACCESS_RING3 | GDT_ACCESS_CODE_DATA | GDT_ACCESS_EXECUTABLE | GDT_ACCESS_READABLE,
                   GDT_GRANULARITY_4K | GDT_GRANULARITY_32BIT);
    gdt_set_entry(4, 0x00000000, 0xFFFFFFFF,
                   GDT_ACCESS_PRESENT | GDT_ACCESS_RING3 | GDT_ACCESS_CODE_DATA | GDT_ACCESS_WRITABLE,
                   GDT_GRANULARITY_4K | GDT_GRANULARITY_32BIT);
    gdt_flush((uint32_t) &gdt_ptr);
}
