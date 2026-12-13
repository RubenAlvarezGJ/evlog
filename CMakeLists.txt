cmake_minimum_required(VERSION 3.16)
project(evlog LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Event log library
add_library(evloglib src/log.cpp src/segment.cpp src/record_format.cpp src/checksum.cpp)
target_include_directories(evloglib PUBLIC include)

# Main program
add_executable(main main.cpp)
target_link_libraries(main PRIVATE evloglib)

# GoogleTest
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Tests
add_executable(tests tests/record_format_test.cpp tests/checksum_test.cpp)
target_link_libraries(tests PRIVATE evloglib GTest::gtest_main GTest::gmock)

include(GoogleTest)
gtest_discover_tests(tests)

set(EVLOG_WARNINGS -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion)

target_compile_options(evloglib PRIVATE -msse4.2 ${EVLOG_WARNINGS})
target_compile_options(main PRIVATE ${EVLOG_WARNINGS})
