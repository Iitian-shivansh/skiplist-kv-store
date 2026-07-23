cmake_minimum_required(VERSION 3.10)
project(SkipListKVStore CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Test executable
add_executable(test_skiplist tests/test_skiplist.cpp)
target_include_directories(test_skiplist PRIVATE include)

# CLI executable
add_executable(kvstore_cli src/cli.cpp)
target_include_directories(kvstore_cli PRIVATE include)

# Benchmark executable
add_executable(kvstore_bench src/benchmark.cpp)
target_include_directories(kvstore_bench PRIVATE include)

if(MSVC)
    target_compile_options(test_skiplist PRIVATE /O2 /W4)
    target_compile_options(kvstore_cli PRIVATE /O2 /W4)
    target_compile_options(kvstore_bench PRIVATE /O2 /W4)
else()
    target_compile_options(test_skiplist PRIVATE -O2 -Wall -Wextra)
    target_compile_options(kvstore_cli PRIVATE -O2 -Wall -Wextra)
    target_compile_options(kvstore_bench PRIVATE -O2 -Wall -Wextra)
endif()
