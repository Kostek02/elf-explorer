# ELF Format Primer

A comprehensive guide to the Executable and Linkable Format (ELF), the standard binary format used by Linux, BSD, and other Unix-like operating systems.

## Table of Contents

1. [Introduction](#introduction)
2. [ELF File Structure](#elf-file-structure)
3. [ELF Header](#elf-header)
4. [Section Headers](#section-headers)
5. [Program Headers](#program-headers)
6. [Symbol Tables](#symbol-tables)
7. [String Tables](#string-tables)
8. [Relocation](#relocation)
9. [Dynamic Linking](#dynamic-linking)
10. [File Types](#file-types)
11. [Common Sections](#common-sections)
12. [Tools and Analysis](#tools-and-analysis)

## Introduction

The **Executable and Linkable Format (ELF)** is a standard file format for executables, object code, shared libraries, and core dumps. It was originally developed by the Unix System Laboratories and is now the standard binary format for most Unix-like operating systems.

### Key Characteristics

- **Portable**: Works across different architectures and operating systems
- **Flexible**: Supports various file types (executables, libraries, object files)
- **Extensible**: Can accommodate new features and architectures
- **Efficient**: Optimized for both static and dynamic linking

### File Types

ELF files can represent:

- **Executables**: Programs that can be run directly
- **Object Files**: Intermediate files from compilation
- **Shared Libraries**: Dynamically linked libraries (.so files)
- **Core Dumps**: Memory snapshots for debugging
- **Relocatable Files**: Files that can be linked together

## ELF File Structure

An ELF file consists of several components arranged in a specific layout:

```
+------------------+
|   ELF Header     |  <- File identification and metadata
+------------------+
| Program Headers  |  <- Loading instructions (optional)
+------------------+
| Section Headers  |  <- Section metadata (optional)
+------------------+
|   .text          |  <- Code sections
|   .data          |  <- Data sections
|   .bss           |  <- Uninitialized data
|   .rodata        |  <- Read-only data
|   .symtab        |  <- Symbol tables
|   .strtab        |  <- String tables
|   ...            |  <- Other sections
+------------------+
```

### Layout Rules

1. **ELF Header**: Always at the beginning (offset 0)
2. **Program Headers**: Immediately after ELF header (if present)
3. **Section Headers**: At the end of the file (if present)
4. **Sections**: Can be in any order between headers

## ELF Header

The ELF header is the first structure in every ELF file and contains essential metadata.

### Structure (64-bit)

```cpp
struct Elf64_Ehdr {
    unsigned char e_ident[16];  // File identification
    uint16_t      e_type;       // Object file type
    uint16_t      e_machine;    // Target architecture
    uint32_t      e_version;    // ELF format version
    uint64_t      e_entry;      // Entry point address
    uint64_t      e_phoff;      // Program header offset
    uint64_t      e_shoff;      // Section header offset
    uint32_t      e_flags;      // Processor-specific flags
    uint16_t      e_ehsize;     // ELF header size
    uint16_t      e_phentsize;  // Program header entry size
    uint16_t      e_phnum;      // Number of program headers
    uint16_t      e_shentsize;  // Section header entry size
    uint16_t      e_shnum;      // Number of section headers
    uint16_t      e_shstrndx;   // Section name string table index
};
```

### Identification Array (e_ident)

The first 16 bytes contain file identification:

```
Offset  Size  Field     Description
0       4     Magic     ELF magic number (0x7f454c46)
4       1     Class     File class (1=32-bit, 2=64-bit)
5       1     Data      Data encoding (1=little, 2=big endian)
6       1     Version   ELF version (1=current)
7       1     OS/ABI    Operating system/ABI
8       1     ABI Ver   ABI version
9       7     Padding   Reserved padding
```

### Magic Number

The ELF magic number is `0x7f454c46`, which corresponds to the ASCII string `\x7fELF`:

- `0x7f`: DEL character (127)
- `0x45`: 'E'
- `0x4c`: 'L'
- `0x46`: 'F'

### File Classes

- **ELF32** (1): 32-bit format
- **ELF64** (2): 64-bit format

### Data Encoding

- **Little Endian** (1): Intel x86, ARM (little-endian mode)
- **Big Endian** (2): PowerPC, ARM (big-endian mode)

### Object File Types

- **ET_NONE** (0): Unknown type
- **ET_REL** (1): Relocatable file
- **ET_EXEC** (2): Executable file
- **ET_DYN** (3): Shared object file
- **ET_CORE** (4): Core file

### Machine Types

Common machine types include:

- **EM_NONE** (0): Unknown machine
- **EM_386** (3): Intel 80386
- **EM_X86_64** (62): AMD x86-64
- **EM_ARM** (40): ARM
- **EM_AARCH64** (183): ARM 64-bit
- **EM_RISCV** (243): RISC-V

## Section Headers

Section headers describe the file's sections and their properties.

### Structure (64-bit)

```cpp
struct Elf64_Shdr {
    uint32_t   sh_name;      // Section name (string table index)
    uint32_t   sh_type;      // Section type
    uint64_t   sh_flags;     // Section flags
    uint64_t   sh_addr;      // Virtual address in memory
    uint64_t   sh_offset;    // File offset
    uint64_t   sh_size;      // Section size in bytes
    uint32_t   sh_link;      // Link to other section
    uint32_t   sh_info;      // Additional information
    uint64_t   sh_addralign; // Address alignment
    uint64_t   sh_entsize;   // Entry size if section holds table
};
```

### Section Types

- **SHT_NULL** (0): Inactive section
- **SHT_PROGBITS** (1): Program data
- **SHT_SYMTAB** (2): Symbol table
- **SHT_STRTAB** (3): String table
- **SHT_RELA** (4): Relocation entries with addends
- **SHT_HASH** (5): Symbol hash table
- **SHT_DYNAMIC** (6): Dynamic linking information
- **SHT_NOTE** (7): Notes
- **SHT_NOBITS** (8): Uninitialized data
- **SHT_REL** (9): Relocation entries without addends
- **SHT_SHLIB** (10): Reserved
- **SHT_DYNSYM** (11): Dynamic symbol table

### Section Flags

- **SHF_WRITE** (0x1): Writable
- **SHF_ALLOC** (0x2): Occupies memory during execution
- **SHF_EXECINSTR** (0x4): Executable
- **SHF_MERGE** (0x10): Might be merged
- **SHF_STRINGS** (0x20): Contains null-terminated strings
- **SHF_INFO_LINK** (0x40): 'sh_info' contains SHT index
- **SHF_LINK_ORDER** (0x80): Preserve order after combining
- **SHF_OS_NONCONFORMING** (0x100): Non-standard OS specific handling
- **SHF_GROUP** (0x200): Section is member of a group
- **SHF_TLS** (0x400): Section hold thread-local storage

## Program Headers

Program headers describe segments that are loaded into memory during execution.

### Structure (64-bit)

```cpp
struct Elf64_Phdr {
    uint32_t   p_type;   // Segment type
    uint32_t   p_flags;  // Segment flags
    uint64_t   p_offset; // File offset
    uint64_t   p_vaddr;  // Virtual address
    uint64_t   p_paddr;  // Physical address (unused)
    uint64_t   p_filesz; // File size
    uint64_t   p_memsz;  // Memory size
    uint64_t   p_align;  // Alignment
};
```

### Segment Types

- **PT_NULL** (0): Unused entry
- **PT_LOAD** (1): Loadable segment
- **PT_DYNAMIC** (2): Dynamic linking information
- **PT_INTERP** (3): Program interpreter path
- **PT_NOTE** (4): Auxiliary information
- **PT_SHLIB** (5): Reserved
- **PT_PHDR** (6): Program header table
- **PT_TLS** (7): Thread-local storage template

### Segment Flags

- **PF_X** (0x1): Executable
- **PF_W** (0x2): Writable
- **PF_R** (0x4): Readable

## Symbol Tables

Symbol tables contain information about symbols (functions, variables, etc.) in the file.

### Symbol Structure (64-bit)

```cpp
struct Elf64_Sym {
    uint32_t  st_name;  // Symbol name (string table index)
    unsigned char st_info;  // Symbol type and binding
    unsigned char st_other; // Symbol visibility
    uint16_t  st_shndx; // Section index
    uint64_t  st_value; // Symbol value
    uint64_t  st_size;  // Symbol size
};
```

### Symbol Types (st_info & 0xf)

- **STT_NOTYPE** (0): Symbol type is unspecified
- **STT_OBJECT** (1): Symbol is a data object
- **STT_FUNC** (2): Symbol is a code object
- **STT_SECTION** (3): Symbol associated with a section
- **STT_FILE** (4): Symbol's name is file name
- **STT_COMMON** (5): Symbol is a common data object
- **STT_TLS** (6): Symbol is thread-local data object

### Symbol Bindings (st_info >> 4)

- **STB_LOCAL** (0): Local symbol
- **STB_GLOBAL** (1): Global symbol
- **STB_WEAK** (2): Weak symbol

### Symbol Visibility (st_other & 0x3)

- **STV_DEFAULT** (0): Default visibility
- **STV_INTERNAL** (1): Internal visibility
- **STV_HIDDEN** (2): Hidden visibility
- **STV_PROTECTED** (3): Protected visibility

## String Tables

String tables store null-terminated strings referenced by other sections.

### Structure

String tables are simply arrays of null-terminated strings:

```
Offset  Content
0       \0
1       .text\0
6       .data\0
11      main\0
16      printf\0
23      ...
```

### Usage

Other sections reference strings by their offset in the string table:

```cpp
// Example: Symbol table entry
Elf64_Sym sym;
sym.st_name = 16;  // Points to "main" in string table
```

## Relocation

Relocation entries describe how to modify references when the file is loaded.

### Relocation Structure (64-bit)

```cpp
struct Elf64_Rela {
    uint64_t r_offset;  // Address to relocate
    uint64_t r_info;    // Symbol and relocation type
    int64_t  r_addend;  // Addend
};
```

### Relocation Types (r_info & 0xffffffff)

Common x86-64 relocation types:

- **R_X86_64_NONE** (0): No relocation
- **R_X86_64_64** (1): Direct 64-bit
- **R_X86_64_PC32** (2): PC-relative 32-bit
- **R_X86_64_GOT32** (3): 32-bit GOT entry
- **R_X86_64_PLT32** (4): 32-bit PLT entry
- **R_X86_64_COPY** (5): Copy symbol at runtime
- **R_X86_64_GLOB_DAT** (6): Create GOT entry
- **R_X86_64_JUMP_SLOT** (7): Create PLT entry
- **R_X86_64_RELATIVE** (8): Adjust by program base
- **R_X86_64_GOTPCREL** (9): 32-bit PC-relative GOT entry

## Dynamic Linking

Dynamic linking allows programs to use shared libraries at runtime.

### Dynamic Structure (64-bit)

```cpp
struct Elf64_Dyn {
    int64_t d_tag;   // Dynamic entry type
    uint64_t d_val;  // Integer value
};
```

### Dynamic Tags

- **DT_NULL** (0): Marks end of dynamic array
- **DT_NEEDED** (1): Name of needed library
- **DT_PLTRELSZ** (2): Size of PLT relocation entries
- **DT_PLTGOT** (3): Address of PLT/GOT
- **DT_HASH** (4): Address of symbol hash table
- **DT_STRTAB** (5): Address of string table
- **DT_SYMTAB** (6): Address of symbol table
- **DT_RELA** (7): Address of relocation table
- **DT_RELASZ** (8): Size of relocation table
- **DT_RELAENT** (9): Size of relocation entry
- **DT_STRSZ** (10): Size of string table
- **DT_SYMENT** (11): Size of symbol table entry
- **DT_INIT** (12): Address of initialization function
- **DT_FINI** (13): Address of termination function
- **DT_SONAME** (14): Name of shared object
- **DT_RPATH** (15): Library search path
- **DT_SYMBOLIC** (16): Start symbol search here
- **DT_REL** (17): Address of relocation table
- **DT_RELSZ** (18): Size of relocation table
- **DT_RELENT** (19): Size of relocation entry
- **DT_PLTREL** (20): Type of PLT relocation entry
- **DT_DEBUG** (21): For debugging
- **DT_TEXTREL** (22): Relocation might modify .text
- **DT_JMPREL** (23): Address of PLT-only relocations
- **DT_BIND_NOW** (24): Process relocations immediately
- **DT_INIT_ARRAY** (25): Address of initialization array
- **DT_FINI_ARRAY** (26): Address of termination array
- **DT_INIT_ARRAYSZ** (27): Size of initialization array
- **DT_FINI_ARRAYSZ** (28): Size of termination array
- **DT_RUNPATH** (29): Library search path
- **DT_FLAGS** (30): Flags for the object
- **DT_ENCODING** (31): Start of encoded range
- **DT_PREINIT_ARRAY** (32): Address of pre-initialization array
- **DT_PREINIT_ARRAYSZ** (33): Size of pre-initialization array

## File Types

### Relocatable Files (.o)

- **Purpose**: Intermediate files from compilation
- **Linking**: Can be linked with other object files
- **Execution**: Cannot be executed directly
- **Sections**: Contains sections but no segments

### Executable Files

- **Purpose**: Programs that can be run directly
- **Loading**: Loaded into memory by the kernel
- **Segments**: Contains loadable segments
- **Entry Point**: Has a valid entry point address

### Shared Object Files (.so)

- **Purpose**: Dynamically linked libraries
- **Loading**: Loaded at runtime by the dynamic linker
- **Position Independent**: Can be loaded at any address
- **Symbols**: Exports symbols for other programs

### Core Files

- **Purpose**: Memory snapshots for debugging
- **Generation**: Created when programs crash
- **Content**: Contains memory segments and registers
- **Analysis**: Used by debuggers to analyze crashes

## Common Sections

### Code Sections

- **.text**: Executable code
- **.init**: Initialization code
- **.fini**: Termination code
- **.plt**: Procedure linkage table

### Data Sections

- **.data**: Initialized data
- **.bss**: Uninitialized data (zero-initialized)
- **.rodata**: Read-only data
- **.data.rel.ro**: Read-only relocatable data

### Symbol Information

- **.symtab**: Symbol table
- **.dynsym**: Dynamic symbol table
- **.strtab**: String table
- **.dynstr**: Dynamic string table
- **.hash**: Symbol hash table
- **.gnu.hash**: GNU hash table

### Relocation

- **.rel.text**: Text section relocations
- **.rel.data**: Data section relocations
- **.rela.text**: Text section relocations with addends
- **.rela.data**: Data section relocations with addends

### Dynamic Linking

- **.dynamic**: Dynamic linking information
- **.got**: Global offset table
- **.got.plt**: PLT global offset table
- **.dynsym**: Dynamic symbol table
- **.dynstr**: Dynamic string table

### Debugging

- **.debug_info**: Debug information
- **.debug_line**: Line number information
- **.debug_abbrev**: Debug abbreviation tables
- **.debug_str**: Debug string table

### Notes

- **.note.gnu.build-id**: Build ID
- **.note.ABI-tag**: ABI information
- **.note.gnu.property**: GNU property notes

## Tools and Analysis

### Command Line Tools

#### readelf
```bash
# Display ELF header
readelf -h file

# Display section headers
readelf -S file

# Display program headers
readelf -l file

# Display symbol table
readelf -s file

# Display dynamic section
readelf -d file
```

#### objdump
```bash
# Disassemble code
objdump -d file

# Display section contents
objdump -s file

# Display symbol table
objdump -t file

# Display file header
objdump -f file
```

#### nm
```bash
# Display symbols
nm file

# Display dynamic symbols
nm -D file

# Display undefined symbols
nm -u file
```

#### ldd
```bash
# Display shared library dependencies
ldd file
```

### Analysis Techniques

#### Basic Analysis
1. **File Type**: Check ELF header for file class and type
2. **Architecture**: Identify target machine
3. **Entry Point**: Find program entry point
4. **Sections**: List all sections and their properties
5. **Symbols**: Examine exported and imported symbols

#### Security Analysis
1. **Permissions**: Check section flags for executable/writable
2. **Dependencies**: Identify shared library dependencies
3. **Symbols**: Look for suspicious function names
4. **Strings**: Extract and analyze embedded strings
5. **Imports**: Check imported functions for malicious APIs

#### Performance Analysis
1. **Section Sizes**: Analyze code and data sizes
2. **Alignment**: Check section alignment for performance
3. **Symbols**: Identify hot functions and data structures
4. **Dependencies**: Analyze library dependency tree

### Common Patterns

#### Malware Analysis
- Look for packed/obfuscated sections
- Check for unusual section names
- Analyze import tables for suspicious APIs
- Examine string tables for indicators

#### Vulnerability Research
- Identify vulnerable functions
- Check for stack canaries and ASLR
- Analyze control flow
- Look for buffer overflow patterns

#### Performance Optimization
- Profile hot code paths
- Analyze memory layout
- Check for cache-friendly data structures
- Optimize symbol resolution

## Conclusion

ELF is a complex but well-designed format that provides:

- **Flexibility**: Supports various file types and architectures
- **Efficiency**: Optimized for both static and dynamic linking
- **Extensibility**: Can accommodate new features and requirements
- **Standardization**: Widely supported across Unix-like systems

Understanding ELF is essential for:

- **System Programming**: Writing loaders and linkers
- **Security Analysis**: Malware analysis and vulnerability research
- **Performance Optimization**: Analyzing and optimizing binaries
- **Debugging**: Understanding program structure and behavior

This primer provides the foundation for working with ELF files and understanding binary analysis tools and techniques. 