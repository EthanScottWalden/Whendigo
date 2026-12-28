//
// Created by sw on 12/27/2026.
//

#include "parser.h"
#include "token.h"
#include "token_type.h"
#include "errors.h"
#include <vector>
#include <stdexcept>

void Parser::parse() {
    parseStmts();
    parseTerminal(TokenType::END);
}

void Parser::parseStmts() {
    while (parseStmt());
}

bool Parser::parseStmt() {
    switch (lookahead().type) {
        case TokenType::PRINT:
            parseTerminal(TokenType::PRINT);
            parseTerminal(TokenType::LEFT_PAREN);
            parseExpr();
            parseTerminal(TokenType::RIGHT_PAREN);
            parseTerminal(TokenType::SEMICOLON);
            break;
        case TokenType::PRINTLN:
            parseTerminal(TokenType::PRINTLN);
            parseTerminal(TokenType::LEFT_PAREN);

            if (const TokenType currentTokenType = lookahead().type;
            currentTokenType == TokenType::INT_LITERAL || currentTokenType == TokenType::FLOAT_LITERAL) {
                parseExpr();
            }

            parseTerminal(TokenType::RIGHT_PAREN);
            parseTerminal(TokenType::SEMICOLON);
            break;
        default:
            // not a stmt
            return false;
    }

    return true;
}

void Parser::parseExpr() {
    // Expr currently only evaluates to terminals
    switch (const TokenType currentTokenType = lookahead().type) {
        case TokenType::INT_LITERAL:
        case TokenType::FLOAT_LITERAL:
            parseTerminal(currentTokenType);
            break;
        default:
            throw ParseError("test parseerror msg (Expr)");
    }

}

void Parser::parseTerminal(const TokenType expectedType) {
    if (lookahead().type != expectedType) {
        throw ParseError("test parseerror msg (terminal)");
    }

    position++;
}

const Token& Parser::lookahead() const {
    if (position >= tokens.size()) {
        throw std::out_of_range("Parser read past eof");
    }

    return tokens[position];
}