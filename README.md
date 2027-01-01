# Sample Memory Allocator

A small `malloc`/`free` replacement written in C++17. It manages a fixed 1 MiB array instead of asking the operating system for
memory, which keeps the focus on the allocator logic itself.

## Features
- `my_malloc`, `my_free`, `my_calloc` and `my_realloc`
- 16-byte aligned allocations
- First-fit reuse of freed blocks
- Splitting of oversized free blocks
- Merging of neighbouring free blocks to reduce fragmentation
- `dump_heap()` to print every block while debugging

## Build and Test

You need CMake 3.16+ and a C++17 compiler (MSVC, g++ or clang++).

```bash
cmake -S. -B build
cmake --build build
ctest --test-dir build -C Debug --output-on-failure
```

To run the playground in `src/main.cpp`:

```bash
./build/Debug/playground    # Visual Studio
./build/playground          # Makefiles or Ninja
```

## Example Usage

```cpp
#include "allocator.h"

int main() {
    void* a = mem::my_malloc(100);
    void* b = mem::my_malloc(200);

    mem::my_free(a);
    void* c = mem::my_malloc(24);  // reuses the start of a's old block

    mem::dump_heap();

    mem::my_free(b);
    mem::my_free(c);
}
```
Output:

```text
block @     0  size     32  used
block @    48  size     64  FREE
block @   128  size    208  used
```

## Function List

Everything is declared in `include/allocator.h`, in the `mem` namespace.

| Function | Behaviour |
| --- | --- |
| `my_malloc(size)` | Returns at least `size` bytes, or `nullptr` if `size` is 0 or there is no room. |
| `my_free(ptr)` | Releases a block. `my_free(nullptr)` does nothing. |
| `my_calloc(count, size)` | Allocates zeroed memory. Returns `nullptr` if `count * size` overflows. |
| `my_realloc(ptr, new_size)` | Resizes a block, keeping its contents. On failure, returns `nullptr` and leaves the old block intact. |
| `reset_heap()` | Forgets every allocation and starts with an empty heap. |
| `dump_heap()` | Prints the offset, size and state of each block. |

## Under the Hood

Each block has a 16-byte header holding its payload size and whether it is
free. Blocks sit back to back, so the next header is found by adding the
header and payload sizes to the current address.

```text
[header][ payload ][header][ payload ][header][ payload ][ untouched space ]
```

- **Allocating:** round the size up to a multiple of 16, then take the first
  free block that is big enough. If it has enough space left over, split it.
  If no free block fits, add a new block at the end of the used area.
- **Freeing:** mark the block free, then walk the heap and merge adjacent free
  blocks. If the last block is free, return it to the untouched space.
- **Reallocating:** return the same pointer if the block is already big enough.
  Otherwise, allocate a new block, copy the data and free the old one.


  
