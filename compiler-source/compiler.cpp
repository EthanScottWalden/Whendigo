//
// Created by sw on 12/17/2026.
//

#include "../headers/compiler.h"
#include "../headers/lexer.h"

#include <ostream>
#include <utility>

Compiler::Compiler(std::string fileName) : fileName(std::move(fileName)) {}

void Compiler::compile() const {
    const Lexer lexer(fileName);
    lexer.lex();
}