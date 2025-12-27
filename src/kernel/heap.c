#include <stdint.h>
#include <stddef.h>
#include "heap.h"

typedef struct heap_block {
    struct heap_block* next;
    size_t size;
    uint8_t free;
} heap_block_t;

static heap_block_t* heap_start = (heap_block_t*)HEAP_START;
static int heap_initialized = 0;

static void* heap_alloc_block(size_t size) {
    heap_block_t* current = heap_start;
    
    while (current != NULL) {
        if (current->free && current->size >= size) {
            if (current->size >= size + sizeof(heap_block_t) + 4) {
                heap_block_t* new_block = (heap_block_t*)((uint8_t*)current + sizeof(heap_block_t) + size);
                new_block->next = current->next;
                new_block->size = current->size - size - sizeof(heap_block_t);
                new_block->free = 1;
                current->next = new_block;
                current->size = size;
            }
            current->free = 0;
            return (void*)((uint8_t*)current + sizeof(heap_block_t));
        }
        current = current->next;
    }
    
    return NULL;
}

static void heap_merge_free(void) {
    heap_block_t* current = heap_start;
    while (current != NULL && current->next != NULL) {
        if (current->free && current->next->free) {
            current->size += sizeof(heap_block_t) + current->next->size;
            current->next = current->next->next;
        } else {
            current = current->next;
        }
    }
}

void heap_init(void) {
    if (heap_initialized) return;
    
    heap_start->next = NULL;
    heap_start->size = HEAP_SIZE - sizeof(heap_block_t);
    heap_start->free = 1;
    heap_initialized = 1;
}

void* kmalloc(size_t size) {
    if (!heap_initialized) {
        heap_init();
    }
    
    if (size == 0) return NULL;
    
    size = (size + 3) & ~3;
    
    void* ptr = heap_alloc_block(size);
    if (ptr == NULL) {
        heap_merge_free();
        ptr = heap_alloc_block(size);
    }
    
    return ptr;
}

void kfree(void* ptr) {
    if (ptr == NULL) return;
    
    heap_block_t* block = (heap_block_t*)((uint8_t*)ptr - sizeof(heap_block_t));
    block->free = 1;
    heap_merge_free();
}

