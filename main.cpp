#include <iostream>
#include "compiler.h"

int main() {
    auto compiler = Compiler("johnbungulus.whdg");
    compiler.compile();
}
