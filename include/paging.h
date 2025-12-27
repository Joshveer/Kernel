#ifndef PAGING_H
#define PAGING_H

#include <stdint.h>

#define PAGE_SIZE 4096
#define PAGE_PRESENT (1 << 0)
#define PAGE_WRITABLE (1 << 1)
#define PAGE_USER (1 << 2)

// Just definitions for the paging functions
void paging_init(void);
void paging_map_page(uint32_t virtual, uint32_t physical, uint32_t flags);
void paging_unmap_page(uint32_t virtual);
uint32_t paging_get_physical(uint32_t virtual);
void* paging_alloc_page(void);
void paging_free_page(void* page);

extern void paging_load_page_directory(uint32_t* pd);
extern void paging_enable(void);

#endif

