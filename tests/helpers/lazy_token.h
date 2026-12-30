//
// Created by sw on 12/30/2026.
//

#ifndef WHENDIGO_LAZY_TOKEN_H
#define WHENDIGO_LAZY_TOKEN_H

#include "token.h"
#include "token_type.h"
#include <stdexcept>

inline Token lazyToken(const TokenType type, const int line, const int column) {
    switch (type) {
        case TokenType::PRINT:
            return Token(type, "print", line, column);
        case TokenType::PRINTLN:
            return Token(type, "println", line, column);
        case TokenType::LEFT_PAREN:
            return Token(type, "(", line, column);
        case TokenType::RIGHT_PAREN:
            return Token(type, ")", line, column);
        case TokenType::SEMICOLON:
            return Token(type, ";", line, column);
        default:
            throw std::runtime_error("Can't make lazy token with " + tokenTypeToString.at(type));
    }
}

#endif //WHENDIGO_LAZY_TOKEN_H