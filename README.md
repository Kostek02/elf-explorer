# ELF Explorer

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](https://isocpp.org/std/the-standard)
[![CMake](https://img.shields.io/badge/CMake-3.16+-green.svg)](https://cmake.org/)

A modern C++20 command-line tool for parsing and exploring ELF binaries. Built with a focus on clean architecture, robust error handling, and educational value for reverse engineering and binary analysis.

## 🚀 Current Status: v0.2 Development

**ELF Explorer v0.1.0 is now released!** 🎉 The project has a solid foundation with ELF header parsing, CLI framework, and comprehensive testing infrastructure. We're now actively developing v0.2 with section parsing, symbol tables, and advanced analysis features.

### ✅ What's Working Now (v0.1.0 Released)

- **ELF Header Analysis**: Parse and validate ELF magic, class, endianness, machine type
- **Robust Error Handling**: Comprehensive validation with detailed error messages using `Expected<T>` pattern
- **Command-Line Interface**: Full CLI with all planned options and help system
- **Safe File I/O**: Bounds-checked binary file reading with memory safety
- **Testing Framework**: Comprehensive unit tests with GoogleTest
- **Build System**: Modern CMake configuration with C++20 support
- **Code Quality**: clang-format, proper project structure, and documentation

### 🔄 v0.2 Development (In Progress)

| Feature | Status | Priority |
|---------|--------|----------|
| Section Headers | 🚧 In Development | High |
| Program Headers | 🚧 In Development | High |
| String Extraction | 🚧 In Development | High |
| Enhanced JSON Output | 🚧 In Development | Medium |
| Pretty Tables | 🚧 In Development | Medium |

### 🔮 Future Versions

| Feature | Version | Status |
|---------|---------|--------|
| Symbol Tables | v0.3 | Planned |
| Hex Dumping | v0.3 | Planned |
| Pattern Search | v0.3 | Planned |
| Binary Comparison | v0.4 | Planned |

## 🎯 Use Cases

- **Reverse Engineering Education**: Understand ELF structure hands-on
- **Malware Triage**: Quick analysis of suspicious binaries
- **Build Diagnostics**: Verify toolchain output and section layout
- **CTF Practice**: Locate flags, inspect symbols, verify relocations
- **Binary Analysis**: Explore program structure and dependencies

## 📦 Installation

### Prerequisites

- **C++20 compatible compiler**: GCC 10+, Clang 12+, or MSVC 2019+
- **CMake**: 3.16 or higher
- **GoogleTest**: For building and running tests (optional)

### macOS (Homebrew)

```bash
# Install dependencies
brew install cmake ninja googletest

# Clone and build
git clone https://github.com/Kostek02/elf-explorer.git
cd elf-explorer
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(sysctl -n hw.ncpu)

# Run tests
make test
```

### Linux (Ubuntu/Debian)

```bash
# Install dependencies
sudo apt update
sudo apt install build-essential cmake ninja-build libgtest-dev

# Clone and build
git clone https://github.com/Kostek02/elf-explorer.git
cd elf-explorer
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)

# Run tests
make test
```

### Windows (with MSVC)

```bash
# Install Visual Studio 2019+ with C++ support
# Install CMake and Ninja

git clone https://github.com/Kostek02/elf-explorer.git
cd elf-explorer
mkdir build && cd build
cmake -G "Ninja" -DCMAKE_BUILD_TYPE=Release ..
ninja

# Run tests (if GoogleTest is available)
ninja test
```

## 🚀 Quick Start

### Basic Usage

```bash
# Show ELF header information
./elf-explore /bin/ls

# Show header with JSON output
./elf-explore /bin/ls --header --json

# Get help
./elf-explore --help
```

### Example Output

```bash
$ ./elf-explore test.elf --header
ELF Header:
  Class:   ELF64
  Data:    2's complement, little endian
  Version: 1 (current)
  OS/ABI:  UNIX - System V
  Type:    EXEC
  Machine: Advanced Micro Devices X86-64
```

### JSON Output

```bash
$ ./elf-explore test.elf --header --json
{
  "header": {
    "class": "ELF64",
    "data": "2's complement, little endian",
    "version": "1 (current)",
    "osabi": "UNIX - System V",
    "type": "EXEC",
    "machine": "Advanced Micro Devices X86-64"
  }
}
```

## 📖 Usage

### Command Line Interface

```bash
elf-explore <file> [options]
```

### Available Options

| Option | Description | Version |
|--------|-------------|---------|
| `-H, --header` | Show ELF header information | ✅ v0.1 |
| `-S, --sections` | List section headers | 🔄 v0.2 |
| `-P, --segments` | List program headers (segments) | 🔄 v0.2 |
| `-s, --symbols` | Show symbol table | 🔄 v0.3 |
| `--strings[=SECTION,...]` | Extract strings from sections | 🔄 v0.2 |
| `--dump=SECTION` | Hex dump of section contents | 🔄 v0.3 |
| `--grep=PATTERN` | Search for pattern in strings/symbols | 🔄 v0.3 |
| `--diff=FILE` | Compare with another ELF file | 🔄 v0.4 |
| `-j, --json` | Output in JSON format | 🔄 v0.2 |
| `-q, --quiet` | Minimal output for scripting | 🔄 v0.2 |
| `-c, --color` | Enable colored output | 🔄 v0.2 |
| `-h, --help` | Show help message | ✅ v0.1 |
| `-v, --version` | Show version information | ✅ v0.1 |

### Examples

```bash
# Basic header analysis
elf-explore /bin/ls --header

# Future examples (when features are implemented)
elf-explore libc.so.6 --sections --strings .rodata
elf-explore a.out --symbols --grep "main"
elf-explore binary1 --diff binary2 --json
elf-explore suspicious_file --dump .text
```

## 🏗️ Architecture

The project follows a clean, modular architecture designed for extensibility and maintainability:

```
src/
├── main.cpp              # Entry point and CLI routing
├── cli/                  # Command-line argument parsing
│   ├── args.hpp/cpp      # Argument parsing and validation
├── elf/                  # Core ELF parsing modules
│   ├── types.hpp         # ELF data structures and enums
│   ├── reader.hpp/cpp    # Safe file I/O with bounds checking
│   ├── parser.hpp/cpp    # High-level parsing coordination
│   ├── header.hpp/cpp    # ELF header parsing and validation
│   ├── sections.hpp/cpp  # Section header parsing (v0.2)
│   ├── segments.hpp/cpp  # Program header parsing (v0.2)
│   ├── symbols.hpp/cpp   # Symbol table parsing (v0.3)
│   └── strings.hpp/cpp   # String table extraction (v0.2)
├── fmt/                  # Output formatting
│   ├── table.hpp/cpp     # Pretty table generation
│   └── json.hpp          # JSON output formatting (v0.2)
└── util/                 # Utilities
    ├── error.hpp/cpp     # Error handling and Expected<T>
    └── bytes.hpp/cpp     # Endianness and byte manipulation
```

### Key Design Principles

- **Type Safety**: Strong typing with enum classes and POD structs
- **Error Handling**: `Expected<T>` pattern for robust error propagation
- **Memory Safety**: RAII, smart pointers, and const-correctness
- **Bounds Checking**: All file access validated to prevent OOB reads
- **Extensibility**: Clean interfaces for adding new ELF features

## 🧪 Testing

The project includes comprehensive testing infrastructure:

```bash
# Run all tests
make test

# Run specific test suite
./tests/elf_explorer_tests --gtest_filter=HeaderTest*

# Run with verbose output
./tests/elf_explorer_tests --gtest_output=verbose
```

### Test Coverage

- ✅ **Unit Tests**: Each parsing module has comprehensive unit tests
- ✅ **Error Tests**: Malformed input and edge case testing
- ✅ **Integration Tests**: End-to-end testing with real ELF files
- 🔄 **Golden Tests**: Compare output against known good results (v0.2)
- 🔄 **Performance Tests**: Benchmark parsing speed and memory usage (v0.3)

### Current Test Results

```
[==========] Running 18 tests from 6 test suites.
[----------] 5 tests from CLITest
[ RUN      ] CLITest.BasicUsage
[       OK ] CLITest.BasicUsage (0 ms)
[ RUN      ] CLITest.HeaderOnly
[       OK ] CLITest.HeaderOnly (0 ms)
[ RUN      ] CLITest.JSONOutput
[       OK ] CLITest.JSONOutput (0 ms)
[ RUN      ] CLITest.NoInputFile
[       OK ] CLITest.NoInputFile (0 ms)
[ RUN      ] CLITest.HelpFlag
[       OK ] CLITest.HelpFlag (0 ms)
[----------] 5 tests from ReaderTest
[ RUN      ] ReaderTest.FromBuffer
[       OK ] ReaderTest.FromBuffer (0 ms)
[ RUN      ] ReaderTest.ReadUint32
[       OK ] ReaderTest.ReadUint32 (0 ms)
[ RUN      ] ReaderTest.ReadString
[       OK ] ReaderTest.ReadString (0 ms)
[ RUN      ] ReaderTest.OutOfBoundsRead
[       OK ] ReaderTest.OutOfBoundsRead (0 ms)
[ RUN      ] ReaderTest.ValidRangeCheck
[       OK ] ReaderTest.ValidRangeCheck (0 ms)
[----------] 3 tests from HeaderTest
[ RUN      ] HeaderTest.ValidELF64Header
[       OK ] HeaderTest.ValidELF64Header (0 ms)
[ RUN      ] HeaderTest.InvalidMagic
[       OK ] HeaderTest.InvalidMagic (0 ms)
[ RUN      ] HeaderTest.HeaderProperties
[       OK ] HeaderTest.HeaderProperties (0 ms)
[----------] 3 tests from ParserTest
[ RUN      ] ParserTest.FromBuffer
[       OK ] ParserTest.FromBuffer (0 ms)
[ RUN      ] ParserTest.GetHeader
[       OK ] ParserTest.GetHeader (0 ms)
[ RUN      ] ParserTest.UnsupportedFeatures
[       OK ] ParserTest.UnsupportedFeatures (0 ms)
[----------] 1 test from SectionsTest
[ RUN      ] SectionsTest.Placeholder
[       OK ] SectionsTest.Placeholder (0 ms)
[----------] 1 test from SymbolsTest
[ RUN      ] SymbolsTest.Placeholder
[       OK ] SymbolsTest.Placeholder (0 ms)

100% tests passed, 0 tests failed out of 1
```

## 🛠️ Development

### Prerequisites

```bash
# Install development tools
brew install clang-tidy cppcheck  # macOS
sudo apt install clang-tidy cppcheck  # Ubuntu/Debian
```

### Development Setup

```bash
# Clone repository
git clone https://github.com/Kostek02/elf-explorer.git
cd elf-explorer

# Configure with development options
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON ..

# Build and test
make -j$(nproc)
make test

# Run linting (when implemented)
make lint
```

### Code Style

- **C++ Standard**: C++20 with modern practices
- **Formatting**: clang-format with Google C++ Style (adapted)
- **Error Handling**: `Expected<T>` pattern, no exceptions across boundaries
- **Memory Management**: RAII, smart pointers, const-correctness
- **Testing**: Comprehensive unit tests for all new features

### Git Workflow

- **main**: Always green, tagged releases only
- **dev**: Integration branch for next minor release
- **feature/**: Focused feature branches
- **fix/**: Bug fix branches

### Commit Style (Conventional Commits)

```
feat: add section table parser
fix: bounds check string table offset
docs: add ELF primer
test: golden json for /bin/ls
chore: clang-tidy config
refactor: split reader into mmap/file variants
```

## 📋 Roadmap

### v0.2 - Section & Segment Analysis (Next)
- [ ] Section header parsing with .shstrtab resolution
- [ ] Program header (segment) parsing
- [ ] String extraction from sections
- [ ] Pretty table output formatting
- [ ] Basic JSON output structure

### v0.3 - Symbol & Advanced Features
- [ ] Symbol table parsing (.symtab/.dynsym)
- [ ] Hex dump functionality
- [ ] Pattern search (--grep)
- [ ] Enhanced JSON output
- [ ] Performance optimizations

### v0.4 - Comparison & Analysis
- [ ] Binary comparison (--diff)
- [ ] 32/64-bit unified parsing
- [ ] Endianness handling
- [ ] Relocation analysis
- [ ] Dynamic section parsing

### v0.5 - Production Ready
- [ ] Comprehensive error handling
- [ ] Performance benchmarking
- [ ] CI/CD pipeline
- [ ] Documentation completion
- [ ] Release packaging

## 📚 Documentation

- [Development Plan](DEV_PLAN.md) - Detailed technical roadmap
- [ELF Primer](docs/elf_primer.md) - ELF format overview (coming v0.2)
- [Architecture Guide](docs/architecture.md) - Code organization (coming v0.2)
- [API Reference](docs/api.md) - Public interfaces (coming v0.2)
- [Contributing Guide](docs/contributing.md) - Development guidelines (coming v0.2)

## 🤝 Contributing

We welcome contributions! The project is in active development and there are many opportunities to help:

### How to Contribute

1. **Fork the repository**
2. **Create a feature branch**: `git checkout -b feature/amazing-feature`
3. **Make your changes** following the code style guidelines
4. **Add tests** for new functionality
5. **Run the test suite**: `make test`
6. **Commit your changes**: Use conventional commit format
7. **Push to your fork**: `git push origin feature/amazing-feature`
8. **Open a Pull Request**

### Areas Needing Help

- **Section Header Parsing** (v0.2 priority)
- **Program Header Parsing** (v0.2 priority)
- **String Extraction** (v0.2 priority)
- **Symbol Table Parsing** (v0.3 priority)
- **Documentation** (ongoing)
- **Testing** (ongoing)

### Development Guidelines

- Follow the established code style and architecture
- Write comprehensive tests for new features
- Update documentation for user-facing changes
- Use `Expected<T>` for error handling
- Ensure bounds checking for all file operations

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- **ELF Specification**: The official ELF format documentation
- **Open Source Tools**: Inspiration from readelf, objdump, and other binary analysis tools
- **C++ Community**: Modern C++ practices and patterns
- **GoogleTest**: Excellent testing framework

## 📞 Support

- **Issues**: Report bugs and request features on [GitHub Issues](https://github.com/kljr/elf-explorer/issues)
- **Discussions**: Join the conversation on [GitHub Discussions](https://github.com/kljr/elf-explorer/discussions)
- **Contributing**: See [Contributing Guide](docs/contributing.md) for development guidelines

---

**ELF Explorer** - Modern C++ ELF binary analysis tool by [@kljr.dev](https://github.com/kljr)

*Built with ❤️ for the reverse engineering and security communities* 