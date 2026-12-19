//
// Created by sw on 12/18/2026.
//

#include <utility>
#include <fstream>

#include <iostream>
#include <vector>

#include "token.h"
#include "lexer.h"

Lexer::Lexer(std::string fileName) : fileName(std::move(fileName)) {}

std::vector<Token> Lexer::lex() const {
    auto tokens = std::vector<Token>();
    std::ifstream ifs(fileName);
    if (!ifs.is_open()) {
        throw std::runtime_error("Cannot open file " + fileName);
    }

    std::cout << ifs.rdbuf() << std::endl;

    return tokens;
}
