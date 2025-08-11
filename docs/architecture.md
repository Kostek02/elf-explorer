# ELF Explorer Architecture Guide v0.1

This document provides a comprehensive overview of the ELF Explorer architecture, design patterns, and code organization for version 0.1.

## Table of Contents

1. [Overview](#overview)
2. [Project Structure](#project-structure)
3. [Core Design Principles](#core-design-principles)
4. [Module Architecture](#module-architecture)
5. [Error Handling Strategy](#error-handling-strategy)
6. [Memory Management](#memory-management)
7. [Testing Strategy](#testing-strategy)
8. [Build System](#build-system)
9. [Future Architecture](#future-architecture)

## Overview

ELF Explorer is designed as a modern C++20 library with a clean, modular architecture that prioritizes:

- **Type Safety**: Strong typing with enum classes and POD structs
- **Error Handling**: Comprehensive error propagation using `Expected<T>`
- **Memory Safety**: RAII, smart pointers, and bounds checking
- **Extensibility**: Clean interfaces for adding new ELF features
- **Performance**: Efficient parsing with lazy loading
- **Testability**: Comprehensive unit testing with GoogleTest

## Project Structure

```
elf-explorer/
├── src/                    # Source code
│   ├── main.cpp           # Entry point and CLI routing
│   ├── cli/               # Command-line interface
│   │   ├── args.hpp       # Argument structure definition
│   │   └── args.cpp       # Argument parsing implementation
│   ├── elf/               # Core ELF parsing modules
│   │   ├── types.hpp      # ELF data structures and enums
│   │   ├── reader.hpp/cpp # Safe file I/O with bounds checking
│   │   ├── parser.hpp/cpp # High-level parsing coordination
│   │   ├── header.hpp/cpp # ELF header parsing and validation
│   │   ├── sections.hpp/cpp # Section header parsing (v0.2)
│   │   ├── segments.hpp/cpp # Program header parsing (v0.2)
│   │   ├── symbols.hpp/cpp  # Symbol table parsing (v0.3)
│   │   └── strings.hpp/cpp  # String table extraction (v0.2)
│   ├── fmt/               # Output formatting
│   │   ├── table.hpp/cpp  # Pretty table generation
│   │   └── json.hpp       # JSON output formatting (v0.2)
│   └── util/              # Utilities
│       ├── error.hpp/cpp  # Error handling and Expected<T>
│       └── bytes.hpp/cpp  # Endianness and byte manipulation
├── tests/                 # Test suite
│   ├── CMakeLists.txt     # Test build configuration
│   └── unit/              # Unit tests
│       ├── test_cli.cpp   # CLI argument parsing tests
│       ├── test_reader.cpp # File I/O tests
│       ├── test_header.cpp # Header parsing tests
│       ├── test_parser.cpp # Parser integration tests
│       ├── test_sections.cpp # Section parsing tests (v0.2)
│       └── test_symbols.cpp # Symbol parsing tests (v0.3)
├── docs/                  # Documentation
│   ├── api/               # API reference
│   ├── lectures/          # Educational content
│   ├── examples/          # Usage examples
│   └── contributing.md    # Development guidelines
├── CMakeLists.txt         # Main build configuration
├── .clang-format          # Code formatting rules
├── .gitignore            # Git ignore patterns
├── LICENSE               # MIT license
├── README.md             # Project overview
└── DEV_PLAN.md           # Development roadmap
```

## Core Design Principles

### 1. RAII and Resource Management

All resource-owning classes follow RAII principles:

```cpp
class Reader {
public:
    Reader(const std::string& filename);  // Acquires resource
    ~Reader();                            // Releases resource
    
    // Move semantics for efficient transfers
    Reader(Reader&&) = default;
    Reader& operator=(Reader&&) = default;
    
    // No copy to prevent resource sharing issues
    Reader(const Reader&) = delete;
    Reader& operator=(const Reader&) = delete;
};
```

### 2. Error Handling with Expected<T>

The `Expected<T>` pattern provides type-safe error handling:

```cpp
template<typename T>
class Expected {
public:
    // Success constructor
    Expected(const T& value);
    
    // Error constructor
    Expected(const Error& error);
    
    // Access methods
    bool has_value() const;
    const T& value() const;
    const Error& error() const;
    
    // Boolean conversion for easy checking
    explicit operator bool() const;
};
```

### 3. Bounds Checking

All file access is bounds-checked for safety:

```cpp
class Reader {
public:
    util::Expected<uint32_t> read_u32(size_t offset) const {
        if (!is_valid_range(offset, sizeof(uint32_t))) {
            return util::make_expected_error<uint32_t>(
                util::ErrorCode::OUT_OF_BOUNDS,
                "Read beyond file bounds"
            );
        }
        // Safe to read
        return read_u32_unsafe(offset);
    }
};
```

### 4. Lazy Loading

Components are parsed only when accessed:

```cpp
class Parser {
public:
    util::Expected<Header> get_header() const {
        if (!header_parsed_) {
            auto header = Header::from_reader(reader_);
            if (!header) return header.error();
            header_ = std::move(header.value());
            header_parsed_ = true;
        }
        return header_;
    }
    
private:
    mutable Header header_;
    mutable bool header_parsed_ = false;
};
```

## Module Architecture

### ELF Module (`src/elf/`)

The core ELF parsing functionality is organized into focused modules:

#### Types (`types.hpp`)
- **Purpose**: ELF format constants and data structures
- **Design**: POD structs and enum classes for type safety
- **Usage**: Used throughout the ELF parsing modules

```cpp
namespace elf {
    // Strong enums for type safety
    enum class ELFClass : uint8_t { ELF32 = 1, ELF64 = 2 };
    enum class ELFData : uint8_t { LITTLE_ENDIAN = 1, BIG_ENDIAN = 2 };
    
    // POD structs for binary compatibility
    struct ELFHeader {
        uint8_t e_ident[16];
        uint16_t e_type;
        // ... other fields
    };
}
```

#### Reader (`reader.hpp/cpp`)
- **Purpose**: Safe binary file access with bounds checking
- **Design**: RAII wrapper around file/memory data
- **Features**: Endianness handling, string reading, bounds validation

```cpp
class Reader {
public:
    // Factory methods for different data sources
    static util::Expected<Reader> from_file(const std::string& filename);
    static util::Expected<Reader> from_buffer(const std::vector<uint8_t>& buffer);
    
    // Safe reading methods
    util::Expected<uint8_t> read_u8(size_t offset) const;
    util::Expected<std::string> read_string(size_t offset, size_t max_length) const;
    
    // Utility methods
    bool is_valid_range(size_t offset, size_t length) const;
    size_t size() const;
};
```

#### Parser (`parser.hpp/cpp`)
- **Purpose**: High-level ELF file parsing coordination
- **Design**: Facade pattern providing unified interface
- **Features**: Lazy loading, error aggregation, component access

```cpp
class Parser {
public:
    // Factory methods
    static util::Expected<Parser> from_file(const std::string& filename);
    
    // Component access (lazy loading)
    util::Expected<Header> get_header() const;
    util::Expected<Sections> get_sections() const;
    util::Expected<Segments> get_segments() const;
    
private:
    Reader reader_;
    mutable Header header_;
    mutable bool header_parsed_ = false;
};
```

#### Header (`header.hpp/cpp`)
- **Purpose**: ELF header parsing and validation
- **Design**: Immutable data class with validation
- **Features**: Magic number validation, field access, string conversion

```cpp
class Header {
public:
    // Factory method
    static util::Expected<Header> from_reader(const Reader& reader);
    
    // Validation
    bool is_valid() const;
    
    // Field access
    ELFClass get_class() const;
    ELFMachine get_machine() const;
    
    // String representations
    std::string get_class_string() const;
    std::string get_machine_string() const;
};
```

### CLI Module (`src/cli/`)

Command-line interface parsing and argument handling:

#### Arguments (`args.hpp`)
- **Purpose**: Command-line argument structure
- **Design**: POD struct with sensible defaults
- **Features**: All CLI options in one place

```cpp
struct Arguments {
    std::string input_file;
    bool show_header = false;
    bool show_sections = false;
    std::vector<std::string> strings_sections;
    bool json_output = false;
    // ... other options
};
```

#### Parser (`args.cpp`)
- **Purpose**: Command-line argument parsing
- **Design**: State machine parsing with error handling
- **Features**: Help/version handling, argument validation

```cpp
namespace cli {
    util::Expected<Arguments> parse_args(int argc, char* argv[]);
    void print_usage(const char* program_name);
    void print_version();
}
```

### Formatting Module (`src/fmt/`)

Output formatting and display utilities:

#### Table (`table.hpp/cpp`)
- **Purpose**: Pretty table generation for output
- **Design**: Builder pattern for table construction
- **Features**: Column alignment, padding, separators

```cpp
class Table {
public:
    void add_column(const std::string& name);
    void add_row(const std::vector<std::string>& values);
    std::string to_string() const;
    void print(std::ostream& os = std::cout) const;
};
```

#### Functions (`table.cpp`)
- **Purpose**: High-level formatting functions
- **Design**: Free functions for common formatting tasks
- **Features**: JSON output, table formatting

```cpp
namespace fmt {
    void print_header(const elf::Header& header, bool json = false);
    void print_sections(const elf::Sections& sections, bool json = false);
}
```

### Utility Module (`src/util/`)

Common utilities and error handling:

#### Error (`error.hpp/cpp`)
- **Purpose**: Error handling infrastructure
- **Design**: Error codes and messages with Expected<T> pattern
- **Features**: Type-safe error propagation

```cpp
namespace util {
    enum class ErrorCode {
        SUCCESS = 0,
        INVALID_ARGUMENTS,
        FILE_NOT_FOUND,
        // ... other codes
    };
    
    class Error {
    public:
        Error(ErrorCode code, const std::string& message);
        ErrorCode code() const;
        const std::string& message() const;
    };
    
    template<typename T>
    class Expected {
        // Success/error value container
    };
}
```

#### Bytes (`bytes.hpp/cpp`)
- **Purpose**: Byte manipulation utilities
- **Design**: Free functions for common byte operations
- **Features**: Endianness conversion, hex formatting

```cpp
namespace util {
    uint16_t swap_bytes(uint16_t value);
    uint32_t swap_bytes(uint32_t value);
    std::string bytes_to_hex(const std::vector<uint8_t>& bytes);
}
```

## Error Handling Strategy

### Expected<T> Pattern

The `Expected<T>` pattern provides several benefits:

1. **Type Safety**: Compile-time checking of error states
2. **No Exceptions**: Error handling without exception overhead
3. **Composability**: Easy chaining of operations
4. **Clear Error Messages**: Descriptive error information

### Error Propagation

Errors are propagated up the call stack:

```cpp
// Low-level: File reading
auto reader = Reader::from_file("test.elf");
if (!reader) return reader.error();

// Mid-level: Header parsing
auto header = Header::from_reader(*reader);
if (!header) return header.error();

// High-level: Parser coordination
auto parser = Parser::from_file("test.elf");
if (!parser) return parser.error();
```

### Error Context

Errors include context for debugging:

```cpp
return util::make_expected_error<Header>(
    util::ErrorCode::INVALID_ELF_FORMAT,
    "Invalid ELF magic number",
    "Expected 0x7f454c46, got " + std::to_string(magic)
);
```

## Memory Management

### RAII Principles

All resource-owning classes follow RAII:

```cpp
class Reader {
private:
    std::vector<uint8_t> buffer_;
    
public:
    Reader(const std::string& filename) {
        // Acquire resource in constructor
        buffer_ = read_file(filename);
    }
    
    ~Reader() {
        // Resource automatically released
    }
};
```

### Move Semantics

Efficient resource transfer with move semantics:

```cpp
class Parser {
public:
    Parser(Parser&& other) = default;
    Parser& operator=(Parser&& other) = default;
    
    // No copy to prevent resource sharing issues
    Parser(const Parser&) = delete;
    Parser& operator=(const Parser&) = delete;
};
```

### Smart Pointers

Where appropriate, smart pointers are used:

```cpp
class Parser {
private:
    std::unique_ptr<Reader> reader_;
    std::unique_ptr<Header> header_;
};
```

## Testing Strategy

### Unit Testing

Each module has comprehensive unit tests:

```cpp
// Test file structure
TEST_F(HeaderTest, ValidELF64Header) {
    // Arrange
    std::vector<uint8_t> valid_elf = create_valid_elf64();
    auto reader = Reader::from_buffer(valid_elf);
    
    // Act
    auto header = Header::from_reader(*reader);
    
    // Assert
    ASSERT_TRUE(header);
    EXPECT_EQ(header->get_class(), ELFClass::ELF64);
}
```

### Test Categories

1. **Happy Path Tests**: Valid input processing
2. **Error Tests**: Invalid input handling
3. **Edge Case Tests**: Boundary conditions
4. **Integration Tests**: Component interaction

### Test Data

Test data is generated programmatically:

```cpp
std::vector<uint8_t> create_valid_elf64() {
    std::vector<uint8_t> data(64, 0);
    // Set ELF magic
    data[0] = 0x7f; data[1] = 'E'; data[2] = 'L'; data[3] = 'F';
    // Set class to ELF64
    data[4] = static_cast<uint8_t>(ELFClass::ELF64);
    // ... set other fields
    return data;
}
```

## Build System

### CMake Configuration

Modern CMake with C++20 support:

```cmake
cmake_minimum_required(VERSION 3.16)
project(elf_explorer VERSION 1.0.0 LANGUAGES CXX)

# C++20 standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler flags
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra -fsanitize=address")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")
```

### Library Structure

Static library for reuse:

```cmake
# Core library
add_library(elfexplorer STATIC ${ELF_EXPLORER_LIB_SOURCES})
target_include_directories(elfexplorer PUBLIC src)

# Main executable
add_executable(elf-explore src/main.cpp)
target_link_libraries(elf-explore PRIVATE elfexplorer)
```

### Testing Integration

GoogleTest integration:

```cmake
enable_testing()
find_package(GTest REQUIRED)
add_subdirectory(tests)
```

## Future Architecture

### v0.2 Enhancements

1. **Section Parsing**: Complete section header parsing
2. **Segment Parsing**: Program header parsing
3. **String Extraction**: String table parsing
4. **JSON Output**: Structured JSON formatting

### v0.3 Enhancements

1. **Symbol Tables**: Symbol table parsing
2. **Hex Dumping**: Binary data display
3. **Pattern Search**: String/symbol search
4. **Performance**: Optimizations and caching

### v0.4 Enhancements

1. **Binary Comparison**: File comparison features
2. **Advanced Analysis**: Relocation, dynamic section parsing
3. **Plugin System**: Extensible architecture
4. **Parallel Processing**: Multi-threaded parsing

### Architectural Evolution

The architecture is designed to evolve gracefully:

1. **Backward Compatibility**: API stability within major versions
2. **Extensibility**: Clean interfaces for new features
3. **Performance**: Efficient parsing with lazy loading
4. **Maintainability**: Clear separation of concerns

## Conclusion

ELF Explorer v0.1 provides a solid foundation with:

- **Clean Architecture**: Modular design with clear responsibilities
- **Type Safety**: Strong typing throughout the codebase
- **Error Handling**: Comprehensive error propagation
- **Memory Safety**: RAII and bounds checking
- **Testability**: Comprehensive unit testing
- **Extensibility**: Ready for future feature additions

The architecture supports the project's goals of being educational, robust, and extensible while maintaining high code quality and performance standards. 