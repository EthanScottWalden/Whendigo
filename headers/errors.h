//
// Created by sw on 12/23/2026.
//

#ifndef WHENDIGO_ERRORS_H
#define WHENDIGO_ERRORS_H
#include <stdexcept>

class LexicalError : public std::runtime_error {
    using std::runtime_error::runtime_error;
};

class ParseError : public std::runtime_error {
    using std::runtime_error::runtime_error;
};

#endif //WHENDIGO_ERRORS_H
