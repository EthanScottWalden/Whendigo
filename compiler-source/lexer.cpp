//
// Created by sw on 12/18/2026.
//

// this is a utility class rather than a namespace,
// just because refactoring will be easier if we ever add state

#include <utility>
#include <iostream>
#include <vector>
#include <stdexcept>
#include <string>
#include <cctype>
#include <format>
#include <istream>

#include "token.h"
#include "lexer.h"

std::vector<Token> Lexer::lex(std::istream& is) {
    auto tokens = std::vector<Token>();
    std::string lineString;
    int lineNumber = 0;
    auto readingType = ReadingType::UNDEFINED;
    while (std::getline(is, lineString)) {
        std::size_t col = 0;
        std::size_t i = 0;
        while (i < lineString.length()) {
            char c = lineString[i];
            switch (readingType) {
                case ReadingType::UNDEFINED:
                    if (!isWhitespace(c)) {
                        col = i;

                        if (singleCharToTokenType.contains(c)) {
                            push(tokens, singleCharToTokenType.at(c), std::string{c}, lineNumber, col);
                            i++;
                        } else if (isDigit(c)) {
                            readingType = ReadingType::NUMBER_LITERAL;
                        } else if (isAlpha(c) || c == '_') {
                            readingType = ReadingType::WORD;
                        } else {
                            throw std::runtime_error(std::format("Invalid character {} at line {}, column {}", c, lineNumber + 1, i + 1));
                        }
                    } else {
                        i++;
                    }

                    break;
                case ReadingType::NUMBER_LITERAL:
                    if (!isDigit(c)) {
                        if (c == '.') {
                            if (i >= lineString.length() - 1 || !isDigit(lineString[i + 1])) {
                                throw std::runtime_error(std::format("Digit expected after . at line {}, column {}", lineNumber + 1, i + 1));
                            }

                            readingType = ReadingType::FLOAT_LITERAL;
                            i++;
                        } else {
                            if (isAlpha(c) || c == '_') {
                                throw std::runtime_error(std::format("Invalid char {} in number at line {}, column {}", c, lineNumber + 1, i + 1));
                            }

                            readingType = pushAndReset(tokens, TokenType::INT_LITERAL, lineString.substr(col, i - col), lineNumber, col);
                        }
                    } else {
                        i++;
                    }

                    break;
                case ReadingType::FLOAT_LITERAL:
                    if (!isDigit(c)) {
                        if (isAlpha(c) || c == '_' || c == '.') {
                            throw std::runtime_error(std::format("Invalid char {} in float at line {}, column {}", c, lineNumber + 1, i + 1));
                        }

                        readingType = pushAndReset(tokens, TokenType::FLOAT_LITERAL, lineString.substr(col, i - col), lineNumber, col);
                    } else {
                        i++;
                    }
                    break;
                case ReadingType::WORD:
                    if (!(isAlpha(c) || isDigit(c) || c == '_')) {
                        std::string lexeme = lineString.substr(col, i - col);
                        const TokenType type = tokenTypeFromLexeme(lexeme);

                        readingType = pushAndReset(tokens, type, lexeme, lineNumber, col);
                    } else {
                        i++;
                    }
                    break;
            }
        }

        // handle unfinished token
        switch (readingType) {
            case ReadingType::UNDEFINED:
                // do nothing, there is no unfinished token.
                break;
            case ReadingType::NUMBER_LITERAL:
                readingType = pushAndReset(tokens, TokenType::INT_LITERAL, lineString.substr(col, i - col), lineNumber, col);
                break;
            case ReadingType::FLOAT_LITERAL:
                readingType = pushAndReset(tokens, TokenType::FLOAT_LITERAL, lineString.substr(col, i - col), lineNumber, col);
                break;
            case ReadingType::WORD: {
                std::string lexeme = lineString.substr(col, i - col);
                const TokenType type = tokenTypeFromLexeme(lexeme);

                readingType = pushAndReset(tokens, type, lexeme, lineNumber, col);
                break;
            }
        }
        lineNumber++;
    }
    tokens.push_back(Token(TokenType::END, "$", lineNumber, 0));
    return tokens;
}

bool Lexer::isWhitespace(const char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

bool Lexer::isDigit(const char c) {
    return std::isdigit(static_cast<unsigned char>(c));
}

bool Lexer::isAlpha(const char c) {
    return std::isalpha(static_cast<unsigned char>(c));
}

void Lexer::push(std::vector<Token>& tokens, TokenType type, const std::string& lexeme, const std::size_t lineNumber, const std::size_t col) {
    tokens.push_back(Token(type, lexeme, static_cast<int>(lineNumber), static_cast<int>(col)));
}

// this is intended to be assigned to readingType in the lexer loop, to set the reading type back to undefined after pushing a token.
Lexer::ReadingType Lexer::pushAndReset(std::vector<Token>& tokens, const TokenType type, const std::string& lexeme, const std::size_t lineNumber, const std::size_t col) {
    push(tokens, type, lexeme, lineNumber, col);
    return ReadingType::UNDEFINED;
}

TokenType Lexer::tokenTypeFromLexeme(const std::string& lexeme) {
    return keywordToTokenType.contains(lexeme) ?
        keywordToTokenType.at(lexeme) : TokenType::IDENTIFIER;
}
