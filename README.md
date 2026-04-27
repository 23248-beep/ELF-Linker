# Mini ELF Linker & Symbol Resolver

A complete, production-grade C++17 project demonstrating enterprise-level systems programming, raw binary parsing, and understanding of the object file compilation pipeline.

## Overview

This project is a standalone "Mini Linker" that manually parses 64-bit ELF object files (`.o`), validates their headers, and extracts all symbols (global, local, functions, and variables). It demonstrates deep architectural knowledge of how a linker merges object files and resolves symbols. 

### Architecture & Constraints

- **Language:** Standard C++17
- **Dependencies:** **Zero external dependencies.** No `libelf` or other parsing libraries are used. The ELF parsing is built from scratch utilizing standard C++ file I/O (`std::ifstream` in binary mode).
- **Execution Constraints:** Completely non-interactive (no `std::cin` / `std::getline`). It runs completely autonomously once arguments are provided.
- **Robustness:** Validates `\x7f ELF` magic bytes and supports 64-bit class binaries.

## File Structure

- `CMakeLists.txt`: CMake build system.
- `include/ELFFormat.h`: Defines standard 64-bit ELF data structures (`Elf64_Ehdr`, `Elf64_Shdr`, `Elf64_Sym`) using fixed-size `cstdint` mapping exact byte alignments.
- `include/Linker.h`: Linker class interface, abstracting the internal tables of parsed and resolved symbols.
- `src/Linker.cpp`: Core parsing logic. Iterates through the ELF section header table, finds the `.symtab` (Symbol Table) and `.strtab` (String Table), maps them, and resolves symbols.
- `src/main.cpp`: Entry point. Parses CLI arguments and handles the linker pipeline.
- `tests/generate_test_files.sh`: Bash script to generate sample `math.c` and `main.c` objects to test symbol resolution.

## How It Works

### Parsing Binary Structure
1. **ELF Header (`Elf64_Ehdr`)**: First 64 bytes of the file. Provides offsets to the program header and section header tables.
2. **Section Header Table (`Elf64_Shdr`)**: We jump to `e_shoff` offset and iterate through headers. We search for type `SHT_SYMTAB` (`2`) to locate the symbol table.
3. **String Table Mapping**: The symbol table's section header has an `sh_link` field. This index points to the section header of its associated string table (`.strtab`).
4. **Symbol Extraction (`Elf64_Sym`)**: We jump to the offset of `.symtab` and read array entries. The `st_name` field gives us the index into `.strtab` to extract the human-readable string representation of the symbol.

## Build and Run Instructions

### 1. Generate Test Files
Generate dummy `.c` files and compile them into `.o` ELF binaries using `gcc`.

```bash
chmod +x tests/generate_test_files.sh
./tests/generate_test_files.sh
```

### 2. Build the Linker
We use CMake to build the C++ project out-of-source.

```bash
mkdir build && cd build
cmake ..
make
```

### 3. Run the Linker
Run the executable and provide the generated `.o` files.

```bash
./elf_linker ../tests/main.o ../tests/math.o
```

You will see a clean, formatted table mapping symbol names, their sizes, bindings (GLOBAL, LOCAL), types (FUNC, OBJECT), and resolutions across the files.
