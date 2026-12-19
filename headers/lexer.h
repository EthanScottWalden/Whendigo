//
// Created by sw on 12/18/2026.
//

#ifndef WHENDIGO_LEXER_H
#define WHENDIGO_LEXER_H
#include <string>

class Lexer {
    public:
        explicit Lexer(std::string fileName);
        void lex() const;

    private:
        std::string fileName;
};

#endif //WHENDIGO_LEXER_H
