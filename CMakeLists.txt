cmake_minimum_required(VERSION 4.4)
project(Whendigo)

set(CMAKE_CXX_STANDARD 20)

add_executable(Whendigo main.cpp
        CompilerSource/compiler.cpp
        CompilerSource/compiler.h)
