//
// Created by sw on 12/18/2026.
//

#include <utility>
#include "../headers/lexer.h"

#include <iostream>
#include <ostream>

Lexer::Lexer(std::string fileName) : fileName(std::move(fileName)) {}

void Lexer::lex() const {
    std::cout << "Hello from lexer! " << fileName << std::endl;
}
