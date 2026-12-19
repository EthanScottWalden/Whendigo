//
// Created by sw on 12/18/2026.
//

#include <utility>
#include <fstream>
#include <iostream>
#include <vector>
#include <stdexcept>
#include <string>
#include <cctype>
#include <filesystem>

#include "token.h"
#include "lexer.h"

#include <filesystem>

Lexer::Lexer(std::string fileName) : fileName(std::move(fileName)) {}

std::vector<Token> Lexer::lex() const {
    std::string fileExtension = std::filesystem::path(fileName).extension().string();
    if (fileExtension != ".whdg") {
        throw std::logic_error("Expected extension .whdg, got " + fileExtension);
    }

    auto tokens = std::vector<Token>();

    std::ifstream ifs(fileName);
    if (!ifs.is_open()) {
        throw std::runtime_error("Cannot open file " + fileName);
    }

    std::string line;
    int lineNumber = 0;
    ReadingType readingType = ReadingType::UNDEFINED;
    while (std::getline(ifs, line)) {
        int col = 0;
        int i = 0;
        while (i < line.length()) {
            char c = line[i];
            switch (readingType) {
                case ReadingType::UNDEFINED:
                    if (!isWhitespace(c)) {
                        col = i;

                        if (singleCharToTokenType.contains(c)) {
                            TokenType type = singleCharToTokenType.at(c);
                            std::string lexeme = std::string{c};
                            tokens.push_back(Token(type, lexeme, lineNumber, col));
                            i++;
                        } else if (std::isdigit(static_cast<unsigned char>(c))) {
                            readingType = ReadingType::NUMBER_LITERAL;
                        } else if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
                            readingType = ReadingType::KEYWORD;
                        } else {
                            throw std::logic_error("Invalid character " + std::string{c});
                        }
                    } else {
                        i++;
                    }

                    break;
                case ReadingType::NUMBER_LITERAL:
                    // undef
                    break;
                case ReadingType::FLOAT_LITERAL:
                    // undef
                    break;
                case ReadingType::KEYWORD:
                    // undef
                    break;
            }
        }
        // handle unfinished token
        lineNumber++;
    }


    return tokens;
}

bool Lexer::isWhitespace(const char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}