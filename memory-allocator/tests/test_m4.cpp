// Milestone 4: calloc and realloc.
#include <cstdint>
#include <cstring>

#include "test_util.h"

using namespace mem;

TEST(calloc_zeroes_memory) {
    // Dirty some memory first so we know calloc really clears it.
    unsigned char* dirty = static_cast<unsigned char*>(my_malloc(256));
    REQUIRE(dirty != nullptr);
    std::memset(dirty, 0xFF, 256);
    my_free(dirty);

    unsigned char* p = static_cast<unsigned char*>(my_calloc(64, 4));
    REQUIRE(p != nullptr);
    for (int i = 0; i < 256; ++i) CHECK(p[i] == 0);
}

TEST(calloc_overflow_returns_null) {
    CHECK(my_calloc(SIZE_MAX, 2) == nullptr);
    CHECK(my_calloc(SIZE_MAX / 2 + 1, 2) == nullptr);
}

TEST(calloc_zero_returns_null) {
    CHECK(my_calloc(0, 16) == nullptr);
    CHECK(my_calloc(16, 0) == nullptr);
}

TEST(realloc_null_acts_like_malloc) {
    void* p = my_realloc(nullptr, 64);
    REQUIRE(p != nullptr);
    CHECK(is_aligned(p));
}

TEST(realloc_zero_frees) {
    void* p = my_malloc(64);
    REQUIRE(p != nullptr);
    CHECK(my_realloc(p, 0) == nullptr);
    CHECK(my_malloc(64) == p);  // the block was freed and reused
}

TEST(realloc_grow_keeps_data) {
    int* nums = static_cast<int*>(my_malloc(10 * sizeof(int)));
    REQUIRE(nums != nullptr);
    for (int i = 0; i < 10; ++i) nums[i] = i + 1;
    void* guard = my_malloc(16);  // forces realloc to move the block
    REQUIRE(guard != nullptr);

    int* bigger = static_cast<int*>(my_realloc(nums, 1000 * sizeof(int)));
    REQUIRE(bigger != nullptr);
    for (int i = 0; i < 10; ++i) CHECK(bigger[i] == i + 1);
    bigger[999] = 42;  // the new space must be usable
    CHECK(bigger[999] == 42);
}

TEST(realloc_shrink_keeps_data_and_pointer) {
    char* s = static_cast<char*>(my_malloc(100));
    REQUIRE(s != nullptr);
    std::strcpy(s, "hello");
    char* t = static_cast<char*>(my_realloc(s, 10));
    REQUIRE(t != nullptr);
    CHECK(t == s);  // shrinking never needs to move
    CHECK(std::strcmp(t, "hello") == 0);
}

TEST(realloc_failure_keeps_old_block) {
    char* s = static_cast<char*>(my_malloc(32));
    REQUIRE(s != nullptr);
    std::strcpy(s, "still here");
    CHECK(my_realloc(s, kHeapSize * 2) == nullptr);
    CHECK(std::strcmp(s, "still here") == 0);
}

int main() { return run_all_tests(); }
