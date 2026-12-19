//
// Created by sw on 12/18/2026.
//

#include <utility>
#include <fstream>
#include <iostream>
#include <vector>
#include <stdexcept>
#include <string>

#include "token.h"
#include "lexer.h"

Lexer::Lexer(std::string fileName) : fileName(std::move(fileName)) {}

std::vector<Token> Lexer::lex() const {
    std::string fileExtension = fileName.substr(fileName.find_last_of('.') + 1);
    if (fileExtension != "whdg") {
        throw std::logic_error("Expected extension whdg, got " + fileExtension);
    }

    auto tokens = std::vector<Token>();

    std::ifstream ifs(fileName);
    if (!ifs.is_open()) {
        throw std::runtime_error("Cannot open file " + fileName);
    }

    std::string line;
    int lineNumber = 0;
    while (std::getline(ifs, line)) {
        int col = 0;

        for (int i = 0; i < line.length(); ++i) {
            char c = line[i];

        }

        lineNumber++;
    }

    return tokens;
}

bool Lexer::isWhitespace(const char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}