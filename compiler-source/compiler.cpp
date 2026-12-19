//
// Created by sw on 12/17/2026.
//

#include <ostream>
#include <utility>

#include "compiler.h"
#include "lexer.h"

Compiler::Compiler(std::string fileName) : fileName(std::move(fileName)) {}

void Compiler::compile() const {
    const Lexer lexer(fileName);
    lexer.lex();
}