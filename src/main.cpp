#include <iostream>
#include "../include/Linker.h"

int main(int argc, char* argv[]) {
    // We require exactly two object files
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <file1.o> <file2.o>\n";
        return 1;
    }

    std::string file1 = argv[1];
    std::string file2 = argv[2];

    Linker linker;

    std::cout << "Parsing " << file1 << "...\n";
    if (!linker.parseObjectFile(file1)) {
        return 1;
    }

    std::cout << "Parsing " << file2 << "...\n";
    if (!linker.parseObjectFile(file2)) {
        return 1;
    }

    std::cout << "\nParsed Symbol Table:\n";
    linker.printSymbols();

    return 0;
}
