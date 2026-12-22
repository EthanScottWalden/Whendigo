//
// Created by sw on 12/21/2026.
//

#include "lexer.h"
#include "token.h"
#include <sstream>
#include <string>
#include <vector>
#include <gtest/gtest.h>

TEST(LexerTests, LexesEmptyStream) {
    std::istringstream stream("");
    std::vector<Token> expected = {Token(TokenType::END, "$", 0, 0)};

    EXPECT_EQ(
        Lexer::lex(stream),
        expected
    );
}