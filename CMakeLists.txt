cmake_minimum_required(VERSION 3.10)
project(ELF_Linker VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add the include directory so we can use angle brackets for headers
include_directories(include)

# Gather source files
set(SOURCES
    src/main.cpp
    src/Linker.cpp
)

# Build the executable
add_executable(elf_linker ${SOURCES})
