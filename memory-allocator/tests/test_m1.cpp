// Milestone 1: bump allocator + alignment.
#include <cstring>

#include "test_util.h"

using namespace mem;

TEST(malloc_returns_non_null) {
    void* p = my_malloc(8);
    CHECK(p != nullptr);
}

TEST(malloc_zero_returns_null) {
    CHECK(my_malloc(0) == nullptr);
}

TEST(pointers_are_aligned) {
    std::size_t sizes[] = {1, 3, 8, 15, 16, 17, 100, 1000};
    for (std::size_t s : sizes) {
        void* p = my_malloc(s);
        REQUIRE(p != nullptr);
        CHECK(is_aligned(p));
    }
}

TEST(allocations_do_not_overlap) {
    // Fill two blocks with different bytes; neither may clobber the other.
    unsigned char* a = static_cast<unsigned char*>(my_malloc(100));
    unsigned char* b = static_cast<unsigned char*>(my_malloc(100));
    REQUIRE(a != nullptr);
    REQUIRE(b != nullptr);
    CHECK(a != b);
    std::memset(a, 0xAA, 100);
    std::memset(b, 0xBB, 100);
    for (int i = 0; i < 100; ++i) {
        CHECK(a[i] == 0xAA);
        CHECK(b[i] == 0xBB);
    }
}

TEST(memory_is_writable) {
    int* nums = static_cast<int*>(my_malloc(10 * sizeof(int)));
    REQUIRE(nums != nullptr);
    for (int i = 0; i < 10; ++i) nums[i] = i * i;
    CHECK(nums[9] == 81);
}

TEST(too_big_returns_null) {
    CHECK(my_malloc(kHeapSize + 1) == nullptr);
}

TEST(runs_out_eventually) {
    // Keep asking for 1 KiB. We must eventually get nullptr, and never crash.
    int count = 0;
    while (my_malloc(1024) != nullptr) {
        ++count;
        REQUIRE(count <= 1024);  // can't fit more than kHeapSize bytes
    }
    CHECK(count > 900);  // but we shouldn't waste most of the heap either
}

TEST(reset_heap_gives_memory_back) {
    while (my_malloc(1024) != nullptr) {
    }
    reset_heap();
    CHECK(my_malloc(1024) != nullptr);
}

int main() { return run_all_tests(); }
