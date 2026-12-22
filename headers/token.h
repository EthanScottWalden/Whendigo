//
// Created by sw on 12/18/2026.
//

#ifndef WHENDIGO_TOKEN_H
#define WHENDIGO_TOKEN_H

#include <string>
#include <ostream>
#include "token_type.h"

struct Token {
    TokenType type;
    std::string lexeme;
    int line;
    int column;

    bool operator==(const Token &other) const = default;
};

inline std::ostream &operator<<(std::ostream &os, const Token &token) {
    return os << "t[" << tokenTypeToString.at(token.type) << ", " << token.lexeme <<
           ", (l" << token.line << ", c" << token.column << ")]";
}

#endif //WHENDIGO_TOKEN_H
