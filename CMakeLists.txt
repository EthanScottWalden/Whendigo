cmake_minimum_required(VERSION 4.4)
project(Whendigo)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/063de7e9578f82b369302001269680b4b1553359.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
include(GoogleTest)

add_library(WhendigoLib STATIC
        compiler-source/compiler.cpp
        compiler-source/lexer.cpp
        compiler-source/parser.cpp
)

add_executable(Whendigo main.cpp)
add_executable(Tests
        tests/lexer/tests.cpp
        tests/parser/tests.cpp
)

target_compile_options(WhendigoLib PUBLIC -Wall -Wextra)
target_link_libraries(Whendigo PRIVATE WhendigoLib)
target_link_libraries(Tests PRIVATE WhendigoLib GTest::gtest_main)
target_include_directories(WhendigoLib PUBLIC headers)
target_include_directories(Tests PRIVATE tests/helpers)
set_target_properties(Whendigo PROPERTIES OUTPUT_NAME whendigo)

enable_testing()
gtest_discover_tests(Tests)