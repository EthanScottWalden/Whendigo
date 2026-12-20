//
// Created by sw on 12/18/2026.
//

#ifndef WHENDIGO_TOKEN_TYPE_H
#define WHENDIGO_TOKEN_TYPE_H

enum class TokenType {
    UNDEFINED,

    // literals
    INT_LITERAL,
    FLOAT_LITERAL,

    // reserved keywords
    PRINT,
    PRINTLN,

    // identifier
    IDENTIFIER,

    // symbols + eof
    SEMICOLON,
    LEFT_PAREN,
    RIGHT_PAREN,
    END
};

#endif //WHENDIGO_TOKEN_TYPE_H
