//
// Created by sw on 12/21/2026.
//

#include <format>

#include "lexer.h"
#include "token.h"
#include <sstream>
#include <string>
#include <vector>
#include <utility>
#include <gtest/gtest.h>

static void expectEqPairs(const std::vector<std::pair<std::string, std::vector<Token> > > &pairs) {
    for (const auto &[src, expected]: pairs) {
        SCOPED_TRACE(testing::PrintToString(src));
        std::istringstream stream(src);
        EXPECT_NO_THROW({
            EXPECT_EQ(
                Lexer::lex(stream),
                expected
            );
        });
    }
}

TEST(LexerTests, LexesEmptyStreams) {
    const std::vector<std::string> streams = {
        "", " ", "\t", "\n", "\r\n", "   \n\n\t \n", "\r\n \n\r\n", " \r\n  \r\n \t"
    };
    std::vector<std::pair<std::string, std::vector<Token> > > pairs;
    for (const auto &stream : streams) {
        pairs.push_back({stream, {Lexer::END}});
    }

    expectEqPairs(pairs);
}

TEST(LexerTests, LexesReservedKeywords) {
    const std::vector<std::pair<std::string, std::vector<Token> > > pairs = {
        {"print", {Token(TokenType::PRINT, "print", 0, 0), Lexer::END}},
        {"println", {Token(TokenType::PRINTLN, "println", 0, 0), Lexer::END}},
        {
            "print\n println", {
                Token(TokenType::PRINT, "print", 0, 0),
                Token(TokenType::PRINTLN, "println", 1, 1),
                Lexer::END
            }
        },
        {
            "println print print\nprintln  println", {
                Token(TokenType::PRINTLN, "println", 0, 0),
                Token(TokenType::PRINT, "print", 0, 8),
                Token(TokenType::PRINT, "print", 0, 14),
                Token(TokenType::PRINTLN, "println", 1, 0),
                Token(TokenType::PRINTLN, "println", 1, 9),
                Lexer::END
            }
        },
    };

    expectEqPairs(pairs);
}

TEST(LexerTests, LexesSymbols) {
    const std::vector<std::pair<std::string, std::vector<Token> > > pairs = {
        {";", {Token(TokenType::SEMICOLON, ";", 0, 0), Lexer::END}},
        {"(", {Token(TokenType::LEFT_PAREN, "(", 0, 0), Lexer::END}},
        {")", {Token(TokenType::RIGHT_PAREN, ")", 0, 0), Lexer::END}},
        {
            "   ()) ; \t\n  ;(", {
                Token(TokenType::LEFT_PAREN, "(", 0, 3),
                Token(TokenType::RIGHT_PAREN, ")", 0, 4),
                Token(TokenType::RIGHT_PAREN, ")", 0, 5),
                Token(TokenType::SEMICOLON, ";", 0, 7),
                Token(TokenType::SEMICOLON, ";", 1, 2),
                Token(TokenType::LEFT_PAREN, "(", 1, 3),
                Lexer::END
            }
        },
        {
            "\r\n\r\n\r\n(;)\r\n", {
                Token(TokenType::LEFT_PAREN, "(", 3, 0),
                Token(TokenType::SEMICOLON, ";", 3, 1),
                Token(TokenType::RIGHT_PAREN, ")", 3, 2),
                Lexer::END
            }
        },
    };

    expectEqPairs(pairs);
}

TEST(LexerTests, LexesIntegerLiterals) {
    std::vector<std::pair<std::string, std::vector<Token> > > pairs = {
        {"9911199", {Token(TokenType::INT_LITERAL, "9911199", 0, 0), Lexer::END}},
        {"74983214274573527745305114359387543", {Token(TokenType::INT_LITERAL, "74983214274573527745305114359387543", 0, 0), Lexer::END}},
        {"0000111150100001", {Token(TokenType::INT_LITERAL, "0000111150100001", 0, 0), Lexer::END}},
        {
            "1 2 3 4 5", {
                Token(TokenType::INT_LITERAL, "1", 0, 0),
                Token(TokenType::INT_LITERAL, "2", 0, 2),
                Token(TokenType::INT_LITERAL, "3", 0, 4),
                Token(TokenType::INT_LITERAL, "4", 0, 6),
                Token(TokenType::INT_LITERAL, "5", 0, 8),
                Lexer::END
            }
        },
        {
            "\n  10 9\n 8888888 \t\r\n33127654", {
                Token(TokenType::INT_LITERAL, "10", 1, 2),
                Token(TokenType::INT_LITERAL, "9", 1, 5),
                Token(TokenType::INT_LITERAL, "8888888", 2, 1),
                Token(TokenType::INT_LITERAL, "33127654", 3, 0),
                Lexer::END
            }
        },
    };

    for (int i = 0; i <= 99; i++) {
        std::string iString = std::to_string(i);
        pairs.push_back({iString, {Token(TokenType::INT_LITERAL, iString, 0, 0), Lexer::END}});
    }

    expectEqPairs(pairs);
}

TEST(LexerTests, LexesFloatLiterals) {
    std::vector<std::pair<std::string, std::vector<Token> > > pairs = {
        {"999991.11999999", {Token(TokenType::FLOAT_LITERAL, "999991.11999999", 0, 0), Lexer::END}},
        {"0.74983214274573527745305114359387543", {Token(TokenType::FLOAT_LITERAL, "0.74983214274573527745305114359387543", 0, 0), Lexer::END}},
        {"000.0111150100001", {Token(TokenType::FLOAT_LITERAL, "000.0111150100001", 0, 0), Lexer::END}},
        {
            "1.2 3.4 5.6 7.8 9.10", {
                Token(TokenType::FLOAT_LITERAL, "1.2", 0, 0),
                Token(TokenType::FLOAT_LITERAL, "3.4", 0, 4),
                Token(TokenType::FLOAT_LITERAL, "5.6", 0, 8),
                Token(TokenType::FLOAT_LITERAL, "7.8", 0, 12),
                Token(TokenType::FLOAT_LITERAL, "9.10", 0, 16),
                Lexer::END
            }
        },
        {
            " 0.00\n\n\t312.1240001\t     5.678", {
                Token(TokenType::FLOAT_LITERAL, "0.00", 0, 1),
                Token(TokenType::FLOAT_LITERAL, "312.1240001", 2, 1),
                Token(TokenType::FLOAT_LITERAL, "5.678", 2, 18),
                Lexer::END
            }
        },
    };

    for (int i = 0; i <= 9; i++) {
        for (int j = 0; j <= 9; j++) {
            std::string fString = std::format("{}.{}", i, j);
            pairs.push_back({fString, {Token(TokenType::FLOAT_LITERAL, fString, 0, 0), Lexer::END}});
        }
    }

    expectEqPairs(pairs);
}