// main.cpp: a playground. Change anything you like here and run:
//     cmake --build build && ./build/playground
#include <cstdio>

#include "allocator.h"

int main() {
    mem::reset_heap();

    int* numbers = static_cast<int*>(mem::my_malloc(10 * sizeof(int)));
    if (numbers == nullptr) {
        std::printf("my_malloc returned nullptr (not implemented yet?)\n");
        return 0;
    }
    for (int i = 0; i < 10; ++i) numbers[i] = i * i;
    std::printf("numbers[9] = %d (expected 81)\n", numbers[9]);

    mem::dump_heap();
    mem::my_free(numbers);
    mem::dump_heap();
    return 0;
}
