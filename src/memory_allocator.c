/* memory_allocator.c — Memory Allocator implementation
 *
 * Implement the functions below. Each function has a description in
 * the header file (include/memory_allocator.h).
 *
 * Suggested implementation order:
 *   1. allocator_init — set up one big free block
 *   2. my_malloc — first-fit search + block splitting
 *   3. my_free — mark free + coalesce adjacent blocks
 *   4. Query functions (bytes_allocated, active_allocations, etc.)
 *   5. is_valid_pointer / heap_dump
 *
 * Key insight: Each block has a BlockHeader immediately before the usable data.
 * my_malloc returns a pointer AFTER the header. my_free recovers the header by
 * subtracting sizeof(BlockHeader) from the pointer.
 */

#include "memory_allocator.h"
#include <stdio.h>
#include <string.h>

void allocator_init(Allocator* alloc) {
    /* TODO: Initialize heap with one large free block */
    (void)alloc;
}

void* my_malloc(Allocator* alloc, size_t size) {
    /* TODO: First-fit allocation with optional splitting */
    (void)alloc;
    (void)size;
    return NULL;
}

int my_free(Allocator* alloc, void* ptr) {
    /* TODO: Mark as free, coalesce adjacent free blocks */
    (void)alloc;
    (void)ptr;
    return -1;
}

size_t bytes_allocated(const Allocator* alloc) {
    /* TODO: Sum of all active allocation sizes */
    (void)alloc;
    return 0;
}

int active_allocations(const Allocator* alloc) {
    /* TODO: Count of non-free blocks */
    (void)alloc;
    return 0;
}

size_t largest_free_block(const Allocator* alloc) {
    /* TODO: Largest contiguous free block */
    (void)alloc;
    return 0;
}

size_t total_free_space(const Allocator* alloc) {
    /* TODO: Sum of all free block sizes */
    (void)alloc;
    return 0;
}

int free_block_count(const Allocator* alloc) {
    /* TODO: Count of free blocks */
    (void)alloc;
    return 0;
}

bool is_valid_pointer(const Allocator* alloc, const void* ptr) {
    /* TODO: Check if ptr is a valid active allocation */
    (void)alloc;
    (void)ptr;
    return false;
}

void heap_dump(const Allocator* alloc) {
    /* TODO: Print heap map */
    (void)alloc;
}
