// allocator.cpp: YOUR memory allocator lives here.
//
// Work through the milestones in docs/MILESTONES.md in order. Each TODO is
// tagged with the milestone it belongs to. After each milestone, run:
//
//     cmake --build build && ctest --test-dir build --output-on-failure
//
// The tests for milestone N should pass before you move on to N+1, and the
// earlier tests should keep passing.

#include "allocator.h"

#include <cstdint>   // std::uintptr_t
#include <cstdio>    // std::printf
#include <cstring>   // std::memset, std::memcpy

namespace mem {
namespace {  // Everything in here is private to this file.

// ---------------------------------------------------------------------------
// The heap: one big array of bytes. alignas(16) makes sure the very first
// byte sits at an address that is a multiple of 16.
// ---------------------------------------------------------------------------
[[maybe_unused]] alignas(kAlignment) unsigned char g_heap[kHeapSize];

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

// Rounds n UP to the next multiple of kAlignment.
//   align_up(1)  == 16
//   align_up(16) == 16
//   align_up(17) == 32
[[maybe_unused]] std::size_t align_up(std::size_t n) {
    // TODO (Milestone 1): implement this.
    // Hint: kAlignment is a power of two, so you can do it with + and a
    // bitwise AND with ~(kAlignment - 1). Or use / and * if that feels
    // clearer. Both are fine!
    return ((n+kAlignment-1)/kAlignment)*kAlignment;
}

// ===========================================================================
// MILESTONE 1: bump allocator
// ===========================================================================
// g_heap_used counts how many bytes at the start of g_heap are in use.
// Every allocation just "bumps" this number forward. Freeing does nothing
// yet. (Milestone 2 keeps this variable: it marks where the last block ends.)
//
//   g_heap:  [ used | used | used |      untouched space ...       ]
//                                 ^ g_heap_used

[[maybe_unused]] std::size_t g_heap_used = 0;

// ===========================================================================
// MILESTONE 2+: block headers
// ===========================================================================
// In Milestone 2 you will replace the bump allocator. Every block of memory
// gets a small header placed right before the bytes the user sees:
//
//   g_heap:  [hdr][ payload ...  ][hdr][ payload ... ][hdr][ payload ]...
//                 ^ pointer my_malloc returns
//
// Blocks sit back to back, so from one header you can find the next one:
//   next header address = (this header address) + sizeof(BlockHeader) + size
// The blocks cover g_heap[0 .. g_heap_used). Past g_heap_used there are no
// blocks yet, just untouched space.
//
// alignas(16) makes sizeof(BlockHeader) == 16, so payloads stay aligned
// as long as every `size` is a multiple of 16.
struct alignas(kAlignment) BlockHeader {
    std::size_t size;  // bytes in the payload (NOT counting this header)
    bool free;         // true if this block is available
};

// TODO (Milestone 2): write small helper functions such as:
//   BlockHeader* first_block();                    // header at g_heap[0]
//   BlockHeader* next_block(BlockHeader* b);       // nullptr at g_heap_used
//   void*        payload_of(BlockHeader* b);       // header -> user pointer
//   BlockHeader* header_of(void* payload);         // user pointer -> header
// Pointer arithmetic tip: cast to unsigned char* before adding byte counts.

}  // namespace

// ===========================================================================
// Public functions
// ===========================================================================

void reset_heap() {
    // TODO (Milestone 1): set g_heap_used back to 0. (That's still all
    g_heap_used = 0;
    //   Milestone 2 needs: no bytes used means no blocks.)
}

void* my_malloc(std::size_t size) {
    // TODO (Milestone 1): bump allocator.
    //   1. If size is 0, return nullptr.
    //   2. Round size up with align_up.
    //   3. If it does not fit in what is left of g_heap, return nullptr.
    //   4. Remember where the free space starts, bump the offset, and
    //      return a pointer to the old start.
    if (size == 0){ return nullptr;}
    if (size > SIZE_MAX - kAlignment - 1){return nullptr;}
    size = align_up(size);
    if(size > (kHeapSize - g_heap_used)){return nullptr;}
    unsigned char *old_start = &g_heap[g_heap_used];
    g_heap_used += size;
    return old_start;
    // TODO (Milestone 2): add block headers and first-fit reuse.
    //   1. Walk every block from the first one. If you find a free block
    //      whose size is big enough, mark it used and return its payload.
    //   2. If none fits, make a NEW block at g_heap_used (header + payload),
    //      just like the bump allocator did, and bump g_heap_used past it.
    //      Remember to count sizeof(BlockHeader) when checking for room.
    //
    // TODO (Milestone 3): when the free block you found is much bigger than
    //   needed, SPLIT it: shrink it to the requested size and turn the
    //   leftover bytes into a new free block right after it. Only split if
    //   the leftover can hold a header plus at least kAlignment bytes.
    (void)size;
    return nullptr;
}

void my_free(void* ptr) {
    // TODO (Milestone 2): find the header for ptr and mark it free.
    //   Do nothing if ptr is nullptr.
    //
    // TODO (Milestone 3): COALESCE. After freeing, merge neighbouring free
    //   blocks into one bigger block so large requests can fit again.
    //   Simplest approach: walk all blocks from the start, and whenever a
    //   free block is followed by another free block, absorb the next one
    //   (size += sizeof(BlockHeader) + next->size) and check again.
    (void)ptr;
}

void* my_calloc(std::size_t count, std::size_t size) {
    // TODO (Milestone 4):
    //   1. Return nullptr if count * size would overflow.
    //      Hint: if size != 0 and count > SIZE_MAX / size, it overflows.
    //   2. my_malloc the total and fill it with zeros (std::memset).
    (void)count;
    (void)size;
    return nullptr;
}

void* my_realloc(void* ptr, std::size_t new_size) {
    // TODO (Milestone 4):
    //   - ptr == nullptr     -> behave like my_malloc(new_size)
    //   - new_size == 0      -> my_free(ptr), return nullptr
    //   - block already big enough -> just return ptr
    //   - otherwise: my_malloc a new block, std::memcpy the OLD payload
    //     size, my_free the old block, return the new pointer.
    //     If my_malloc fails, return nullptr and leave ptr untouched.
    (void)ptr;
    (void)new_size;
    return nullptr;
}

void dump_heap() {
    // TODO (Milestone 2): walk every block and print one line each, e.g.
    //   std::printf("block @%6zu  size %6zu  %s\n", offset, size,
    //               free ? "FREE" : "used");
    std::printf("dump_heap: not implemented yet\n");
}

}  // namespace mem
