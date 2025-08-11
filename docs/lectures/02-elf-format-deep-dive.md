# Lecture 2: ELF Format Deep Dive

## Introduction

In this lecture, we'll explore the Executable and Linkable Format (ELF) in detail. ELF is the standard binary format for Linux systems, and understanding its structure is essential for binary analysis and reverse engineering.

## Learning Objectives

By the end of this lecture, you will understand:
- The overall structure of ELF files
- ELF headers and their fields
- Section headers and their purposes
- Program headers (segments) and memory layout
- Symbol tables and string tables
- How to analyze ELF files manually and with tools

## 1. ELF File Overview

### 1.1 What is ELF?

ELF (Executable and Linkable Format) is a standard file format for:
- **Executables**: Programs that can be run directly
- **Object files**: Intermediate files from compilation
- **Shared libraries**: Code that can be loaded at runtime
- **Core dumps**: Memory snapshots for debugging

### 1.2 ELF File Structure

```
┌─────────────────────────────────────────────────────────────┐
│                    ELF File Layout                          │
├─────────────────────────────────────────────────────────────┤
│  ELF Header (64 bytes)                                      │
│  ├─ Magic number, class, data, version, OS/ABI, type, etc. │
├─────────────────────────────────────────────────────────────┤
│  Program Headers (Segments)                                 │
│  ├─ PT_LOAD, PT_DYNAMIC, PT_INTERP, etc.                   │
├─────────────────────────────────────────────────────────────┤
│  Section Headers                                            │
│  ├─ .text, .data, .rodata, .bss, .symtab, etc.             │
├─────────────────────────────────────────────────────────────┤
│  Section Data                                               │
│  ├─ Actual code, data, strings, symbols, etc.              │
└─────────────────────────────────────────────────────────────┘
```

### 1.3 ELF File Types

| Type | Description | Example |
|------|-------------|---------|
| **ET_REL** | Relocatable object file | `.o` files from compilation |
| **ET_EXEC** | Executable file | Binary programs |
| **ET_DYN** | Shared object file | `.so` libraries |
| **ET_CORE** | Core dump file | Crash dumps |

## 2. ELF Header Analysis

### 2.1 ELF Header Structure

The ELF header is always the first 64 bytes (ELF64) or 52 bytes (ELF32) of the file:

```c
typedef struct {
    unsigned char e_ident[16];    // Magic number and identification
    uint16_t      e_type;         // Object file type
    uint16_t      e_machine;      // Target architecture
    uint32_t      e_version;      // ELF version
    uint64_t      e_entry;        // Entry point address
    uint64_t      e_phoff;        // Program header offset
    uint64_t      e_shoff;        // Section header offset
    uint32_t      e_flags;        // Processor-specific flags
    uint16_t      e_ehsize;       // ELF header size
    uint16_t      e_phentsize;    // Program header entry size
    uint16_t      e_phnum;        // Number of program headers
    uint16_t      e_shentsize;    // Section header entry size
    uint16_t      e_shnum;        // Number of section headers
    uint16_t      e_shstrndx;     // Section name string table index
} Elf64_Ehdr;
```

### 2.2 Magic Number and Identification

The first 16 bytes contain the ELF identification:

```
Offset  Size  Field     Value     Description
0x00    4     Magic     \x7fELF   ELF magic number
0x04    1     Class     0x01/0x02 32-bit/64-bit
0x05    1     Data      0x01/0x02 Little/Big endian
0x06    1     Version   0x01      ELF version
0x07    1     OS/ABI    0x00      System V ABI
0x08    8     Padding   0x00      Reserved
```

### 2.3 Key Header Fields

#### Entry Point (`e_entry`)
- **Address** where execution begins
- **Virtual address** in memory, not file offset
- **Critical for** understanding program startup

#### Program Header Offset (`e_phoff`)
- **File offset** to program header table
- **Used by** the loader to map segments into memory

#### Section Header Offset (`e_shoff`)
- **File offset** to section header table
- **Used by** analysis tools to examine sections

#### Section Name String Table Index (`e_shstrndx`)
- **Index** into section header table
- **Points to** the section containing section names

## 3. Section Headers

### 3.1 Section Header Structure

```c
typedef struct {
    uint32_t   sh_name;      // Section name (string table index)
    uint32_t   sh_type;      // Section type
    uint64_t   sh_flags;     // Section flags
    uint64_t   sh_addr;      // Virtual address in memory
    uint64_t   sh_offset;    // File offset
    uint64_t   sh_size;      // Section size in bytes
    uint32_t   sh_link;      // Link to other section
    uint32_t   sh_info;      // Additional information
    uint64_t   sh_addralign; // Address alignment
    uint64_t   sh_entsize;   // Entry size for tables
} Elf64_Shdr;
```

### 3.2 Common Section Types

| Type | Name | Purpose |
|------|------|---------|
| **SHT_NULL** | - | Marks unused section header |
| **SHT_PROGBITS** | .text, .data, .rodata | Program data |
| **SHT_SYMTAB** | .symtab | Symbol table |
| **SHT_STRTAB** | .strtab, .shstrtab | String table |
| **SHT_RELA** | .rela.text, .rela.data | Relocation entries |
| **SHT_HASH** | .hash | Symbol hash table |
| **SHT_DYNAMIC** | .dynamic | Dynamic linking information |
| **SHT_NOTE** | .note | Vendor-specific information |
| **SHT_NOBITS** | .bss | Uninitialized data |

### 3.3 Section Flags

| Flag | Name | Description |
|------|------|-------------|
| **SHF_WRITE** | W | Section is writable |
| **SHF_ALLOC** | A | Section occupies memory |
| **SHF_EXECINSTR** | X | Section contains executable code |
| **SHF_MERGE** | M | Section can be merged |
| **SHF_STRINGS** | S | Section contains null-terminated strings |
| **SHF_INFO_LINK** | I | Section has info field |
| **SHF_LINK_ORDER** | L | Section has link order |
| **SHF_OS_NONCONFORMING** | O | Section requires OS-specific processing |
| **SHF_GROUP** | G | Section is a member of a group |
| **SHF_TLS** | T | Section holds thread-local storage |

### 3.4 Important Sections

#### .text Section
- **Contains** executable code
- **Flags** SHF_ALLOC | SHF_EXECINSTR
- **Purpose** Main program instructions

#### .data Section
- **Contains** initialized global variables
- **Flags** SHF_ALLOC | SHF_WRITE
- **Purpose** Read-write data

#### .rodata Section
- **Contains** read-only data (constants, strings)
- **Flags** SHF_ALLOC
- **Purpose** Constants and string literals

#### .bss Section
- **Contains** uninitialized global variables
- **Flags** SHF_ALLOC | SHF_WRITE
- **Purpose** Zero-initialized data

#### .symtab Section
- **Contains** symbol table entries
- **Type** SHT_SYMTAB
- **Purpose** Debugging and linking information

#### .strtab Section
- **Contains** null-terminated strings
- **Type** SHT_STRTAB
- **Purpose** Symbol names and other strings

## 4. Program Headers (Segments)

### 4.1 Program Header Structure

```c
typedef struct {
    uint32_t   p_type;   // Segment type
    uint32_t   p_flags;  // Segment flags
    uint64_t   p_offset; // File offset
    uint64_t   p_vaddr;  // Virtual address
    uint64_t   p_paddr;  // Physical address (unused)
    uint64_t   p_filesz; // File size
    uint64_t   p_memsz;  // Memory size
    uint64_t   p_align;  // Alignment
} Elf64_Phdr;
```

### 4.2 Segment Types

| Type | Name | Purpose |
|------|------|---------|
| **PT_NULL** | - | Unused entry |
| **PT_LOAD** | - | Loadable segment |
| **PT_DYNAMIC** | - | Dynamic linking information |
| **PT_INTERP** | - | Program interpreter path |
| **PT_NOTE** | - | Auxiliary information |
| **PT_SHLIB** | - | Reserved |
| **PT_PHDR** | - | Program header table |
| **PT_TLS** | - | Thread-local storage |

### 4.3 Segment Flags

| Flag | Name | Description |
|------|------|-------------|
| **PF_X** | Execute | Segment is executable |
| **PF_W** | Write | Segment is writable |
| **PF_R** | Read | Segment is readable |

### 4.4 Memory Layout

Program headers define how the file is mapped into memory:

```
Virtual Memory Layout:
┌─────────────────────────────────────────────────────────────┐
│  High Address                                               │
├─────────────────────────────────────────────────────────────┤
│  Stack                                                      │
│  ↓                                                          │
├─────────────────────────────────────────────────────────────┤
│  Shared Libraries                                           │
│  ↓                                                          │
├─────────────────────────────────────────────────────────────┤
│  Heap                                                       │
│  ↑                                                          │
├─────────────────────────────────────────────────────────────┤
│  Data Segment (.data, .bss)                                 │
│  ↑                                                          │
├─────────────────────────────────────────────────────────────┤
│  Code Segment (.text)                                       │
│  ↑                                                          │
├─────────────────────────────────────────────────────────────┤
│  Low Address                                                │
└─────────────────────────────────────────────────────────────┘
```

## 5. Symbol Tables

### 5.1 Symbol Table Entry

```c
typedef struct {
    uint32_t  st_name;   // Symbol name (string table index)
    unsigned char st_info; // Symbol type and binding
    unsigned char st_other; // Symbol visibility
    uint16_t  st_shndx;  // Section header index
    uint64_t  st_value;  // Symbol value
    uint64_t  st_size;   // Symbol size
} Elf64_Sym;
```

### 5.2 Symbol Types

| Type | Name | Description |
|------|------|-------------|
| **STT_NOTYPE** | - | Symbol type is not specified |
| **STT_OBJECT** | - | Symbol is a data object |
| **STT_FUNC** | - | Symbol is a function |
| **STT_SECTION** | - | Symbol is a section |
| **STT_FILE** | - | Symbol is a source file |
| **STT_COMMON** | - | Symbol is a common block |
| **STT_TLS** | - | Symbol is thread-local storage |

### 5.3 Symbol Bindings

| Binding | Name | Description |
|---------|------|-------------|
| **STB_LOCAL** | - | Local symbol (not visible outside object) |
| **STB_GLOBAL** | - | Global symbol (visible to other objects) |
| **STB_WEAK** | - | Weak symbol (can be overridden) |

## 6. Practical Analysis with ELF Explorer

### 6.1 Basic Analysis

```bash
# Show ELF header
./elf-explore program --header

# Show sections (when implemented)
./elf-explore program --sections

# Show segments (when implemented)
./elf-explore program --segments

# Extract strings
./elf-explore program --strings .rodata

# Hex dump section
./elf-explore program --dump .text
```

### 6.2 Manual Analysis Steps

1. **Examine ELF Header**:
   ```bash
   readelf -h program
   ```

2. **List Sections**:
   ```bash
   readelf -S program
   ```

3. **List Segments**:
   ```bash
   readelf -l program
   ```

4. **Show Symbols**:
   ```bash
   readelf -s program
   ```

5. **Extract Strings**:
   ```bash
   strings program
   ```

### 6.3 Advanced Analysis

#### Disassembly
```bash
# Disassemble .text section
objdump -d program

# Show all sections
objdump -s program

# Show file headers
objdump -f program
```

#### Dynamic Analysis
```bash
# Trace system calls
strace ./program

# Trace library calls
ltrace ./program

# Interactive debugging
gdb ./program
```

## 7. Security Analysis with ELF

### 7.1 Malware Indicators

#### Suspicious Sections
- **Unusual section names** (e.g., `.malware`, `.backdoor`)
- **Hidden sections** (names starting with `.`)
- **Overlapping sections** (sections that overlap in memory)

#### Suspicious Symbols
- **Obfuscated names** (random strings, encoded names)
- **Suspicious function names** (e.g., `steal_password`, `backdoor`)
- **Missing symbols** (stripped binaries)

#### Suspicious Strings
- **Hardcoded IP addresses**
- **Suspicious URLs**
- **Encoded/encrypted strings**
- **Command strings**

### 7.2 Analysis Techniques

#### Static Analysis
1. **Header analysis**: Check for anomalies in ELF header
2. **Section analysis**: Examine section types, flags, and content
3. **Symbol analysis**: Look for suspicious function names
4. **String analysis**: Search for hardcoded data

#### Dynamic Analysis
1. **System call monitoring**: Watch for suspicious system calls
2. **Network monitoring**: Check for network connections
3. **File system monitoring**: Watch for file operations
4. **Memory analysis**: Examine process memory

## 8. Hands-on Exercise

### 8.1 Create a Test Program

```c
#include <stdio.h>
#include <string.h>

const char* secret = "This is a secret string";
int global_var = 42;

void print_secret() {
    printf("Secret: %s\n", secret);
}

int main() {
    int local_var = 10;
    printf("Hello, World!\n");
    printf("Global: %d, Local: %d\n", global_var, local_var);
    print_secret();
    return 0;
}
```

### 8.2 Analysis Tasks

1. **Compile the program**:
   ```bash
   gcc -o test_program test_program.c
   ```

2. **Use ELF Explorer**:
   ```bash
   ./elf-explore test_program --header
   ```

3. **Manual analysis**:
   ```bash
   readelf -h test_program
   readelf -S test_program
   readelf -s test_program
   strings test_program
   ```

4. **Answer these questions**:
   - What is the entry point address?
   - How many sections are there?
   - What sections contain the strings?
   - What symbols are defined?
   - What is the size of the .text section?

## 9. Conclusion

### 9.1 Key Takeaways

- **ELF files have a well-defined structure** with headers, sections, and segments
- **Section headers** describe file layout and content
- **Program headers** define memory mapping
- **Symbol tables** provide debugging and linking information
- **Tools like ELF Explorer** make analysis accessible

### 9.2 Next Steps

In the next lecture, we'll explore:
- **Advanced ELF analysis techniques**
- **Dynamic linking and libraries**
- **Relocations and symbol resolution**
- **Real-world malware analysis**

### 9.3 Resources

- **ELF Specification**: [Linux Foundation ELF Documentation](https://refspecs.linuxfoundation.org/)
- **Tools**: readelf, objdump, strings, ELF Explorer
- **Books**: "Linkers and Loaders" by John Levine

---

**Next Lecture**: [Advanced ELF Analysis](03-advanced-elf-analysis.md) 