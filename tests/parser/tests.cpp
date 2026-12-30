//
// Created by sw on 12/30/2026.
//

#include "lexer.h"
#include "parser.h"
#include "token.h"
#include "token_type.h"
#include "errors.h"
#include "lazy_token.h"
#include <string>
#include <vector>
#include <gtest/gtest.h>

static void expectEqPairs(const std::vector<std::pair<std::string, std::vector<Token> > > &pairs) {
    for (const auto &[expected, tokens]: pairs) {
        SCOPED_TRACE(testing::PrintToString(expected));
        EXPECT_NO_THROW({
            Parser parser(tokens);
            Root root = parser.parse();
            std::ostringstream oss;
            oss << root;
            EXPECT_EQ(
                oss.str(),
                expected
            );
        });
    }
}

TEST(ParserTests, ParsesPrints) {
    const std::vector<std::pair<std::string, std::vector<Token> > > pairs = {
        {
            "Print(IntLiteral(0))",
            {
                lazyToken(TokenType::PRINT, 0, 0),
                lazyToken(TokenType::LEFT_PAREN, 0, 5),
                Token(TokenType::INT_LITERAL, "0", 0, 6),
                lazyToken(TokenType::RIGHT_PAREN, 0, 7),
                lazyToken(TokenType::SEMICOLON, 0, 8),
                Lexer::END
            }
        },
        {
            "Print(FloatLiteral(2.104)) Print(IntLiteral(10))",
            {
                lazyToken(TokenType::PRINT, 2, 1),
                lazyToken(TokenType::LEFT_PAREN, 2, 6),
                Token(TokenType::FLOAT_LITERAL, "2.104", 0, 7),
                lazyToken(TokenType::RIGHT_PAREN, 0, 12),
                lazyToken(TokenType::SEMICOLON, 0, 13),
                lazyToken(TokenType::PRINT, 3, 0),
                lazyToken(TokenType::LEFT_PAREN, 3, 5),
                Token(TokenType::INT_LITERAL, "10", 3, 6),
                lazyToken(TokenType::RIGHT_PAREN, 4, 0),
                lazyToken(TokenType::SEMICOLON, 4, 9),
                Lexer::END
            }
        },
        {
            "Println(IntLiteral(3))",
            {
                lazyToken(TokenType::PRINTLN, 0, 0),
                lazyToken(TokenType::LEFT_PAREN, 0, 5),
                Token(TokenType::INT_LITERAL, "3", 0, 6),
                lazyToken(TokenType::RIGHT_PAREN, 0, 7),
                lazyToken(TokenType::SEMICOLON, 0, 8),
                Lexer::END
            }
        },
        {
            "Println(FloatLiteral(1.555))",
            {
                lazyToken(TokenType::PRINTLN, 2, 1),
                lazyToken(TokenType::LEFT_PAREN, 2, 6),
                Token(TokenType::FLOAT_LITERAL, "1.555", 0, 7),
                lazyToken(TokenType::RIGHT_PAREN, 0, 12),
                lazyToken(TokenType::SEMICOLON, 0, 13),
                Lexer::END
            }
        },
        {
            "Println() Println() Print(FloatLiteral(1.0)) Println()",
            {
                lazyToken(TokenType::PRINTLN, 10, 0),
                lazyToken(TokenType::LEFT_PAREN, 10, 5),
                lazyToken(TokenType::RIGHT_PAREN, 10, 6),
                lazyToken(TokenType::SEMICOLON, 10, 7),
                lazyToken(TokenType::PRINTLN, 11, 0),
                lazyToken(TokenType::LEFT_PAREN, 11, 5),
                lazyToken(TokenType::RIGHT_PAREN, 11, 6),
                lazyToken(TokenType::SEMICOLON, 11, 70),
                lazyToken(TokenType::PRINT, 12, 0),
                lazyToken(TokenType::LEFT_PAREN, 12, 5),
                Token(TokenType::FLOAT_LITERAL, "1.0", 12, 6),
                lazyToken(TokenType::RIGHT_PAREN, 12, 11),
                lazyToken(TokenType::SEMICOLON, 12, 12),
                lazyToken(TokenType::PRINTLN, 100, 0),
                lazyToken(TokenType::LEFT_PAREN, 100, 50),
                lazyToken(TokenType::RIGHT_PAREN, 100, 60),
                lazyToken(TokenType::SEMICOLON, 100, 100),
                Lexer::END
            }
        },
    };

    expectEqPairs(pairs);
}

TEST(ParserTests, ThrowsParseErrors) {

}