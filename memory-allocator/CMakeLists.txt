cmake_minimum_required(VERSION 3.16)
project(my_allocator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Debug builds by default: easier to step through in a debugger.
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

# Turn on lots of compiler warnings. Treat them as hints from a friendly reviewer.
if(MSVC)
  add_compile_options(/W4)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# The allocator itself, as a small library.
add_library(allocator src/allocator.cpp)
target_include_directories(allocator PUBLIC include)

# A playground program you can edit freely to experiment.
add_executable(playground src/main.cpp)
target_link_libraries(playground PRIVATE allocator)

# One test program per milestone.
enable_testing()
foreach(m 1 2 3 4)
  add_executable(test_m${m} tests/test_m${m}.cpp)
  target_link_libraries(test_m${m} PRIVATE allocator)
  add_test(NAME milestone${m} COMMAND test_m${m})
endforeach()
