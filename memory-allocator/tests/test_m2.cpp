// Milestone 2: block headers, free, first-fit reuse.
#include "test_util.h"

using namespace mem;

TEST(free_null_is_safe) {
    my_free(nullptr);
    CHECK(true);
}

TEST(freed_block_is_reused) {
    void* a = my_malloc(64);
    REQUIRE(a != nullptr);
    my_free(a);
    void* b = my_malloc(64);
    CHECK(b == a);
}

TEST(first_fit_picks_earliest_free_block) {
    void* a = my_malloc(64);
    void* b = my_malloc(64);
    void* c = my_malloc(64);
    REQUIRE(a && b && c);
    my_free(a);
    my_free(c);
    // Both a and c are free and big enough; first fit must choose a.
    CHECK(my_malloc(64) == a);
}

TEST(smaller_request_fits_in_freed_block) {
    void* a = my_malloc(128);
    void* b = my_malloc(128);
    REQUIRE(a && b);
    my_free(a);
    CHECK(my_malloc(32) == a);
}

TEST(free_block_too_small_is_skipped) {
    void* a = my_malloc(32);
    void* b = my_malloc(32);
    REQUIRE(a && b);
    my_free(a);
    void* c = my_malloc(256);  // does not fit in a's old spot
    REQUIRE(c != nullptr);
    CHECK(c != a);
}

TEST(can_reuse_memory_forever) {
    // With a bump allocator this would run out. With free + reuse it won't.
    for (int i = 0; i < 100000; ++i) {
        void* p = my_malloc(1024);
        REQUIRE(p != nullptr);
        my_free(p);
    }
}

TEST(allocate_fill_and_free_many) {
    unsigned char* blocks[50];
    for (int i = 0; i < 50; ++i) {
        blocks[i] = static_cast<unsigned char*>(my_malloc(200));
        REQUIRE(blocks[i] != nullptr);
        for (int j = 0; j < 200; ++j) blocks[i][j] = static_cast<unsigned char>(i);
    }
    for (int i = 0; i < 50; i += 2) my_free(blocks[i]);  // free the evens
    for (int i = 1; i < 50; i += 2) {                     // odds untouched?
        for (int j = 0; j < 200; ++j) CHECK(blocks[i][j] == i);
    }
}

int main() { return run_all_tests(); }
