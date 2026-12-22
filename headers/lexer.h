//
// Created by sw on 12/18/2026.
//

#ifndef WHENDIGO_LEXER_H
#define WHENDIGO_LEXER_H

#include <string>
#include <unordered_map>
#include <vector>
#include <istream>
#include "token.h"
#include "token_type.h"

class Lexer {
public:
    Lexer() = delete;
    static inline const auto END = Token(TokenType::END, "$", -1, -1);
    [[nodiscard]] static std::vector<Token> lex(std::istream& is);

private:
    static inline const std::unordered_map<char, TokenType> singleCharToTokenType = {
        {'(', TokenType::LEFT_PAREN},
        {')', TokenType::RIGHT_PAREN},
        {';', TokenType::SEMICOLON}
    };
    static inline const std::unordered_map<std::string, TokenType> keywordToTokenType = {
        {"print", TokenType::PRINT},
        {"println", TokenType::PRINTLN},
    };
    enum class ReadingType {
        UNDEFINED,
        NUMBER_LITERAL,
        FLOAT_LITERAL,
        WORD
    };
    [[nodiscard]] static bool isWhitespace(char c);
    [[nodiscard]] static bool isDigit(char c);
    [[nodiscard]] static bool isAlpha(char c);
    static void push(std::vector<Token> &tokens, TokenType type, const std::string &lexeme, std::size_t lineNumber, std::size_t col);
    [[nodiscard]] static ReadingType pushAndReset(std::vector<Token>& tokens, TokenType type, const std::string& lexeme, std::size_t lineNumber, std::size_t col);
    [[nodiscard]] static TokenType tokenTypeFromLexeme(const std::string& lexeme);
};

#endif //WHENDIGO_LEXER_H
