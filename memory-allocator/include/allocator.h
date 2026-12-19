#pragma once
// allocator.h: the public interface of your memory allocator.
//
// You should not need to change this file. All your work goes in
// src/allocator.cpp. The tests only use the functions declared here.

#include <cstddef>  // std::size_t

namespace mem {

// Total number of bytes our pretend "heap" can hand out (1 MiB).
// Real malloc asks the operating system for memory; we use a big
// fixed array instead so you can focus on the allocator logic.
constexpr std::size_t kHeapSize = 1024 * 1024;

// Every pointer returned by my_malloc must be a multiple of this.
constexpr std::size_t kAlignment = 16;

// Returns a pointer to at least `size` usable bytes, aligned to
// kAlignment. Returns nullptr if size is 0 or there is not enough room.
void* my_malloc(std::size_t size);

// Gives memory back so it can be reused. my_free(nullptr) does nothing.
void my_free(void* ptr);

// Like my_malloc(count * size), but the memory is filled with zeros.
// Returns nullptr if count * size would overflow.          (Milestone 4)
void* my_calloc(std::size_t count, std::size_t size);

// Resizes an allocation, keeping its contents.               (Milestone 4)
//   my_realloc(nullptr, n) behaves like my_malloc(n)
//   my_realloc(p, 0)       frees p and returns nullptr
void* my_realloc(void* ptr, std::size_t new_size);

// Forgets every allocation and starts over with an empty heap.
// The tests call this before each test case.
void reset_heap();

// Prints every block in the heap. Handy for debugging (Milestone 2+).
void dump_heap();

}  // namespace mem
