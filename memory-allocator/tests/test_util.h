#pragma once
// A tiny test helper so you don't need to install a test framework.
//
//   TEST(name) { ... CHECK(condition); ... }
//   int main() { return run_all_tests(); }

#include <cstdint>
#include <cstdio>
#include <functional>
#include <vector>

#include "allocator.h"

struct TestCase {
    const char* name;
    std::function<void()> fn;
};

inline std::vector<TestCase>& all_tests() {
    static std::vector<TestCase> tests;
    return tests;
}

inline int& current_failures() {
    static int failures = 0;
    return failures;
}

struct TestRegistrar {
    TestRegistrar(const char* name, std::function<void()> fn) {
        all_tests().push_back({name, fn});
    }
};

#define TEST(name)                                         \
    static void name();                                    \
    static TestRegistrar registrar_##name(#name, name);    \
    static void name()

// Records a failure and keeps going.
#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            std::printf("    FAILED: %s  (%s:%d)\n", #cond, __FILE__,      \
                        __LINE__);                                         \
            ++current_failures();                                          \
        }                                                                  \
    } while (0)

// Records a failure and stops this test (use it before dereferencing).
#define REQUIRE(cond)                                                      \
    do {                                                                   \
        if (!(cond)) {                                                     \
            std::printf("    FAILED: %s  (%s:%d)\n", #cond, __FILE__,      \
                        __LINE__);                                         \
            ++current_failures();                                          \
            return;                                                        \
        }                                                                  \
    } while (0)

inline bool is_aligned(const void* p) {
    return reinterpret_cast<std::uintptr_t>(p) % mem::kAlignment == 0;
}

inline int run_all_tests() {
    int failed_tests = 0;
    for (const TestCase& t : all_tests()) {
        mem::reset_heap();
        int before = current_failures();
        std::printf("[ RUN  ] %s\n", t.name);
        t.fn();
        bool ok = current_failures() == before;
        std::printf("[ %s ] %s\n", ok ? " OK " : "FAIL", t.name);
        if (!ok) ++failed_tests;
    }
    std::printf("\n%zu tests, %d failed\n", all_tests().size(), failed_tests);
    return failed_tests == 0 ? 0 : 1;
}
