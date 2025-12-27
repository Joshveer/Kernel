#ifndef GDT_H
#define GDT_H

#include <stdint.h>

struct gdt_entry {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t  base_middle;
    uint8_t  access;
    uint8_t  granularity;
    uint8_t  base_high;
} __attribute__((packed));

struct gdt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

#define GDT_ACCESS_PRESENT     (1 << 7)
#define GDT_ACCESS_RING0      (0 << 5)
#define GDT_ACCESS_RING3      (3 << 5)
#define GDT_ACCESS_CODE_DATA  (1 << 4)
#define GDT_ACCESS_EXECUTABLE (1 << 3)
#define GDT_ACCESS_DIRECTION  (1 << 2)
#define GDT_ACCESS_CONFORMING (1 << 2)
#define GDT_ACCESS_READABLE   (1 << 1)
#define GDT_ACCESS_WRITABLE   (1 << 1)
#define GDT_ACCESS_ACCESSED   (1 << 0)

#define GDT_GRANULARITY_4K    (1 << 7)
#define GDT_GRANULARITY_32BIT (1 << 6)
#define GDT_GRANULARITY_64BIT (1 << 5)

void gdt_init(void);
void gdt_set_entry(int index, uint32_t base, uint32_t limit, uint8_t access, uint8_t granularity);

extern void gdt_flush(uint32_t gdt_ptr);

#endif
