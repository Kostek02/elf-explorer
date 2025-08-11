# ELF Explorer API Reference v0.1

This document provides the complete API reference for ELF Explorer v0.1, covering all public interfaces, classes, and functions.

## Table of Contents

1. [Core Namespaces](#core-namespaces)
2. [ELF Module](#elf-module)
3. [CLI Module](#cli-module)
4. [Formatting Module](#formatting-module)
5. [Utility Module](#utility-module)
6. [Error Handling](#error-handling)

## Core Namespaces

### `elf`
The main namespace containing all ELF parsing functionality.

### `cli`
Command-line interface parsing and argument handling.

### `fmt`
Output formatting and display utilities.

### `util`
Utility functions and error handling.

## ELF Module

### Header Class

**File**: `src/elf/header.hpp`

The `Header` class represents an ELF file header and provides access to header information.

```cpp
namespace elf {

class Header {
public:
    // Constructor
    static util::Expected<Header> from_reader(const Reader& reader);
    
    // Getters
    ELFClass get_class() const;
    ELFData get_data() const;
    ELFVersion get_version() const;
    ELFOSABI get_osabi() const;
    ELFType get_type() const;
    ELFMachine get_machine() const;
    
    // Validation
    bool is_valid() const;
    std::string get_class_string() const;
    std::string get_data_string() const;
    std::string get_version_string() const;
    std::string get_osabi_string() const;
    std::string get_type_string() const;
    std::string get_machine_string() const;
};

} // namespace elf
```

**Methods**:

- `from_reader(const Reader& reader)`: Creates a Header from a Reader instance
- `get_class()`: Returns the ELF class (32-bit or 64-bit)
- `get_data()`: Returns the data encoding (little/big endian)
- `get_version()`: Returns the ELF version
- `get_osabi()`: Returns the OS/ABI identifier
- `get_type()`: Returns the object file type
- `get_machine()`: Returns the target machine architecture
- `is_valid()`: Returns true if the header is valid
- `get_*_string()`: Returns human-readable string representations

### Parser Class

**File**: `src/elf/parser.hpp`

The main entry point for ELF file parsing.

```cpp
namespace elf {

class Parser {
public:
    // Factory methods
    static util::Expected<Parser> from_file(const std::string& filename);
    static util::Expected<Parser> from_buffer(const std::vector<uint8_t>& buffer);
    
    // Parsing methods
    util::Expected<Header> get_header() const;
    util::Expected<Sections> get_sections() const;
    util::Expected<Segments> get_segments() const;
    util::Expected<Symbols> get_symbols() const;
    util::Expected<Strings> get_strings(const std::string& section_name) const;
    util::Expected<std::string> dump_section(const std::string& section_name) const;
    
private:
    Reader reader_;
    Header header_;
};

} // namespace elf
```

**Methods**:

- `from_file(const std::string& filename)`: Creates a Parser from a file
- `from_buffer(const std::vector<uint8_t>& buffer)`: Creates a Parser from memory
- `get_header()`: Returns the ELF header
- `get_sections()`: Returns section headers (v0.2)
- `get_segments()`: Returns program headers (v0.2)
- `get_symbols()`: Returns symbol table (v0.3)
- `get_strings(section_name)`: Returns strings from a section (v0.2)
- `dump_section(section_name)`: Returns hex dump of section (v0.3)

### Reader Class

**File**: `src/elf/reader.hpp`

Safe binary file reading with bounds checking.

```cpp
namespace elf {

class Reader {
public:
    // Constructors
    Reader(const std::vector<uint8_t>& buffer);
    Reader(const std::string& filename);
    
    // Reading methods
    util::Expected<uint8_t> read_u8(size_t offset) const;
    util::Expected<uint16_t> read_u16(size_t offset) const;
    util::Expected<uint32_t> read_u32(size_t offset) const;
    util::Expected<uint64_t> read_u64(size_t offset) const;
    util::Expected<std::string> read_string(size_t offset, size_t max_length) const;
    util::Expected<std::vector<uint8_t>> read_bytes(size_t offset, size_t length) const;
    
    // Utility methods
    size_t size() const;
    bool is_valid_offset(size_t offset) const;
    bool is_valid_range(size_t offset, size_t length) const;
};

} // namespace elf
```

**Methods**:

- `read_u8/u16/u32/u64(offset)`: Read unsigned integers at offset
- `read_string(offset, max_length)`: Read null-terminated string
- `read_bytes(offset, length)`: Read raw bytes
- `size()`: Returns total buffer size
- `is_valid_offset(offset)`: Check if offset is within bounds
- `is_valid_range(offset, length)`: Check if range is within bounds

### Types

**File**: `src/elf/types.hpp`

ELF format constants and enumerations.

```cpp
namespace elf {

// ELF Classes
enum class ELFClass : uint8_t {
    ELF32 = 1,
    ELF64 = 2
};

// Data Encoding
enum class ELFData : uint8_t {
    LITTLE_ENDIAN = 1,
    BIG_ENDIAN = 2
};

// ELF Version
enum class ELFVersion : uint8_t {
    CURRENT = 1
};

// OS/ABI
enum class ELFOSABI : uint8_t {
    SYSTEM_V = 0,
    HP_UX = 1,
    NETBSD = 2,
    LINUX = 3,
    SOLARIS = 6,
    AIX = 7,
    IRIX = 8,
    FREEBSD = 9,
    TRU64 = 10,
    MODESTO = 11,
    OPENBSD = 12
};

// Object File Types
enum class ELFType : uint16_t {
    NONE = 0,
    REL = 1,
    EXEC = 2,
    DYN = 3,
    CORE = 4
};

// Machine Types
enum class ELFMachine : uint16_t {
    NONE = 0,
    X86 = 3,
    X86_64 = 62,
    ARM = 40,
    AARCH64 = 183,
    RISCV = 243
};

// Header structure
struct ELFHeader {
    uint8_t e_ident[16];
    uint16_t e_type;
    uint16_t e_machine;
    uint32_t e_version;
    uint64_t e_entry;
    uint64_t e_phoff;
    uint64_t e_shoff;
    uint32_t e_flags;
    uint16_t e_ehsize;
    uint16_t e_phentsize;
    uint16_t e_phnum;
    uint16_t e_shentsize;
    uint16_t e_shnum;
    uint16_t e_shstrndx;
};

} // namespace elf
```

## CLI Module

### Arguments Struct

**File**: `src/cli/args.hpp`

Command-line argument structure.

```cpp
namespace cli {

struct Arguments {
    std::string input_file;
    bool show_header = false;
    bool show_sections = false;
    bool show_segments = false;
    bool show_symbols = false;
    std::vector<std::string> strings_sections;
    std::string dump_section;
    std::string grep_pattern;
    std::string diff_file;
    bool json_output = false;
    bool quiet = false;
    bool color_output = false;
};

} // namespace cli
```

### Functions

**File**: `src/cli/args.cpp`

```cpp
namespace cli {

// Parse command line arguments
util::Expected<Arguments> parse_args(int argc, char* argv[]);

// Print usage information
void print_usage(const char* program_name);

// Print version information
void print_version();

} // namespace cli
```

## Formatting Module

### Table Class

**File**: `src/fmt/table.hpp`

Pretty table formatting for output.

```cpp
namespace fmt {

class Table {
public:
    // Add columns and rows
    void add_column(const std::string& name);
    void add_row(const std::vector<std::string>& values);
    
    // Formatting
    std::string to_string() const;
    void print(std::ostream& os = std::cout) const;
    
    // Configuration
    void set_padding(size_t padding);
    void set_separator(const std::string& separator);
};

} // namespace fmt
```

### Functions

```cpp
namespace fmt {

// Print ELF header
void print_header(const elf::Header& header, bool json = false);

// Print sections (v0.2)
void print_sections(const elf::Sections& sections, bool json = false);

// Print segments (v0.2)
void print_segments(const elf::Segments& segments, bool json = false);

// Print symbols (v0.3)
void print_symbols(const elf::Symbols& symbols, bool json = false);

} // namespace fmt
```

## Utility Module

### Error Handling

**File**: `src/util/error.hpp`

```cpp
namespace util {

// Error codes
enum class ErrorCode {
    SUCCESS = 0,
    INVALID_ARGUMENTS,
    FILE_NOT_FOUND,
    FILE_READ_ERROR,
    INVALID_ELF_FORMAT,
    UNSUPPORTED_FEATURE,
    OUT_OF_BOUNDS,
    INVALID_OFFSET,
    INVALID_SECTION,
    INVALID_SYMBOL
};

// Error class
class Error {
public:
    Error(ErrorCode code, const std::string& message);
    ErrorCode code() const;
    const std::string& message() const;
    std::string to_string() const;
};

// Expected template
template<typename T>
class Expected {
public:
    // Constructors
    Expected(const T& value);
    Expected(T&& value);
    Expected(const Error& error);
    
    // Access
    bool has_value() const;
    const T& value() const;
    T& value();
    const Error& error() const;
    
    // Operators
    explicit operator bool() const;
    const T* operator->() const;
    T* operator->();
    const T& operator*() const;
    T& operator*();
};

// Factory functions
template<typename T>
Expected<T> make_expected(const T& value);

template<typename T>
Expected<T> make_expected_error(ErrorCode code, const std::string& message);

} // namespace util
```

### Bytes Utilities

**File**: `src/util/bytes.hpp`

```cpp
namespace util {

// Endianness conversion
uint16_t swap_bytes(uint16_t value);
uint32_t swap_bytes(uint32_t value);
uint64_t swap_bytes(uint64_t value);

// Byte manipulation
std::string bytes_to_hex(const std::vector<uint8_t>& bytes);
std::vector<uint8_t> hex_to_bytes(const std::string& hex);

} // namespace util
```

## Error Handling

ELF Explorer uses the `Expected<T>` pattern for error handling throughout the codebase. This provides:

- **Type Safety**: Compile-time checking of error states
- **No Exceptions**: Error handling without exception overhead
- **Clear Error Messages**: Descriptive error information
- **Composability**: Easy chaining of operations

### Usage Example

```cpp
// Parse ELF file
auto parser = elf::Parser::from_file("test.elf");
if (!parser) {
    std::cerr << "Error: " << parser.error() << std::endl;
    return EXIT_FAILURE;
}

// Get header
auto header = parser->get_header();
if (!header) {
    std::cerr << "Error reading header: " << header.error() << std::endl;
    return EXIT_FAILURE;
}

// Use header
std::cout << "Machine: " << header->get_machine_string() << std::endl;
```

### Error Codes

- `SUCCESS`: Operation completed successfully
- `INVALID_ARGUMENTS`: Invalid command line arguments
- `FILE_NOT_FOUND`: Input file does not exist
- `FILE_READ_ERROR`: Error reading file
- `INVALID_ELF_FORMAT`: File is not a valid ELF
- `UNSUPPORTED_FEATURE`: Feature not yet implemented
- `OUT_OF_BOUNDS`: Memory access out of bounds
- `INVALID_OFFSET`: Invalid file offset
- `INVALID_SECTION`: Section not found
- `INVALID_SYMBOL`: Symbol not found

## Version Compatibility

This API reference covers **ELF Explorer v0.1**. The API is stable for this version, but future versions may introduce breaking changes as new features are added.

### v0.1 Features

✅ **Implemented**:
- ELF header parsing and validation
- Safe file I/O with bounds checking
- Command-line argument parsing
- Basic output formatting
- Comprehensive error handling
- Unit testing framework

🔄 **Planned for v0.2**:
- Section header parsing
- Program header parsing
- String extraction
- JSON output formatting

🔄 **Planned for v0.3**:
- Symbol table parsing
- Hex dump functionality
- Pattern search

🔄 **Planned for v0.4**:
- Binary comparison
- Advanced analysis features 