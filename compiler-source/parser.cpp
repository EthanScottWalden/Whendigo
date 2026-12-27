//
// Created by sw on 12/27/2026.
//

#include "parser.h"
#include "token.h"
#include "token_type.h"
#include "errors.h"
#include <vector>

void Parser::parse() {
    P();
    terminal(TokenType::END);
}

void Parser::P() {
    while (Stmt());
}

bool Parser::Stmt() {
    switch (lookahead().type) {
        case TokenType::PRINT:
            terminal(TokenType::PRINT);
            terminal(TokenType::LEFT_PAREN);
            Expr();
            terminal(TokenType::RIGHT_PAREN);
            terminal(TokenType::SEMICOLON);
            break;
        case TokenType::PRINTLN:
            terminal(TokenType::PRINTLN);
            terminal(TokenType::LEFT_PAREN);

            if (const TokenType currentTokenType = lookahead().type;
            currentTokenType == TokenType::INT_LITERAL || currentTokenType == TokenType::FLOAT_LITERAL) {
                Expr();
            }

            terminal(TokenType::RIGHT_PAREN);
            terminal(TokenType::SEMICOLON);
            break;
        default:
            // not a stmt
            return false;
    }

    return true;
}

void Parser::Expr() {
    // Expr currently only evaluates to terminals
    switch (const TokenType currentTokenType = lookahead().type) {
        case TokenType::INT_LITERAL:
        case TokenType::FLOAT_LITERAL:
            terminal(currentTokenType);
            break;
        default:
            throw ParseError("test parseerror msg (Expr)");
    }

}

void Parser::terminal(const TokenType expectedType) {
    if (lookahead().type != expectedType) {
        throw ParseError("test parseerror msg (terminal)");
    }

    position++;
}

const Token& Parser::lookahead() const {
    if (position >= tokens.size()) {
        throw ParseError("test parseerror msg (lookahead)");
    }

    return tokens.at(position);
}