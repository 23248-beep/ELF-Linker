#ifndef ELF_FORMAT_H
#define ELF_FORMAT_H

#include <cstdint>

// Standard 64-bit ELF types
typedef uint64_t Elf64_Addr;
typedef uint64_t Elf64_Off;
typedef uint16_t Elf64_Half;
typedef uint32_t Elf64_Word;
typedef int32_t  Elf64_Sword;
typedef uint64_t Elf64_Xword;
typedef int64_t  Elf64_Sxword;

#define EI_NIDENT 16

// ELF Header
struct Elf64_Ehdr {
    unsigned char e_ident[EI_NIDENT]; /* Magic number and other info */
    Elf64_Half    e_type;             /* Object file type */
    Elf64_Half    e_machine;          /* Architecture */
    Elf64_Word    e_version;          /* Object file version */
    Elf64_Addr    e_entry;            /* Entry point virtual address */
    Elf64_Off     e_phoff;            /* Program header table file offset */
    Elf64_Off     e_shoff;            /* Section header table file offset */
    Elf64_Word    e_flags;            /* Processor-specific flags */
    Elf64_Half    e_ehsize;           /* ELF header size in bytes */
    Elf64_Half    e_phentsize;        /* Program header table entry size */
    Elf64_Half    e_phnum;            /* Program header table entry count */
    Elf64_Half    e_shentsize;        /* Section header table entry size */
    Elf64_Half    e_shnum;            /* Section header table entry count */
    Elf64_Half    e_shstrndx;         /* Section header string table index */
};

// Section Header
struct Elf64_Shdr {
    Elf64_Word    sh_name;            /* Section name (string tbl index) */
    Elf64_Word    sh_type;            /* Section type */
    Elf64_Xword   sh_flags;           /* Section flags */
    Elf64_Addr    sh_addr;            /* Section virtual addr at execution */
    Elf64_Off     sh_offset;          /* Section file offset */
    Elf64_Xword   sh_size;            /* Section size in bytes */
    Elf64_Word    sh_link;            /* Link to another section */
    Elf64_Word    sh_info;            /* Additional section information */
    Elf64_Xword   sh_addralign;       /* Section alignment */
    Elf64_Xword   sh_entsize;         /* Entry size if section holds table */
};

// Special Section Types
#define SHT_SYMTAB  2
#define SHT_STRTAB  3

// Symbol Table Entry
struct Elf64_Sym {
    Elf64_Word    st_name;            /* Symbol name (string tbl index) */
    unsigned char st_info;            /* Symbol type and binding */
    unsigned char st_other;           /* Symbol visibility */
    Elf64_Half    st_shndx;           /* Section index */
    Elf64_Addr    st_value;           /* Symbol value */
    Elf64_Xword   st_size;            /* Symbol size */
};

// Binding types (extracted from st_info)
#define ELF64_ST_BIND(info)          ((info) >> 4)
#define STB_LOCAL  0
#define STB_GLOBAL 1
#define STB_WEAK   2

// Symbol types (extracted from st_info)
#define ELF64_ST_TYPE(info)          ((info) & 0xf)
#define STT_NOTYPE  0
#define STT_OBJECT  1
#define STT_FUNC    2
#define STT_SECTION 3
#define STT_FILE    4

#endif // ELF_FORMAT_H
