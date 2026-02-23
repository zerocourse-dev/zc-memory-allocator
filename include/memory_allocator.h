/* memory_allocator.h — Memory Allocator (OS Project 3)
 *
 * A simplified malloc/free implementation using a fixed-size heap
 * with a free list and first-fit allocation strategy.
 */

#ifndef MEMORY_ALLOCATOR_H
#define MEMORY_ALLOCATOR_H

#include <stddef.h>
#include <stdbool.h>

/* ── Configuration ── */
#define HEAP_SIZE (64 * 1024)  /* 64 KB heap */

/* ── Block header (stored before each allocation) ── */
typedef struct BlockHeader {
    size_t               size;   /* Size of usable data (excludes header) */
    bool                 free;   /* True if block is free */
    struct BlockHeader*  next;   /* Next block in the list (sequential order) */
} BlockHeader;

/* ── Allocator state ── */
typedef struct {
    char          heap[HEAP_SIZE];  /* The backing memory */
    BlockHeader*  head;             /* First block in the list */
    size_t        total_allocated;  /* Total bytes currently allocated */
    int           alloc_count;      /* Number of active allocations */
    int           free_count;       /* Number of times my_free has been called */
} Allocator;

/* ── Lifecycle ── */

/* Initialize the allocator.
 * Sets up the heap with a single large free block.
 */
void allocator_init(Allocator* alloc);

/* ── Core operations ── */

/* Allocate size bytes from the heap.
 * Uses first-fit: finds the first free block large enough.
 * If the block is significantly larger than needed, splits it.
 * Returns a pointer to usable memory (after the header), or NULL if no fit.
 *
 * Example:
 *   void* p = my_malloc(alloc, 100);  // Allocates 100 bytes
 */
void* my_malloc(Allocator* alloc, size_t size);

/* Free a previously allocated block.
 * Marks the block as free and coalesces with adjacent free blocks.
 * Returns 0 on success, -1 on error (NULL pointer, double-free, invalid pointer).
 */
int my_free(Allocator* alloc, void* ptr);

/* ── Query functions ── */

/* Return the total bytes currently allocated (sum of all active allocation sizes). */
size_t bytes_allocated(const Allocator* alloc);

/* Return the number of active allocations. */
int active_allocations(const Allocator* alloc);

/* Return the largest contiguous free block size available. */
size_t largest_free_block(const Allocator* alloc);

/* Return the total free space (sum of all free blocks). */
size_t total_free_space(const Allocator* alloc);

/* Return the number of free blocks in the list. */
int free_block_count(const Allocator* alloc);

/* ── Diagnostics ── */

/* Check if a pointer was allocated by this allocator and is still active.
 * Returns true if ptr points to a valid, non-freed allocation.
 */
bool is_valid_pointer(const Allocator* alloc, const void* ptr);

/* Print a map of the heap showing each block's offset, size, and status.
 * Format: "[offset] size bytes — allocated/free"
 */
void heap_dump(const Allocator* alloc);

#endif /* MEMORY_ALLOCATOR_H */
