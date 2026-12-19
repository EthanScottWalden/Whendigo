cmake_minimum_required(VERSION 4.4)
project(Whendigo)

set(CMAKE_CXX_STANDARD 20)

add_executable(Whendigo main.cpp
        compiler-source/compiler.cpp
        headers/compiler.h
        headers/token.h
        headers/token_type.h
        compiler-source/lexer.cpp
        headers/lexer.h
)

target_include_directories(Whendigo PRIVATE headers)