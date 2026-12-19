//
// Created by sw on 12/18/2026.
//

// #include <utility>
#include "lexer.h"
#include <iostream>
#include <ostream>
#include <vector>

#include "token.h"

Lexer::Lexer(std::string fileName) : fileName(std::move(fileName)) {}

std::vector<Token> Lexer::lex() const {
    std::vector<Token> tokens;
    std::cout << "Hello from lexer! " << fileName << std::endl;

    return tokens;
}
