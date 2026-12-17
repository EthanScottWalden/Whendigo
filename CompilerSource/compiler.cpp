//
// Created by sw on 12/17/2026.
//

#include "compiler.h"

#include <iostream>
#include <ostream>
#include <utility>

Compiler::Compiler(std::string fileName) : fileName(std::move(fileName)) {}

void Compiler::compile() const {
    std::cout << "Hello, Compiler! " << fileName << std::endl;
}