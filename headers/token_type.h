//
// Created by sw on 12/18/2026.
//

#ifndef WHENDIGO_TOKEN_TYPE_H
#define WHENDIGO_TOKEN_TYPE_H

#include <unordered_map>
#include <string>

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

inline const std::unordered_map<TokenType, std::string> tokenTypeToString = {
    {TokenType::UNDEFINED, "UNDEFINED"},
    {TokenType::INT_LITERAL, "INT_LITERAL"},
    {TokenType::FLOAT_LITERAL, "FLOAT_LITERAL"},
    {TokenType::PRINT, "PRINT"},
    {TokenType::PRINTLN, "PRINTLN"},
    {TokenType::IDENTIFIER, "IDENTIFIER"},
    {TokenType::SEMICOLON, "SEMICOLON"},
    {TokenType::LEFT_PAREN, "LEFT_PAREN"},
    {TokenType::RIGHT_PAREN, "RIGHT_PAREN"},
    {TokenType::END, "END"},
};

#endif //WHENDIGO_TOKEN_TYPE_H
