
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

    return ((n+kAlignment-1)/kAlignment)*kAlignment;
}



[[maybe_unused]] std::size_t g_heap_used = 0;


struct alignas(kAlignment) BlockHeader {
    std::size_t size;  // bytes in the payload (NOT counting this header)
    bool free;         // true if this block is available
};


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
    g_heap_used = 0;
}

void* my_malloc(std::size_t size) {
    if (size == 0){ return nullptr;}
    if (size > kHeapSize){return nullptr;}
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
    if (sizeof(BlockHeader) + size > kHeapSize - g_heap_used) { 
        return nullptr;
    }
    BlockHeader* hdr = (BlockHeader*)&g_heap[g_heap_used];
    hdr->size = size;
    hdr->free = false;
    g_heap_used += sizeof(BlockHeader) + size;
    return payload_of(hdr);
}

void my_free(void* ptr) {
    if(ptr == nullptr){
        return;
    }
    unsigned char* p = (unsigned char*)ptr;
    if (p < g_heap + sizeof(BlockHeader) || p >= g_heap + g_heap_used) return;
    header_of(ptr)->free = true;
    
    for (BlockHeader* b = first_block(); b != nullptr;){
        if(next_block(b) == nullptr){
            // Last block: if it's free, give it back to the untouched space.
            if(b->free){
                g_heap_used = (unsigned char*)b - g_heap;
            }
            break;
        }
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
