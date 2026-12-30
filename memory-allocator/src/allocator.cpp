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
BlockHeader* first_block(){
    if (g_heap_used > 0){
        return (BlockHeader*)g_heap;
    }
    else{
        return nullptr;
    }
  
}

BlockHeader* next_block(BlockHeader* b){
    unsigned char* p = (unsigned char*)b;
    unsigned char* next = p + sizeof(BlockHeader) + b->size;
    if(next >= &g_heap[g_heap_used]){
        return nullptr;
    }
    return (BlockHeader*)next;
}

void* payload_of(BlockHeader* b){
    return (unsigned char*)b + sizeof(BlockHeader);
}

BlockHeader* header_of(void* payload){
    return (BlockHeader*)((unsigned char*)payload - sizeof(BlockHeader));
}

}// namespace


// ===========================================================================
// Public functions
// ===========================================================================

void reset_heap() {
    // TODO (Milestone 1): set g_heap_used back to 0. (That's still all
    g_heap_used = 0;
    //   Milestone 2 needs: no bytes used means no blocks.)
}

void* my_malloc(std::size_t size) {
    if (size == 0){ return nullptr;}
    if (size > SIZE_MAX - kAlignment - 1){return nullptr;}
    size = align_up(size);
    for (BlockHeader* b = first_block(); b != nullptr; b = next_block(b)){
        if (b->size >= size && b->free){
            b->free = false;
            if(b->size > size + sizeof(BlockHeader) + kAlignment){
                BlockHeader* newhdr = (BlockHeader*)((unsigned char*)b + sizeof(BlockHeader) + size);
                newhdr->size = b->size - size - sizeof(BlockHeader);
                newhdr->free = true;
                b->size -= newhdr->size + sizeof(BlockHeader);
            }
            return payload_of(b);
        }
    }
    if (sizeof(BlockHeader) + size > kHeapSize - g_heap_used) { return nullptr;}
    BlockHeader* hdr = (BlockHeader*)&g_heap[g_heap_used];
    hdr->size = size;
    hdr->free = false;
    g_heap_used += sizeof(BlockHeader) + size;
    return payload_of(hdr);
}

void my_free(void* ptr) {
    if(ptr == nullptr){return;}
    unsigned char* p = (unsigned char*)ptr;
    if (p < g_heap + sizeof(BlockHeader) || p >= g_heap + g_heap_used) return;
    header_of(ptr)->free = true;
    
    for (BlockHeader* b = first_block(); b != nullptr;){
        if((unsigned char*)b + b->size + sizeof(BlockHeader) - g_heap == g_heap_used){break;}
        if(b->free && next_block(b)->free){
            b->size += next_block(b)->size + sizeof(BlockHeader);
        }
        else{
            b = next_block(b);
        }
    }
    (void)ptr;
}

void* my_calloc(std::size_t count, std::size_t size) {
    if(size == 0){
        return nullptr;
    }
    if (count > SIZE_MAX/size){
        return nullptr;
    }
    void* mem = my_malloc(size*count);
    if(mem != nullptr){
        std::memset(mem,0,header_of(mem)->size);
    }
    return mem;
}

void* my_realloc(void* ptr, std::size_t new_size) {
    // TODO (Milestone 4):
    //   - ptr == nullptr     -> behave like my_malloc(new_size)
    //   - new_size == 0      -> my_free(ptr), return nullptr
    //   - block already big enough -> just return ptr
    //   - otherwise: my_malloc a new block, std::memcpy the OLD payload
    //     size, my_free the old block, return the new pointer.
    //     If my_malloc fails, return nullptr and leave ptr untouched.
    if (ptr == nullptr){
        return my_malloc(new_size);
    }
    else if (new_size == 0){
        my_free(ptr);
        return nullptr;
    }
    if(header_of(ptr)->size >= new_size){
        return ptr;
    }
    void* mem = my_malloc(new_size);
    if (mem == nullptr){
        return nullptr;
    }
    std::memcpy(mem,ptr,header_of(ptr)->size);
    my_free(ptr);
    return mem;
   
}

void dump_heap() {
    for (BlockHeader* b = first_block(); b != nullptr; b = next_block(b)){
        std::printf("block @%6zu  size %6zu  %s\n", (unsigned char*)b - g_heap, b->size, b->free ? "FREE" : "used");
    }
    return;
}

}  // namespace mem
