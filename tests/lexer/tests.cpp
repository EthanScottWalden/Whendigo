//
// Created by sw on 12/21/2026.
//

#include "lexer.h"
#include "token.h"
#include "errors.h"
#include "lazy_token.h"
#include <sstream>
#include <string>
#include <vector>
#include <utility>
#include <format>
#include <gtest/gtest.h>
#include <typeinfo>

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
    for (const auto &stream: streams) {
        pairs.push_back({stream, {Lexer::END}});
    }

    expectEqPairs(pairs);
}

TEST(LexerTests, LexesReservedKeywords) {
    const std::vector<std::pair<std::string, std::vector<Token> > > pairs = {
        {"print", {lazyToken(TokenType::PRINT, 0, 0), Lexer::END}},
        {"println", {lazyToken(TokenType::PRINTLN, 0, 0), Lexer::END}},
        {
            "print\n println", {
                lazyToken(TokenType::PRINT, 0, 0),
                lazyToken(TokenType::PRINTLN, 1, 1),
                Lexer::END
            }
        },
        {
            "println print print\nprintln  println", {
                lazyToken(TokenType::PRINTLN, 0, 0),
                lazyToken(TokenType::PRINT, 0, 8),
                lazyToken(TokenType::PRINT, 0, 14),
                lazyToken(TokenType::PRINTLN, 1, 0),
                lazyToken(TokenType::PRINTLN, 1, 9),
                Lexer::END
            }
        },
    };

    expectEqPairs(pairs);
}

TEST(LexerTests, LexesSymbols) {
    const std::vector<std::pair<std::string, std::vector<Token> > > pairs = {
        {";", {lazyToken(TokenType::SEMICOLON, 0, 0), Lexer::END}},
        {"(", {lazyToken(TokenType::LEFT_PAREN, 0, 0), Lexer::END}},
        {")", {lazyToken(TokenType::RIGHT_PAREN, 0, 0), Lexer::END}},
        {
            "   ()) ; \t\n  ;(", {
                lazyToken(TokenType::LEFT_PAREN, 0, 3),
                lazyToken(TokenType::RIGHT_PAREN, 0, 4),
                lazyToken(TokenType::RIGHT_PAREN, 0, 5),
                lazyToken(TokenType::SEMICOLON, 0, 7),
                lazyToken(TokenType::SEMICOLON, 1, 2),
                lazyToken(TokenType::LEFT_PAREN, 1, 3),
                Lexer::END
            }
        },
        {
            "\r\n\r\n\r\n(;)\r\n", {
                lazyToken(TokenType::LEFT_PAREN, 3, 0),
                lazyToken(TokenType::SEMICOLON, 3, 1),
                lazyToken(TokenType::RIGHT_PAREN, 3, 2),
                Lexer::END
            }
        },
    };

    expectEqPairs(pairs);
}

TEST(LexerTests, LexesIntegerLiterals) {
    std::vector<std::pair<std::string, std::vector<Token> > > pairs = {
        {"9911199", {Token(TokenType::INT_LITERAL, "9911199", 0, 0), Lexer::END}},
        {
            "74983214274573527745305114359387543",
            {Token(TokenType::INT_LITERAL, "74983214274573527745305114359387543", 0, 0), Lexer::END}
        },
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
        {
            "0.74983214274573527745305114359387543",
            {Token(TokenType::FLOAT_LITERAL, "0.74983214274573527745305114359387543", 0, 0), Lexer::END}
        },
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

TEST(LexerTests, LexesIdentifiers) {
    const std::vector<std::pair<std::string, std::vector<Token> > > pairs = {
        {"printx", {Token(TokenType::IDENTIFIER, "printx", 0, 0), Lexer::END}},
        {"printlnn", {Token(TokenType::IDENTIFIER, "printlnn", 0, 0), Lexer::END}},
        {"endif", {Token(TokenType::IDENTIFIER, "endif", 0, 0), Lexer::END}},
        {
            "a1 b2 c3", {
                Token(TokenType::IDENTIFIER, "a1", 0, 0),
                Token(TokenType::IDENTIFIER, "b2", 0, 3),
                Token(TokenType::IDENTIFIER, "c3", 0, 6),
                Lexer::END
            }
        },
        {
            "__ayo__  \t the\npiz_za\r\n  _here", {
                Token(TokenType::IDENTIFIER, "__ayo__", 0, 0),
                Token(TokenType::IDENTIFIER, "the", 0, 11),
                Token(TokenType::IDENTIFIER, "piz_za", 1, 0),
                Token(TokenType::IDENTIFIER, "_here", 2, 2),
                Lexer::END
            }
        },
    };

    expectEqPairs(pairs);
}

TEST(LexerTests, ComplexLex) {
    const std::vector<std::pair<std::string, std::vector<Token> > > pairs = {
        {
            "print(9.1);\nprintln(\n\t10\n) ;", {
                lazyToken(TokenType::PRINT, 0, 0),
                lazyToken(TokenType::LEFT_PAREN, 0, 5),
                Token(TokenType::FLOAT_LITERAL, "9.1", 0, 6),
                lazyToken(TokenType::RIGHT_PAREN, 0, 9),
                lazyToken(TokenType::SEMICOLON, 0, 10),
                lazyToken(TokenType::PRINTLN, 1, 0),
                lazyToken(TokenType::LEFT_PAREN, 1, 7),
                Token(TokenType::INT_LITERAL, "10", 2, 1),
                lazyToken(TokenType::RIGHT_PAREN, 3, 0),
                lazyToken(TokenType::SEMICOLON, 3, 2),
                Lexer::END
            }
        },
        {
            ";print())printlnprint",
            {
                lazyToken(TokenType::SEMICOLON, 0, 0),
                lazyToken(TokenType::PRINT, 0, 1),
                lazyToken(TokenType::LEFT_PAREN, 0, 6),
                lazyToken(TokenType::RIGHT_PAREN, 0, 7),
                lazyToken(TokenType::RIGHT_PAREN, 0, 8),
                Token(TokenType::IDENTIFIER, "printlnprint", 0, 9),
                Lexer::END
            }
        }
    };

    expectEqPairs(pairs);
}

TEST(LexerTests, ThrowsLexErrors) {
    std::vector<std::pair<std::string, std::string> > errors = {
        {"1 @ println(5);", "Invalid character @ at line 1, column 3"},
        {"()()(a(((\n());;))\nprint(#);;heyhey", "Invalid character # at line 3, column 7"},
        {"((5@))", "Invalid character @ at line 1, column 4"},
        {"\n\t 1x 1.1.1", "Invalid character x in number at line 2, column 4"},
        {"\t _prin()t 0.pr(i)nt \r\n", "Digit expected after . at line 1, column 13"},
        {"println(1);println(\n\t2.2\n);println(3.3.3);println(4.4.4.4);", "Invalid character . in float at line 3, column 14"},
        {"lnprint(.9)\nlnprint(7.1_)", "Invalid character . at line 1, column 9"},
        {"lnprint(7.1_)\nlnprint(.9)", "Invalid character _ in float at line 1, column 12"},
        {"3.", "Digit expected after . at line 1, column 2"},
        {"3_", "Invalid character _ in number at line 1, column 2"},
        {"3.x", "Digit expected after . at line 1, column 2"},
        {"\n  \t3.3x", "Invalid character x in float at line 2, column 7"},
    };

    for (const auto& [src, error] : errors) {
        SCOPED_TRACE(testing::PrintToString(src));
        std::istringstream stream(src);
        try {
            static_cast<void>(Lexer::lex(stream));

            // lex is supposed to throw before here, so we failed if it didn't
            ADD_FAILURE() << "Expected src to throw error: " << error;
        } catch (const LexicalError& le) {
            EXPECT_EQ(error, le.what());
        } catch (const std::exception& e) {
            ADD_FAILURE() << "Expected src to throw LexicalError, instead threw " << typeid(e).name();
        }
    }
}