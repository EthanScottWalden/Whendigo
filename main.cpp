#include <iostream>
#include "CompilerSource/compiler.h"

int main() {
    auto compiler = Compiler("john.bungulus");
    compiler.compile();
}
