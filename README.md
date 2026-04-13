# FixedPool Allocator

This is a small fixed-size memory pool allocator written in C++.  
It allocates memory in chunks of 16 bytes and reuses freed blocks using a free list.

I wrote this mainly to understand how low-level memory management works and how allocators are implemented under the hood.

---

## What it does

- Allocates a fixed number of blocks at initialization
- Each block is 16 bytes
- Allocation and deallocation are **O(1)**
- Uses a simple singly linked free list
- No extra metadata per allocation

---

## How it works

- At construction, a contiguous chunk of memory is allocated
- The memory is split into blocks and linked together
- `allocate()` pops a block from the free list
- `deallocate()` pushes it back

The same memory is reused, so no new allocations happen after initialization.

---

## Example

```cpp
FixedPool pool(3);

void* a = pool.allocate();
void* b = pool.allocate();

pool.deallocate(a);

void* c = pool.allocate(); // should reuse 'a'

---

## Notes / limitations

- Only supports fixed-size allocations (16 bytes)
- No safety checks (e.g. double free, invalid pointer)
- Not thread-safe
- The user is responsible for object construction/destruction if needed

---
## Why I wrote this

I wanted to get more comfortable with:

- memory layout
- alignment
- custom allocators
- avoiding unnecessary allocations