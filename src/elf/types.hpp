#pragma once

#include <cstdint>
#include <array>

namespace elf {

// ELF identification constants
constexpr std::uint8_t ELFMAG0 = 0x7f;
constexpr std::uint8_t ELFMAG1 = 'E';
constexpr std::uint8_t ELFMAG2 = 'L';
constexpr std::uint8_t ELFMAG3 = 'F';

// ELF class
enum class Class : std::uint8_t {
    NONE = 0,
    ELF32 = 1,
    ELF64 = 2
};

// ELF data encoding
enum class Data : std::uint8_t {
    NONE = 0,
    LSB = 1,  // Little endian
    MSB = 2   // Big endian
};

// ELF version
enum class Version : std::uint8_t {
    NONE = 0,
    CURRENT = 1
};

// ELF OS/ABI
enum class OsAbi : std::uint8_t {
    NONE = 0,
    SYSV = 0,
    HPUX = 1,
    NETBSD = 2,
    LINUX = 3,
    SOLARIS = 6,
    AIX = 7,
    IRIX = 8,
    FREEBSD = 9,
    OPENBSD = 12
};

// ELF type
enum class Type : std::uint16_t {
    NONE = 0,
    REL = 1,
    EXEC = 2,
    DYN = 3,
    CORE = 4
};

// ELF machine
enum class Machine : std::uint16_t {
    NONE = 0,
    X86_32 = 3,
    X86_64 = 62,
    ARM = 40,
    AARCH64 = 183,
    RISCV = 243
};

// Section header types
enum class SectionType : std::uint32_t {
    NULL_SECTION = 0,
    PROGBITS = 1,
    SYMTAB = 2,
    STRTAB = 3,
    RELA = 4,
    HASH = 5,
    DYNAMIC = 6,
    NOTE = 7,
    NOBITS = 8,
    REL = 9,
    SHLIB = 10,
    DYNSYM = 11,
    INIT_ARRAY = 14,
    FINI_ARRAY = 15,
    PREINIT_ARRAY = 16,
    GROUP = 17,
    SYMTAB_SHNDX = 18
};

// Section flags
enum class SectionFlags : std::uint64_t {
    WRITE = 0x1,
    ALLOC = 0x2,
    EXECINSTR = 0x4,
    MASKOS = 0x0f000000,
    MASKPROC = 0xf0000000
};

// Program header types
enum class ProgramType : std::uint32_t {
    NULL_SEGMENT = 0,
    LOAD = 1,
    DYNAMIC = 2,
    INTERP = 3,
    NOTE = 4,
    SHLIB = 5,
    PHDR = 6,
    TLS = 7
};

// Program header flags
enum class ProgramFlags : std::uint32_t {
    EXECUTE = 0x1,
    WRITE = 0x2,
    READ = 0x4
};

// Symbol binding
enum class SymbolBind : std::uint8_t {
    LOCAL = 0,
    GLOBAL = 1,
    WEAK = 2
};

// Symbol type
enum class SymbolType : std::uint8_t {
    NOTYPE = 0,
    OBJECT = 1,
    FUNC = 2,
    SECTION = 3,
    FILE = 4
};

// ELF32 Header
struct Elf32_Ehdr {
    std::array<std::uint8_t, 16> e_ident;
    std::uint16_t e_type;
    std::uint16_t e_machine;
    std::uint32_t e_version;
    std::uint32_t e_entry;
    std::uint32_t e_phoff;
    std::uint32_t e_shoff;
    std::uint32_t e_flags;
    std::uint16_t e_ehsize;
    std::uint16_t e_phentsize;
    std::uint16_t e_phnum;
    std::uint16_t e_shentsize;
    std::uint16_t e_shnum;
    std::uint16_t e_shstrndx;
};

// ELF64 Header
struct Elf64_Ehdr {
    std::array<std::uint8_t, 16> e_ident;
    std::uint16_t e_type;
    std::uint16_t e_machine;
    std::uint32_t e_version;
    std::uint64_t e_entry;
    std::uint64_t e_phoff;
    std::uint64_t e_shoff;
    std::uint32_t e_flags;
    std::uint16_t e_ehsize;
    std::uint16_t e_phentsize;
    std::uint16_t e_phnum;
    std::uint16_t e_shentsize;
    std::uint16_t e_shnum;
    std::uint16_t e_shstrndx;
};

// ELF32 Section Header
struct Elf32_Shdr {
    std::uint32_t sh_name;
    std::uint32_t sh_type;
    std::uint32_t sh_flags;
    std::uint32_t sh_addr;
    std::uint32_t sh_offset;
    std::uint32_t sh_size;
    std::uint32_t sh_link;
    std::uint32_t sh_info;
    std::uint32_t sh_addralign;
    std::uint32_t sh_entsize;
};

// ELF64 Section Header
struct Elf64_Shdr {
    std::uint32_t sh_name;
    std::uint32_t sh_type;
    std::uint64_t sh_flags;
    std::uint64_t sh_addr;
    std::uint64_t sh_offset;
    std::uint64_t sh_size;
    std::uint32_t sh_link;
    std::uint32_t sh_info;
    std::uint64_t sh_addralign;
    std::uint64_t sh_entsize;
};

// ELF32 Program Header
struct Elf32_Phdr {
    std::uint32_t p_type;
    std::uint32_t p_offset;
    std::uint32_t p_vaddr;
    std::uint32_t p_paddr;
    std::uint32_t p_filesz;
    std::uint32_t p_memsz;
    std::uint32_t p_flags;
    std::uint32_t p_align;
};

// ELF64 Program Header
struct Elf64_Phdr {
    std::uint32_t p_type;
    std::uint32_t p_flags;
    std::uint64_t p_offset;
    std::uint64_t p_vaddr;
    std::uint64_t p_paddr;
    std::uint64_t p_filesz;
    std::uint64_t p_memsz;
    std::uint64_t p_align;
};

// ELF32 Symbol
struct Elf32_Sym {
    std::uint32_t st_name;
    std::uint32_t st_value;
    std::uint32_t st_size;
    std::uint8_t st_info;
    std::uint8_t st_other;
    std::uint16_t st_shndx;
};

// ELF64 Symbol
struct Elf64_Sym {
    std::uint32_t st_name;
    std::uint8_t st_info;
    std::uint8_t st_other;
    std::uint16_t st_shndx;
    std::uint64_t st_value;
    std::uint64_t st_size;
};

// Strong typedefs for safety
using Offset = std::uint64_t;
using Size = std::uint64_t;
using Address = std::uint64_t;

} // namespace elf 