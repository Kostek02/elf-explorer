# Lecture 3: ELF Explorer Codebase Architecture

## Introduction

In this lecture, we'll explore the architecture and implementation of the ELF Explorer tool itself. Understanding how the tool is built will help you use it effectively and potentially contribute to its development.

## Learning Objectives

By the end of this lecture, you will understand:
- The overall architecture of ELF Explorer
- Key design decisions and patterns used
- How the code is organized and structured
- The error handling and safety mechanisms
- How to extend and contribute to the project

## 1. Project Overview

### 1.1 What is ELF Explorer?

ELF Explorer is a modern C++20 command-line tool designed for:
- **Static analysis** of ELF binaries
- **Educational purposes** for learning ELF format
- **Security research** and malware analysis
- **Binary forensics** and reverse engineering

### 1.2 Design Philosophy

The project follows these core principles:
- **Type Safety**: Strong typing with modern C++ features
- **Memory Safety**: RAII, smart pointers, bounds checking
- **Error Handling**: Robust error propagation without exceptions
- **Extensibility**: Clean interfaces for adding new features
- **Educational Value**: Clear, well-documented code

### 1.3 Technology Stack

```
┌─────────────────────────────────────────────────────────────┐
│                    Technology Stack                         │
├─────────────────────────────────────────────────────────────┤
│  Language:     C++20 (modern features, type safety)        │
│  Build System: CMake (cross-platform, dependency mgmt)     │
│  Testing:      GoogleTest (comprehensive test coverage)     │
│  Formatting:   clang-format (consistent code style)        │
│  Error Handling: Expected<T> pattern (no exceptions)       │
│  Architecture: Modular design with clear separation        │
└─────────────────────────────────────────────────────────────┘
```

## 2. Project Structure

### 2.1 Directory Layout

```
elf_explorer/
├── src/                    # Source code
│   ├── main.cpp           # Entry point
│   ├── cli/               # Command-line interface
│   │   ├── args.hpp       # Argument parsing declarations
│   │   └── args.cpp       # Argument parsing implementation
│   ├── elf/               # ELF parsing core
│   │   ├── types.hpp      # ELF data structures
│   │   ├── reader.hpp/cpp # Safe file I/O
│   │   ├── parser.hpp/cpp # High-level parsing facade
│   │   ├── header.hpp/cpp # ELF header parsing
│   │   ├── sections.hpp/cpp # Section parsing (v0.2)
│   │   ├── segments.hpp/cpp # Segment parsing (v0.2)
│   │   ├── symbols.hpp/cpp # Symbol parsing (v0.3)
│   │   └── strings.hpp/cpp # String extraction (v0.2)
│   ├── fmt/               # Output formatting
│   │   ├── table.hpp/cpp  # Pretty table generation
│   │   └── json.hpp       # JSON output (v0.2)
│   └── util/              # Utilities
│       ├── error.hpp/cpp  # Error handling
│       └── bytes.hpp/cpp  # Byte manipulation
├── tests/                 # Test suite
│   ├── unit/              # Unit tests
│   └── data/              # Test fixtures
├── docs/                  # Documentation
│   ├── lectures/          # Educational lectures
│   ├── api/               # API documentation
│   └── examples/          # Usage examples
├── build/                 # Build artifacts
├── CMakeLists.txt         # Build configuration
├── README.md              # Project overview
└── DEV_PLAN.md            # Development roadmap
```

### 2.2 Module Organization

The codebase is organized into logical modules:

#### CLI Module (`src/cli/`)
- **Purpose**: Command-line argument parsing and user interface
- **Key Components**: `Arguments` struct, `parse_args()` function
- **Design**: Lightweight, no external dependencies

#### ELF Module (`src/elf/`)
- **Purpose**: Core ELF parsing functionality
- **Key Components**: `Parser`, `Reader`, `Header`, etc.
- **Design**: Modular, each component handles one aspect

#### Format Module (`src/fmt/`)
- **Purpose**: Output formatting and presentation
- **Key Components**: Table generation, JSON output
- **Design**: Separated from parsing logic

#### Utility Module (`src/util/`)
- **Purpose**: Common utilities and error handling
- **Key Components**: `Expected<T>`, byte manipulation
- **Design**: Reusable across all modules

## 3. Core Design Patterns

### 3.1 Expected<T> Error Handling

Instead of using exceptions, ELF Explorer uses the `Expected<T>` pattern:

```cpp
template<typename T>
class Expected {
    union {
        T value_;
        Error error_;
    };
    bool has_value_;
    
public:
    // Constructors, operators, and accessors
    bool has_value() const { return has_value_; }
    T& value() { return has_value_ ? value_ : throw std::runtime_error("No value"); }
    const Error& error() const { return !has_value_ ? error_ : throw std::runtime_error("Has value"); }
};
```

#### Benefits:
- **No exception overhead** in normal execution
- **Explicit error handling** at call sites
- **Type safety** for both success and error cases
- **Composable** with other `Expected<T>` values

#### Usage Example:
```cpp
auto parser = elf::Parser::from_file("program");
if (!parser) {
    std::cerr << "Error: " << parser.error() << std::endl;
    return EXIT_FAILURE;
}
auto header = parser->get_header();
if (!header) {
    std::cerr << "Error reading header: " << header.error() << std::endl;
    return EXIT_FAILURE;
}
```

### 3.2 RAII and Resource Management

The codebase uses RAII (Resource Acquisition Is Initialization) extensively:

```cpp
class Reader {
private:
    std::vector<uint8_t> buffer_;
    
public:
    // Constructor acquires resource
    static Expected<Reader> from_file(const std::string& path);
    
    // Destructor automatically releases resource
    ~Reader() = default;
    
    // No copy constructor (resource can't be copied)
    Reader(const Reader&) = delete;
    
    // Move constructor transfers ownership
    Reader(Reader&&) = default;
};
```

#### Benefits:
- **Automatic resource cleanup** when objects go out of scope
- **Exception safety** even without exception handling
- **Clear ownership semantics** with move semantics

### 3.3 Type Safety with Strong Typing

The codebase uses strong typing to prevent errors:

```cpp
// Strong typedefs for ELF concepts
using Offset = std::uint64_t;
using Size = std::uint64_t;
using Address = std::uint64_t;

// Enum classes for type safety
enum class Class : uint8_t {
    ELF32 = 1,
    ELF64 = 2
};

enum class Data : uint8_t {
    LITTLE_ENDIAN = 1,
    BIG_ENDIAN = 2
};
```

#### Benefits:
- **Compile-time error detection** for type mismatches
- **Self-documenting code** with meaningful types
- **Prevents common errors** like mixing offsets and sizes

## 4. Key Components Deep Dive

### 4.1 Reader Class

The `Reader` class provides safe, bounds-checked file access:

```cpp
class Reader {
private:
    std::vector<uint8_t> buffer_;
    
public:
    // Safe reading methods with bounds checking
    Expected<uint32_t> read_uint32(Offset offset) const;
    Expected<std::string> read_string(Offset offset, Size max_length = 0) const;
    bool is_valid_range(Offset offset, Size size) const;
    
private:
    // Internal bounds checking
    bool check_bounds(Offset offset, Size size) const;
};
```

#### Key Features:
- **Bounds checking** on all reads
- **Error handling** for invalid offsets
- **Memory safety** with vector-based storage
- **Flexible reading** with different data types

### 4.2 Parser Class

The `Parser` class provides a high-level interface for ELF analysis:

```cpp
class Parser {
private:
    std::unique_ptr<Reader> reader_;
    std::unique_ptr<Header> header_;
    std::unique_ptr<Sections> sections_;
    std::unique_ptr<Segments> segments_;
    std::unique_ptr<Symbols> symbols_;
    std::unique_ptr<Strings> strings_;
    
public:
    // Factory methods
    static Expected<Parser> from_file(const std::string& path);
    static Expected<Parser> from_buffer(std::vector<uint8_t> data);
    
    // Lazy loading getters
    Expected<const Header&> get_header() const;
    Expected<const Sections&> get_sections() const;
    Expected<const Segments&> get_segments() const;
    Expected<const Symbols&> get_symbols() const;
    Expected<const Strings&> get_strings(const std::string& section) const;
};
```

#### Key Features:
- **Lazy loading** for performance
- **Caching** of parsed components
- **Unified interface** for all ELF components
- **Error propagation** through Expected<T>

### 4.3 Header Class

The `Header` class encapsulates ELF header parsing:

```cpp
class Header {
private:
    Elf64_Ehdr header_;
    bool is_64bit_;
    bool is_little_endian_;
    
public:
    // Validation and parsing
    static Expected<Header> from_reader(const Reader& reader);
    bool is_valid() const;
    
    // Accessors with type safety
    bool is_64bit() const { return is_64bit_; }
    bool is_little_endian() const { return is_little_endian_; }
    
    // String representations
    std::string get_type_string() const;
    std::string get_machine_string() const;
    std::string get_osabi_string() const;
};
```

#### Key Features:
- **Validation** of ELF magic and structure
- **Type-safe accessors** for header fields
- **String representations** for human-readable output
- **Endianness handling** for cross-platform compatibility

## 5. Build System Architecture

### 5.1 CMake Configuration

The project uses CMake for cross-platform building:

```cmake
# Core library
add_library(elfexplorer STATIC ${ELF_EXPLORER_LIB_SOURCES})
target_include_directories(elfexplorer PUBLIC src)

# Main executable
add_executable(elf-explore src/main.cpp)
target_link_libraries(elf-explore PRIVATE elfexplorer)

# Test executable
add_executable(elf_explorer_tests ${TEST_SOURCES})
target_link_libraries(elf_explorer_tests PRIVATE elfexplorer)
```

#### Benefits:
- **Cross-platform** support (Linux, macOS, Windows)
- **Dependency management** with find_package
- **Modular build** with separate library and executable targets
- **Test integration** with CTest

### 5.2 Static Library Design

The core functionality is built as a static library (`libelfexplorer.a`):

#### Advantages:
- **Reusability** between main executable and tests
- **Faster linking** for development
- **Clean separation** of concerns
- **Easier testing** with isolated components

#### Structure:
```
libelfexplorer.a
├── cli/args.o
├── elf/header.o
├── elf/parser.o
├── elf/reader.o
├── elf/sections.o
├── elf/segments.o
├── elf/symbols.o
├── elf/strings.o
├── fmt/table.o
└── util/bytes.o
```

## 6. Testing Architecture

### 6.1 Test Organization

Tests are organized by module and functionality:

```
tests/
├── unit/
│   ├── test_cli.cpp       # CLI argument parsing tests
│   ├── test_reader.cpp    # File reader tests
│   ├── test_header.cpp    # ELF header parsing tests
│   ├── test_parser.cpp    # High-level parser tests
│   ├── test_sections.cpp  # Section parsing tests (v0.2)
│   └── test_symbols.cpp   # Symbol parsing tests (v0.3)
└── data/
    ├── minimal_elf64.bin  # Test ELF file
    └── sample_programs/   # Real ELF files for testing
```

### 6.2 Test Patterns

#### Fixture-Based Testing
```cpp
class HeaderTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create test data
        std::vector<uint8_t> elf_data = create_minimal_elf64();
        reader_ = std::make_unique<elf::Reader>(elf_data);
    }
    
    std::unique_ptr<elf::Reader> reader_;
};

TEST_F(HeaderTest, ValidELF64Header) {
    auto header = elf::Header::from_reader(*reader_);
    ASSERT_TRUE(header.has_value());
    EXPECT_TRUE(header->is_valid());
    EXPECT_TRUE(header->is_64bit());
}
```

#### Error Testing
```cpp
TEST_F(HeaderTest, InvalidMagic) {
    std::vector<uint8_t> invalid_data = {0x00, 0x01, 0x02, 0x03};
    auto reader = elf::Reader::from_buffer(invalid_data);
    auto header = elf::Header::from_reader(*reader);
    ASSERT_FALSE(header.has_value());
    EXPECT_EQ(header.error().code, util::ErrorCode::INVALID_ELF_MAGIC);
}
```

### 6.3 Test Coverage

Current test coverage includes:
- **Unit tests** for each component
- **Error condition testing** for robustness
- **Integration tests** for end-to-end functionality
- **Bounds checking tests** for memory safety

## 7. Error Handling Strategy

### 7.1 Error Codes

The project defines specific error codes for different failure modes:

```cpp
enum class ErrorCode {
    FILE_NOT_FOUND,
    FILE_READ_ERROR,
    INVALID_ELF_MAGIC,
    INVALID_ELF_CLASS,
    INVALID_ELF_DATA,
    INVALID_ELF_VERSION,
    INVALID_ELF_TYPE,
    INVALID_ELF_MACHINE,
    INVALID_SECTION_INDEX,
    INVALID_SYMBOL_INDEX,
    UNSUPPORTED_FEATURE,
    INVALID_ARGUMENTS
};
```

### 7.2 Error Propagation

Errors are propagated through the call chain:

```cpp
// Low level: Reader
auto reader = Reader::from_file("program");
if (!reader) {
    return reader.error(); // Propagate file error
}

// Mid level: Header
auto header = Header::from_reader(*reader);
if (!header) {
    return header.error(); // Propagate parsing error
}

// High level: Parser
auto parser = Parser::from_file("program");
if (!parser) {
    std::cerr << "Error: " << parser.error() << std::endl;
    return EXIT_FAILURE;
}
```

### 7.3 Error Context

Errors include context for debugging:

```cpp
struct Error {
    ErrorCode code;
    std::string message;
    std::string context; // Additional context for debugging
};
```

## 8. Performance Considerations

### 8.1 Memory Management

- **RAII** for automatic resource management
- **Move semantics** for efficient transfers
- **Smart pointers** for shared ownership
- **Bounds checking** for safety without excessive overhead

### 8.2 Lazy Loading

Components are loaded only when needed:

```cpp
Expected<const Sections&> Parser::get_sections() const {
    if (!sections_) {
        // Parse sections only when first requested
        auto sections = Sections::from_reader(*reader_);
        if (!sections) {
            return sections.error();
        }
        sections_ = std::make_unique<Sections>(std::move(sections.value()));
    }
    return *sections_;
}
```

### 8.3 Efficient Data Structures

- **std::vector** for contiguous data storage
- **std::string_view** for string operations (C++17)
- **std::span** for bounds-checked array views (C++20)
- **std::unordered_map** for symbol lookups

## 9. Extensibility Design

### 9.1 Adding New ELF Components

To add support for a new ELF component (e.g., relocations):

1. **Define the data structure** in `src/elf/types.hpp`:
   ```cpp
   struct Elf64_Rela {
       uint64_t r_offset;
       uint64_t r_info;
       int64_t  r_addend;
   };
   ```

2. **Create the component class** in `src/elf/relocations.hpp`:
   ```cpp
   class Relocations {
   public:
       static Expected<Relocations> from_reader(const Reader& reader);
       // Component-specific methods
   };
   ```

3. **Add to the Parser** in `src/elf/parser.hpp`:
   ```cpp
   class Parser {
   private:
       std::unique_ptr<Relocations> relocations_;
   public:
       Expected<const Relocations&> get_relocations() const;
   };
   ```

4. **Add formatting support** in `src/fmt/table.cpp`:
   ```cpp
   void print_relocations(const std::vector<Relocation>& relocations, bool json_output);
   ```

### 9.2 Plugin Architecture (Future)

The design allows for future plugin support:
- **Interface-based design** for extensibility
- **Factory patterns** for component creation
- **Configuration-driven** feature selection

## 10. Code Quality and Standards

### 10.1 Code Style

The project follows Google C++ Style Guide with adaptations:
- **4-space indentation**
- **snake_case** for variables and functions
- **PascalCase** for classes and enums
- **UPPER_CASE** for constants

### 10.2 Documentation

- **Header comments** for all public interfaces
- **Inline documentation** for complex algorithms
- **README and lectures** for educational content
- **API documentation** for developers

### 10.3 Static Analysis

- **clang-format** for consistent formatting
- **clang-tidy** for code quality checks
- **Compiler warnings** treated as errors
- **Sanitizers** for runtime error detection

## 11. Hands-on Exercise: Understanding the Codebase

### 11.1 Code Reading Exercise

1. **Start with main.cpp**:
   ```bash
   cat src/main.cpp
   ```
   - Understand the program flow
   - See how components are used together

2. **Examine the Parser class**:
   ```bash
   cat src/elf/parser.hpp
   ```
   - Understand the high-level interface
   - See how components are organized

3. **Look at error handling**:
   ```bash
   cat src/util/error.hpp
   ```
   - Understand the Expected<T> pattern
   - See how errors are defined and propagated

### 11.2 Adding a Simple Feature

Let's add a simple feature: displaying the entry point address in the header output.

1. **Add the method to Header class**:
   ```cpp
   // In src/elf/header.hpp
   Address get_entry_point() const { return header_.e_entry; }
   ```

2. **Update the formatting**:
   ```cpp
   // In src/fmt/table.cpp
   std::cout << "  Entry Point: 0x" << std::hex << header.get_entry_point() << std::endl;
   ```

3. **Test the change**:
   ```bash
   cd build && make
   ./elf-explore test.elf --header
   ```

## 12. Conclusion

### 12.1 Key Takeaways

- **Modern C++20** features enable safe, efficient code
- **Expected<T> pattern** provides robust error handling
- **Modular architecture** enables easy extension
- **Comprehensive testing** ensures reliability
- **Clear documentation** supports learning and contribution

### 12.2 Next Steps

To continue learning:
1. **Read the source code** of components you're interested in
2. **Run the tests** to understand expected behavior
3. **Try adding small features** to get familiar with the codebase
4. **Contribute improvements** or bug fixes

### 12.3 Resources

- **C++20 Reference**: [cppreference.com](https://en.cppreference.com/)
- **Google C++ Style Guide**: [Google Style Guide](https://google.github.io/styleguide/cppguide.html)
- **CMake Documentation**: [cmake.org](https://cmake.org/documentation/)
- **GoogleTest Documentation**: [github.com/google/googletest](https://github.com/google/googletest)

---

**Next Lecture**: [Advanced ELF Analysis](04-advanced-elf-analysis.md) 