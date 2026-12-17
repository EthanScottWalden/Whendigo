//
// Created by sw on 12/17/2026.
//

#ifndef WHENDIGO_COMPILER_H
#define WHENDIGO_COMPILER_H

#pragma once
#include <string>

class Compiler {
    public:
        explicit Compiler(const std::string& fileName);

    void compile() const;

    private:
        std::string fileName;
};

#endif //WHENDIGO_COMPILER_H
