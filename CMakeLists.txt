cmake_minimum_required(VERSION 3.20)

project(WireSift VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(wiresift
    src/decoder.cpp
)

target_include_directories(wiresift
    PUBLIC include
)

add_executable(wiresift_demo
    src/main.cpp
)
target_link_libraries(wiresift_demo PRIVATE wiresift)

add_executable(wiresift_tests
    tests/decoder_tests.cpp
)
target_link_libraries(wiresift_tests PRIVATE wiresift)

add_executable(wiresift_benchmark
    benchmarks/decoder_benchmark.cpp
)
target_link_libraries(wiresift_benchmark PRIVATE wiresift)

enable_testing()
add_test(NAME wiresift_tests COMMAND wiresift_tests)
