//
// Created by sw on 12/17/2026.
//

#include <utility>
#include <filesystem>
#include <fstream>
#include <stdexcept>

#include "compiler.h"

#include <iostream>

#include "lexer.h"
#include "parser.h"


Compiler::Compiler(std::string fileName) : fileName(std::move(fileName)) {}

void Compiler::compile() const {
    if (!std::filesystem::exists(fileName)) {
        throw std::runtime_error("File does not exist: " + fileName);
    }

    if (const std::string fileExtension = std::filesystem::path(fileName).extension().string();
        fileExtension != ".whdg") {
        throw std::runtime_error("Expected extension .whdg, got " + fileExtension);
    }

    std::ifstream ifs(fileName);
    if (!ifs.is_open()) {
        throw std::runtime_error("Cannot open file " + fileName);
    }

    std::vector<Token> tokens = Lexer::lex(ifs);
    Parser parser(std::move(tokens));
    const Root root = parser.parse();
    std::cout << root << std::endl;
}