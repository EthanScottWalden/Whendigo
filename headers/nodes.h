//
// Created by sw on 12/28/2026.
//

#ifndef WHENDIGO_NODES_H
#define WHENDIGO_NODES_H

#include <format>
#include <string>
#include <utility>
#include <vector>
#include <ostream>
#include <memory>

class Expr {
    public:
        explicit Expr(const int line, const int column) : line(line), column(column) {}
        virtual ~Expr() = default;
        [[nodiscard]] virtual std::string write() const = 0;
        const int line;
        const int column;
};

// << overload uses write member function so that nodes print as their subclass rather than compile time type.
inline std::ostream &operator<<(std::ostream &os, const Expr &expr) {
    return os << expr.write();
}

class Stmt {
    public:
        explicit Stmt(const int line, const int column) : line(line), column(column) {}
        virtual ~Stmt() = default;
        [[nodiscard]] virtual std::string write() const = 0;
        const int line;
        const int column;
};

inline std::ostream &operator<<(std::ostream &os, const Stmt &stmt) {
    return os << stmt.write();
}

class IntLiteral : public Expr {
    public:
        explicit IntLiteral(const int line, const int column, std::string lexeme) : Expr(line, column), lexeme(std::move(lexeme)) {}
        [[nodiscard]] std::string write() const override {
            return std::format("IntLiteral({})", lexeme);
        }
        const std::string lexeme;
};

class FloatLiteral : public Expr {
    public:
        explicit FloatLiteral(const int line, const int column, std::string lexeme) : Expr(line, column), lexeme(std::move(lexeme)) {}
        [[nodiscard]] std::string write() const override {
            return std::format("FloatLiteral({})", lexeme);
        }
        const std::string lexeme;
};

class Print : public Stmt {
    public:
        explicit Print(const int line, const int column, const bool ln, std::unique_ptr<Expr> expr) : Stmt(line, column), ln(ln), expr(std::move(expr)) {}
        [[nodiscard]] std::string write() const override {
            std::string lnString = ln ? "ln" : "";
            if (expr != nullptr) {
                return std::format("Print{}({})", lnString, expr->write());
            }

            return std::format("Print{}()", lnString);
        }
        const bool ln;
    private:
        const std::unique_ptr<Expr> expr;
};

class Root {
    public:
        explicit Root(std::vector<std::unique_ptr<Stmt>> stmts) : stmts(std::move(stmts)) {}
        std::vector<std::unique_ptr<Stmt>> stmts;
};

inline std::ostream &operator<<(std::ostream &os, const Root &root) {
    if (!root.stmts.empty()) {
        os << *root.stmts.front();
        for (std::size_t i = 1; i < root.stmts.size(); i++) {
            os << " " << *root.stmts[i];
        }
    }

    return os;
}

#endif //WHENDIGO_NODES_H
