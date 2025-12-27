#ifndef HEAP_H
#define HEAP_H

#include <stdint.h>
#include <stddef.h>

#define HEAP_START 0x200000
#define HEAP_SIZE 0x100000

void heap_init(void);
void* kmalloc(size_t size);
void kfree(void* ptr);

#endif

