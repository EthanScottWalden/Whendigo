//
// Created by sw on 12/21/2026.
//

#include "lexer.h"
#include "token.h"
#include <sstream>
#include <string>
#include <vector>
#include <utility>
#include <gtest/gtest.h>

static void expectEqPairs(const std::vector<std::pair<std::string, std::vector<Token> > > &pairs) {
    for (const auto &[src, expected]: pairs) {
        SCOPED_TRACE(src);
        std::istringstream stream(src);
        EXPECT_EQ(
            Lexer::lex(stream),
            expected
        );
    }
}

TEST(LexerTests, LexesEmptyStream) {
    std::istringstream stream("");
    const std::vector<Token> expected = {Lexer::END};

    EXPECT_EQ(
        Lexer::lex(stream),
        expected
    );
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
