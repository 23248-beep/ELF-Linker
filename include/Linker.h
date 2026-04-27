#ifndef LINKER_H
#define LINKER_H

#include <string>
#include <vector>
#include <unordered_map>
#include "ELFFormat.h"

// Represents a symbol parsed from an object file
struct ParsedSymbol {
    std::string name;
    uint64_t value;
    uint64_t size;
    uint8_t bind;
    uint8_t type;
    uint16_t shndx;
    std::string source_file;
};

class Linker {
public:
    Linker() = default;

    // Parses a single ELF object file and extracts its symbols
    bool parseObjectFile(const std::string& filepath);

    // Prints the resolved symbol table
    void printSymbols() const;

private:
    // Helper to read the exact amount of bytes from a stream
    bool readData(std::ifstream& file, void* buffer, size_t size);

    // All symbols parsed from all loaded object files
    std::vector<ParsedSymbol> all_symbols;
    
    // Simple symbol table mapping symbol name to its definition
    std::unordered_map<std::string, ParsedSymbol> resolved_symbols;
};

#endif // LINKER_H
