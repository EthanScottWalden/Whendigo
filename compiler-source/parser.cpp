//
// Created by sw on 12/27/2026.
//

#include "parser.h"
#include "token.h"
#include "token_type.h"
#include "errors.h"
#include "nodes.h"
#include <vector>
#include <stdexcept>
#include <memory>
#include <format>

Root Parser::parse() {
    std::vector<std::unique_ptr<Stmt> > stmts = parseStmts();
    parseTerminal(TokenType::END);

    return Root(std::move(stmts));
}

std::vector<std::unique_ptr<Stmt> > Parser::parseStmts() {
    std::vector<std::unique_ptr<Stmt> > stmts;

    while (std::unique_ptr<Stmt> stmt = parseStmt()) {
        stmts.push_back(std::move(stmt));
    }

    return stmts;
}

std::unique_ptr<Stmt> Parser::parseStmt() {
    std::unique_ptr<Stmt> stmt;
    std::unique_ptr<Expr> expr;

    switch (const auto&[type, lexeme, line, column] = lookahead();
        type) {
        case TokenType::PRINT:
            parseTerminal(TokenType::PRINT);
            parseTerminal(TokenType::LEFT_PAREN);
            expr = parseExpr();
            parseTerminal(TokenType::RIGHT_PAREN);
            parseTerminal(TokenType::SEMICOLON);

            stmt = std::make_unique<Print>(line, column, false, std::move(expr));
            break;
        case TokenType::PRINTLN:
            parseTerminal(TokenType::PRINTLN);
            parseTerminal(TokenType::LEFT_PAREN);

            if (const TokenType exprType = lookahead().type;
                exprType == TokenType::INT_LITERAL || exprType == TokenType::FLOAT_LITERAL) {
                expr = parseExpr();
            }

            parseTerminal(TokenType::RIGHT_PAREN);
            parseTerminal(TokenType::SEMICOLON);

            stmt = std::make_unique<Print>(line, column, true, std::move(expr));
            break;
        default:
            // not a stmt, do nothing and consequently return nullptr
            break;
    }

    return stmt;
}

std::unique_ptr<Expr> Parser::parseExpr() {
    std::unique_ptr<Expr> expr;
    const Token& token = lookahead();

    // Expr currently only evaluates to terminals
    switch (const auto&[type, lexeme, line, column] = token;
        type) {
        case TokenType::INT_LITERAL:
            parseTerminal(type);
            expr = std::make_unique<IntLiteral>(line, column, lexeme);
            break;
        case TokenType::FLOAT_LITERAL:
            parseTerminal(type);
            expr = std::make_unique<FloatLiteral>(line, column, lexeme);
            break;
        case TokenType::END:
            throw ParseError("Reached eof while parsing expression");
        default:
            throw ParseError(std::format("Invalid token {} at line {}, column {}", token.lexeme, token.line + 1, token.column + 1));
    }

    return expr;
}

const Token& Parser::parseTerminal(const TokenType expectedType) {
    const Token& currentToken = lookahead();
    if (currentToken.type != expectedType) {
        if (currentToken.type == TokenType::END) {
            throw ParseError(std::format("Expected token of type {}, got eof", tokenTypeToString.at(expectedType)));
        }

        if (expectedType == TokenType::END) {
            throw ParseError(std::format("Unexpected token {} at line {}, column {}", currentToken.lexeme, currentToken.line + 1, currentToken.column + 1));
        }

        throw ParseError(std::format("Expected token of type {}, got token {} of type {} at line {}, column {}", tokenTypeToString.at(expectedType), currentToken.lexeme, tokenTypeToString.at(currentToken.type), currentToken.line + 1, currentToken.column + 1));
    }

    position++;
    return currentToken;
}

const Token& Parser::lookahead() const {
    if (position >= tokens.size()) {
        throw std::out_of_range("Parser read past eof");
    }

    return tokens[position];
}