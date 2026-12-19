//
// Created by sw on 12/18/2026.
//

#ifndef WHENDIGO_TOKEN_H
#define WHENDIGO_TOKEN_H

#include <string>
#include "token_type.h"

struct Token {
    TokenType type;
    std::string lexeme;
    int line;
    int column;
};

#endif //WHENDIGO_TOKEN_H
