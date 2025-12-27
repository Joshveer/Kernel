#include <stdint.h>
#include <stddef.h>
#include "paging.h"

static uint32_t page_directory[1024] __attribute__((aligned(4096)));
static uint32_t first_page_table[1024] __attribute__((aligned(4096)));
static uint32_t next_free_page = 0x400000;

extern void paging_load_page_directory(uint32_t* pd);
extern void paging_enable(void);

void paging_init(void) {
    for (int i = 0; i < 1024; i++) {
        page_directory[i] = 0x00000002;
    }
    
    for (int i = 0; i < 1024; i++) {
        first_page_table[i] = 0x00000002;
    }
    
    page_directory[0] = ((uint32_t)first_page_table) | PAGE_PRESENT | PAGE_WRITABLE;
    
    for (int i = 1; i < 1024; i++) {
        page_directory[i] = 0x00000002;
    }
    
    for (uint32_t i = 0; i < 0x400000; i += PAGE_SIZE) {
        first_page_table[i / PAGE_SIZE] = i | PAGE_PRESENT | PAGE_WRITABLE;
    }
    
    paging_load_page_directory(page_directory);
    paging_enable();
}

void paging_map_page(uint32_t virtual, uint32_t physical, uint32_t flags) {
    uint32_t pd_index = virtual >> 22;
    uint32_t pt_index = (virtual >> 12) & 0x3FF;
    
    if ((page_directory[pd_index] & PAGE_PRESENT) == 0) {
        return;
    }
    
    uint32_t* page_table = (uint32_t*)(page_directory[pd_index] & 0xFFFFF000);
    page_table[pt_index] = (physical & 0xFFFFF000) | (flags & 0xFFF);
    
    __asm__ __volatile__("invlpg (%0)" : : "r"(virtual) : "memory");
}

void paging_unmap_page(uint32_t virtual) {
    uint32_t pd_index = virtual >> 22;
    uint32_t pt_index = (virtual >> 12) & 0x3FF;
    
    if ((page_directory[pd_index] & PAGE_PRESENT) == 0) {
        return;
    }
    
    uint32_t* page_table = (uint32_t*)(page_directory[pd_index] & 0xFFFFF000);
    page_table[pt_index] = 0x00000002;
    
    __asm__ __volatile__("invlpg (%0)" : : "r"(virtual) : "memory");
}

uint32_t paging_get_physical(uint32_t virtual) {
    uint32_t pd_index = virtual >> 22;
    uint32_t pt_index = (virtual >> 12) & 0x3FF;
    
    if ((page_directory[pd_index] & PAGE_PRESENT) == 0) {
        return 0;
    }
    
    uint32_t* page_table = (uint32_t*)(page_directory[pd_index] & 0xFFFFF000);
    return page_table[pt_index] & 0xFFFFF000;
}

void* paging_alloc_page(void) {
    void* page = (void*)next_free_page;
    next_free_page += PAGE_SIZE;
    
    for (uint32_t i = 0; i < PAGE_SIZE; i += 4) {
        *((uint32_t*)((uint8_t*)page + i)) = 0;
    }
    
    return page;
}

void paging_free_page(void* page) {
    for (uint32_t i = 0; i < PAGE_SIZE; i += 4) {
        *((uint32_t*)((uint8_t*)page + i)) = 0;
    }
}

