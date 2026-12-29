//
// Created by sw on 12/27/2026.
//

#ifndef WHENDIGO_PARSER_H
#define WHENDIGO_PARSER_H

#include <vector>
#include <utility>
#include <memory>
#include "nodes.h"
#include "token.h"

class Parser {
    public:
        explicit Parser(std::vector<Token> tokens) : tokens(std::move(tokens)) {}
        Root parse();
    private:
        std::vector<Token> tokens;
        std::size_t position = 0;

        // static inline const std::unordered_map<std::string, std::unordered_set<TokenType>> first = {
        //
        // };
        std::vector<std::unique_ptr<Stmt> > parseStmts();
        std::unique_ptr<Stmt> parseStmt();
        std::unique_ptr<Expr> parseExpr();
        const Token& parseTerminal(TokenType expectedType);
        [[nodiscard]] const Token& lookahead() const;
};

#endif //WHENDIGO_PARSER_H
