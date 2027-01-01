// Milestone 3: splitting and coalescing.
#include "test_util.h"

using namespace mem;

TEST(big_free_block_is_split) {
    unsigned char* big = static_cast<unsigned char*>(my_malloc(1024));
    REQUIRE(big != nullptr);
    void* guard = my_malloc(16);  // keeps big from merging with the rest
    REQUIRE(guard != nullptr);
    my_free(big);

    // Two small requests should both be carved out of big's old space.
    unsigned char* a = static_cast<unsigned char*>(my_malloc(100));
    unsigned char* b = static_cast<unsigned char*>(my_malloc(100));
    REQUIRE(a && b);
    CHECK(a == big);
    CHECK(b > big && b < big + 1024);
}

TEST(free_merges_with_next_block) {
    void* a = my_malloc(100);
    void* b = my_malloc(100);
    void* guard = my_malloc(16);
    REQUIRE(a && b && guard);
    my_free(b);
    my_free(a);  // a merges forward into b
    CHECK(my_malloc(200) == a);
}

TEST(free_merges_with_previous_block) {
    void* a = my_malloc(100);
    void* b = my_malloc(100);
    void* guard = my_malloc(16);
    REQUIRE(a && b && guard);
    my_free(a);
    my_free(b);  // b merges backward into a
    CHECK(my_malloc(200) == a);
}

TEST(free_merges_both_sides) {
    void* a = my_malloc(100);
    void* b = my_malloc(100);
    void* c = my_malloc(100);
    void* guard = my_malloc(16);
    REQUIRE(a && b && c && guard);
    my_free(a);
    my_free(c);
    my_free(b);  // a, b and c become one block
    CHECK(my_malloc(300) == a);
}

TEST(whole_heap_usable_after_freeing_everything) {
    void* blocks[500];
    int n = 0;
    while (n < 500) {
        void* p = my_malloc(1000);
        if (p == nullptr) break;
        blocks[n++] = p;
    }
    REQUIRE(n > 100);
    for (int i = 0; i < n; ++i) my_free(blocks[i]);
    // Everything merged back together, so one huge request fits again.
    CHECK(my_malloc(kHeapSize / 2) != nullptr);
}

TEST(freed_space_at_end_joins_untouched_space) {
    void* guard = my_malloc(16);
    void* p = my_malloc(kHeapSize / 2);
    REQUIRE(guard && p);
    my_free(p);
    // Too big for p's old block or the untouched space alone.
    CHECK(my_malloc(kHeapSize / 4 * 3) == p);
}

TEST(empty_heap_can_be_allocated_in_full) {
    void* p = my_malloc(100);
    REQUIRE(p != nullptr);
    my_free(p);
    CHECK(my_malloc(kHeapSize - 16) == p);  // everything except one header
}

int main() { return run_all_tests(); }
