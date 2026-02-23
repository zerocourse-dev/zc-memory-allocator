# Memory Allocator in C

A ZeroCourse project for Course 6.2: Memory Management and File Systems.

## What You'll Build

Implement `my_malloc` and `my_free` — a simplified version of what `malloc` does internally. Uses a fixed-size heap with a free list, first-fit allocation, block splitting, and coalescing.

### Architecture

```
Heap (64 KB fixed array)
┌──────────┬──────────┬──────────┬──────────┬──────────────────┐
│ [Header] │ Used 100B│ [Header] │ Free 200B│ [Header] │ ...  │
└──────────┴──────────┴──────────┴──────────┴──────────────────┘
     ↑           ↑          ↑
  BlockHeader  data ptr   next BlockHeader
```

### Functions

| Function | Description |
|----------|-------------|
| `allocator_init(alloc)` | Set up heap with one large free block |
| `my_malloc(alloc, size)` | First-fit allocation, splits large blocks |
| `my_free(alloc, ptr)` | Mark free, coalesce adjacent free blocks |
| `bytes_allocated(alloc)` | Total bytes currently allocated |
| `active_allocations(alloc)` | Number of active allocations |
| `largest_free_block(alloc)` | Largest contiguous free block |
| `total_free_space(alloc)` | Sum of all free block sizes |
| `free_block_count(alloc)` | Number of free blocks |
| `is_valid_pointer(alloc, ptr)` | Check if pointer is a valid allocation |
| `heap_dump(alloc)` | Print heap layout |

## Getting Started

1. Build and run the tests (they will all fail initially):
   ```bash
   make test
   ```

2. Open `src/memory_allocator.c` and implement each function.

## Tips

- Start with `allocator_init`: place a single `BlockHeader` at the start of `alloc->heap` with `size = HEAP_SIZE - sizeof(BlockHeader)` and `free = true`.
- `my_malloc` returns `(char*)block + sizeof(BlockHeader)` — the usable memory starts right after the header.
- `my_free` recovers the header: `BlockHeader* block = (BlockHeader*)((char*)ptr - sizeof(BlockHeader))`.
- **Splitting**: If a free block is bigger than `size + sizeof(BlockHeader) + MIN_SPLIT` (say 16), create a new free block after the allocated portion.
- **Coalescing**: After freeing, check if `block->next` is free and merge. Also check if the previous block is free (requires traversing from head or adding a prev pointer).
- Detect double-free by checking `block->free` before freeing.
- Detect invalid pointers by checking if `ptr` falls within the heap range and corresponds to a known block.

## Running Tests

```bash
make test          # Build and run all tests
make clean         # Remove build artifacts
```
