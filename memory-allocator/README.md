# My Memory Allocator

A learning project: build your own `malloc` and `free` in C++, one milestone
at a time. You write the core code. The tests tell you when each step works.

## Build and test

You need a C++17 compiler (g++, clang++, or MSVC) and CMake 3.16+.

```bash
cmake -S . -B build                         # configure (once)
cmake --build build                         # compile
ctest --test-dir build --output-on-failure  # run all tests
./build/test_m1                             # run one milestone's tests
./build/playground                          # run src/main.cpp
```

At the start every test fails. That's expected: the functions are empty.

## Layout

| Path | What it is |
| --- | --- |
| `include/allocator.h` | The functions you'll implement. Don't change it. |
| `src/allocator.cpp` | **Your code goes here.** Look for `TODO (Milestone N)`. |
| `src/main.cpp` | A playground for experimenting. |
| `tests/test_mN.cpp` | Tests for milestone N. Read them: they're a spec. |
| `docs/MILESTONES.md` | Concepts and steps for each milestone. Start here. |

## Milestones

1. **Bump allocator**: pointers, alignment, carving memory from an array.
2. **Block headers and free**: metadata, walking a heap, first-fit reuse.
3. **Splitting and coalescing**: fighting wasted space (fragmentation).
4. **calloc and realloc**: overflow checks and copying memory.
5. **Stretch goals**: see the end of `docs/MILESTONES.md`.
