#include <iostream>
#include <exception>
#include "compiler.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Wrong number of arguments; expected one file name.\nUsage: whendigo <file.whdg>" << std::endl;
        return 1;
    }

    try {
        const auto compiler = Compiler(argv[1]);
        compiler.compile();
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }


    return 0;
}