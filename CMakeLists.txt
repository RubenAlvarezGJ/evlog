cmake_minimum_required(VERSION 3.16)
project(evlog LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Event log library
add_library(evloglib src/event_log.cpp src/record_format.cpp)
target_include_directories(evloglib PUBLIC include)

# Main program
add_executable(evlog main.cpp)
target_link_libraries(evlog PRIVATE evloglib)

# GoogleTest
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Tests
add_executable(tests tests/record_format_test.cpp)
target_link_libraries(tests PRIVATE evloglib GTest::gtest_main GTest::gmock)

include(GoogleTest)
gtest_discover_tests(tests)

target_compile_options(evlog PRIVATE
    -Wall -Wextra -Wpedantic
    -Wshadow -Wconversion -Wsign-conversion
)
