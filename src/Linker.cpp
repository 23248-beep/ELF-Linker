#include "../include/Linker.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>

bool Linker::readData(std::ifstream& file, void* buffer, size_t size) {
    if (!file.read(reinterpret_cast<char*>(buffer), size)) {
        return false;
    }
    return true;
}

bool Linker::parseObjectFile(const std::string& filepath) {
    // Open file in binary mode
    std::ifstream file(filepath, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filepath << "\n";
        return false;
    }

    // Read the ELF Header
    Elf64_Ehdr header;
    if (!readData(file, &header, sizeof(Elf64_Ehdr))) {
        std::cerr << "Error: Failed to read ELF header from " << filepath << "\n";
        return false;
    }

    // Validate the ELF magic number "\x7F ELF"
    if (header.e_ident[0] != 0x7F ||
        header.e_ident[1] != 'E' ||
        header.e_ident[2] != 'L' ||
        header.e_ident[3] != 'F') {
        std::cerr << "Error: " << filepath << " is not a valid ELF file\n";
        return false;
    }

    // Only support 64-bit ELF (class 2)
    if (header.e_ident[4] != 2) {
        std::cerr << "Error: " << filepath << " is not a 64-bit ELF\n";
        return false;
    }

    // Read Section Headers
    // The ELF header's e_shoff field contains the absolute byte offset from the start
    // of the file to the Section Header Table. We use seekg to jump to this offset.
    std::vector<Elf64_Shdr> section_headers(header.e_shnum);
    file.seekg(header.e_shoff, std::ios::beg);
    for (int i = 0; i < header.e_shnum; ++i) {
        if (!readData(file, &section_headers[i], sizeof(Elf64_Shdr))) {
            std::cerr << "Error: Failed to read section header " << i << " from " << filepath << "\n";
            return false;
        }
    }

    // Find .symtab and .strtab sections
    Elf64_Shdr* symtab_shdr = nullptr;
    Elf64_Shdr* strtab_shdr = nullptr;

    // The Section Header Table contains entries for all sections. 
    // The string table for symbols (.strtab) is linked by the .symtab section's sh_link field.
    // We iterate over the section headers to find SHT_SYMTAB.
    for (int i = 0; i < header.e_shnum; ++i) {
        if (section_headers[i].sh_type == SHT_SYMTAB) {
            symtab_shdr = &section_headers[i];
            
            // symtab_shdr->sh_link contains the index of the associated string table 
            // in the Section Header Table.
            uint32_t strtab_index = symtab_shdr->sh_link;
            if (strtab_index < header.e_shnum) {
                strtab_shdr = &section_headers[strtab_index];
            }
            break;
        }
    }

    if (!symtab_shdr || !strtab_shdr) {
        // Not an error, some files might just have no symbols
        return true;
    }

    // Load string table into memory
    // The string table section header (sh_offset) gives the byte offset from the file start.
    // The sh_size gives the total bytes of the string table.
    // It contains null-terminated strings packed sequentially.
    std::vector<char> strtab(strtab_shdr->sh_size);
    file.seekg(strtab_shdr->sh_offset, std::ios::beg);
    if (!readData(file, strtab.data(), strtab_shdr->sh_size)) {
        std::cerr << "Error: Failed to read string table from " << filepath << "\n";
        return false;
    }

    // Read symbols
    // Calculate the number of symbols by dividing the total size of the .symtab section 
    // by the size of a single symbol entry (sh_entsize).
    size_t num_symbols = symtab_shdr->sh_size / symtab_shdr->sh_entsize;
    
    // Jump to the absolute file offset where the array of Elf64_Sym structs begins.
    file.seekg(symtab_shdr->sh_offset, std::ios::beg);

    for (size_t i = 0; i < num_symbols; ++i) {
        Elf64_Sym sym;
        if (!readData(file, &sym, sizeof(Elf64_Sym))) {
            std::cerr << "Error: Failed to read symbol " << i << " from " << filepath << "\n";
            return false;
        }

        // String Table Mapping:
        // The st_name field of the symbol struct is an index (byte offset) into the 
        // string table we loaded earlier. We map it directly to extract the symbol's name.
        // E.g., if st_name is 10, the name string starts at strtab[10] and ends at the next '\0'.
        std::string sym_name = "";
        if (sym.st_name < strtab.size()) {
            sym_name = &strtab[sym.st_name];
        }

        // We skip empty names or local symbols like SECTION/FILE mappings for clarity in the final table
        if (sym_name.empty()) continue;

        uint8_t bind = ELF64_ST_BIND(sym.st_info);
        uint8_t type = ELF64_ST_TYPE(sym.st_info);

        ParsedSymbol parsed_sym = {
            sym_name,
            sym.st_value,
            sym.st_size,
            bind,
            type,
            sym.st_shndx,
            filepath
        };

        all_symbols.push_back(parsed_sym);

        // Keep track of resolved global symbols
        if (bind == STB_GLOBAL && sym.st_shndx != 0) {
            // st_shndx != 0 (SHN_UNDEF) means it is defined here
            resolved_symbols[sym_name] = parsed_sym;
        }
    }

    return true;
}

void Linker::printSymbols() const {
    std::cout << "========================================================================================\n";
    std::cout << std::left 
              << std::setw(25) << "Symbol Name" 
              << std::setw(15) << "Value" 
              << std::setw(10) << "Size" 
              << std::setw(10) << "Bind" 
              << std::setw(10) << "Type" 
              << "Source File" << "\n";
    std::cout << "========================================================================================\n";

    for (const auto& sym : all_symbols) {
        std::string bind_str = (sym.bind == STB_LOCAL) ? "LOCAL" : 
                               (sym.bind == STB_GLOBAL) ? "GLOBAL" : "WEAK";
                               
        std::string type_str = (sym.type == STT_FUNC) ? "FUNC" :
                               (sym.type == STT_OBJECT) ? "OBJECT" :
                               (sym.type == STT_NOTYPE) ? "NOTYPE" : "OTHER";

        // To indicate unresolved (undefined) globals:
        std::string value_str = (sym.shndx == 0) ? "UNDEF" : std::to_string(sym.value);

        std::cout << std::left 
                  << std::setw(25) << sym.name 
                  << std::setw(15) << value_str 
                  << std::setw(10) << sym.size 
                  << std::setw(10) << bind_str 
                  << std::setw(10) << type_str 
                  << sym.source_file << "\n";
    }
    std::cout << "========================================================================================\n";
}
