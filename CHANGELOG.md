# Changelog

All notable changes to ELF Explorer will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### In Development (v0.2)
- Section header parsing (`--sections`)
- Program header parsing (`--segments`)
- Enhanced string extraction (`--strings`)
- Improved JSON output structure
- Pretty table formatting
- Better error handling and recovery

### Planned (v0.3+)
- Symbol table parsing (`--symbols`)
- Hex dump functionality (`--dump`)
- Pattern search (`--grep`)
- Binary comparison (`--diff`)

## [0.1.0] - 2024-08-11

### Added
- **ELF Header Analysis**: Complete ELF header parsing with validation
- **Command-Line Interface**: Full CLI with all planned options and help system
- **Safe File I/O**: Bounds-checked binary file reading with memory safety
- **Error Handling**: Comprehensive error handling using `Expected<T>` pattern
- **JSON Output**: Structured JSON output for scripting integration
- **Testing Framework**: Comprehensive unit tests with GoogleTest
- **Build System**: Modern CMake configuration with C++20 support
- **Documentation**: Complete documentation suite including API reference, architecture guide, and ELF primer

### Features
- ELF magic number verification (0x7f454c46)
- File class detection (ELF32/ELF64)
- Endianness detection (little/big endian)
- Machine architecture identification (x86-64, ARM, RISC-V, etc.)
- File type classification (EXEC, DYN, REL, etc.)
- OS/ABI identification (UNIX System V, Linux, etc.)
- Type-safe error propagation
- RAII resource management
- Cross-platform support (Linux, macOS, Windows)

### Technical
- Modern C++20 codebase with strong typing
- Clean, modular architecture
- Comprehensive test coverage (18 tests, 100% pass rate)
- Memory safety with bounds checking
- Zero-cost error handling
- Extensible design for future features

### Documentation
- **README.md**: Project overview and quick start
- **API Reference**: Complete API documentation
- **Architecture Guide**: Design patterns and code organization
- **ELF Primer**: Educational ELF format guide
- **Contributing Guide**: Development guidelines
- **Basic Usage Examples**: Practical usage examples
- **Educational Content**: Cybersecurity fundamentals and ELF deep dive

### Known Limitations
- Section headers: Not yet implemented (v0.2)
- Program headers: Not yet implemented (v0.2)
- Symbol tables: Not yet implemented (v0.3)
- String extraction: Not yet implemented (v0.2)
- Hex dumping: Not yet implemented (v0.3)
- Pattern search: Not yet implemented (v0.3)
- Binary comparison: Not yet implemented (v0.4)

---

## Version History

### v0.1.0 (Foundation Release)
- **Status**: Complete ✅
- **Focus**: ELF header parsing and core architecture
- **Testing**: 18 tests, 100% pass rate
- **Documentation**: Complete documentation suite
- **Ready for**: Community contributions and v0.2 development

### v0.2 (Planned)
- **Focus**: Section and segment analysis
- **Features**: Section headers, program headers, string extraction
- **Timeline**: Next major release

### v0.3 (Planned)
- **Focus**: Symbol tables and advanced features
- **Features**: Symbol parsing, hex dumping, pattern search
- **Timeline**: Future release

### v0.4 (Planned)
- **Focus**: Comparison and analysis
- **Features**: Binary comparison, relocation analysis
- **Timeline**: Future release

### v0.5 (Planned)
- **Focus**: Production ready
- **Features**: Performance optimization, CI/CD, packaging
- **Timeline**: Future release 