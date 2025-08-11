# Contributing to ELF Explorer

Thank you for your interest in contributing to ELF Explorer! This document provides guidelines and information for contributors.

## Table of Contents

1. [Getting Started](#getting-started)
2. [Development Environment](#development-environment)
3. [Code Style and Standards](#code-style-and-standards)
4. [Testing Guidelines](#testing-guidelines)
5. [Submitting Changes](#submitting-changes)
6. [Areas for Contribution](#areas-for-contribution)
7. [Communication](#communication)

## Getting Started

### Prerequisites

Before contributing, ensure you have:

- **C++20 compatible compiler** (GCC 10+, Clang 12+, or MSVC 2019+)
- **CMake 3.16+**
- **Git** for version control
- **GoogleTest** for running tests
- **clang-format** for code formatting (optional but recommended)

### Setting Up Your Development Environment

1. **Fork the repository**:
   ```bash
   # Fork on GitHub, then clone your fork
   git clone https://github.com/YOUR_USERNAME/elf-explorer.git
   cd elf-explorer
   ```

2. **Set up the upstream remote**:
   ```bash
   git remote add upstream https://github.com/kljr/elf-explorer.git
   ```

3. **Create a development branch**:
   ```bash
   git checkout -b feature/your-feature-name
   ```

4. **Build the project**:
   ```bash
   mkdir build && cd build
   cmake -DCMAKE_BUILD_TYPE=Debug ..
   make -j$(nproc)
   ```

5. **Run tests**:
   ```bash
   make test
   ```

## Development Environment

### Recommended Tools

#### Code Editor/IDE
- **Visual Studio Code** with C++ extensions
- **CLion** (JetBrains)
- **Vim/Neovim** with C++ plugins
- **Emacs** with C++ mode

#### Essential Extensions/Plugins
- **clang-format** integration
- **clang-tidy** for static analysis
- **CMake** support
- **Git** integration

### Build Configuration

#### Debug Build (Recommended for Development)
```bash
mkdir build-debug && cd build-debug
cmake -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON ..
make -j$(nproc)
```

#### Release Build (For Testing Performance)
```bash
mkdir build-release && cd build-release
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)
```

#### With Additional Tools
```bash
cmake -DCMAKE_BUILD_TYPE=Debug \
      -DENABLE_SANITIZERS=ON \
      -DENABLE_LINTING=ON \
      -DENABLE_COVERAGE=ON ..
```

## Code Style and Standards

### C++ Style Guide

ELF Explorer follows the **Google C++ Style Guide** with some adaptations:

#### Naming Conventions
- **Classes and Enums**: `PascalCase` (e.g., `ElfHeader`, `Parser`)
- **Functions and Variables**: `snake_case` (e.g., `parse_elf_file`, `section_count`)
- **Constants**: `UPPER_SNAKE_CASE` (e.g., `MAX_SECTION_COUNT`)
- **Namespaces**: `lowercase` (e.g., `elf`, `util`, `cli`)

#### Formatting
- **Indentation**: 4 spaces (no tabs)
- **Line length**: 100 characters maximum
- **Braces**: K&R style (opening brace on same line)
- **Spacing**: Consistent spacing around operators and keywords

#### Example
```cpp
class ElfParser {
public:
    static Expected<ElfParser> from_file(const std::string& path);
    
    Expected<const Header&> get_header() const;
    
private:
    std::unique_ptr<Reader> reader_;
    std::unique_ptr<Header> header_;
};

namespace util {
    template<typename T>
    Expected<T> make_expected(T&& value) {
        return Expected<T>(std::forward<T>(value));
    }
}
```

### Code Quality Standards

#### Required Practices
- **Use `Expected<T>` for error handling** (no exceptions across module boundaries)
- **RAII for resource management** (smart pointers, automatic cleanup)
- **Const correctness** (mark methods as `const` when appropriate)
- **Bounds checking** (all file access must be validated)
- **Type safety** (use strong types and enum classes)

#### Code Documentation
- **Header comments** for all public interfaces
- **Inline comments** for complex algorithms
- **Doxygen-style comments** for API documentation
- **README updates** for user-facing changes

#### Example Documentation
```cpp
/**
 * @brief Parses ELF header from file data
 * 
 * @param reader The file reader containing ELF data
 * @return Expected<Header> Parsed header or error
 * 
 * @note This function validates the ELF magic number and basic structure
 */
static Expected<Header> from_reader(const Reader& reader);
```

### Automated Formatting

#### Using clang-format
```bash
# Format a single file
clang-format -i src/elf/header.cpp

# Format all C++ files
find src tests -name "*.cpp" -o -name "*.hpp" | xargs clang-format -i
```

#### Pre-commit Hook (Optional)
Create `.git/hooks/pre-commit`:
```bash
#!/bin/bash
# Format staged C++ files
git diff --cached --name-only --diff-filter=ACM | grep -E '\.(cpp|hpp)$' | xargs clang-format -i
git add -u
```

## Testing Guidelines

### Test Structure

Tests are organized by module in `tests/unit/`:

```
tests/unit/
├── test_cli.cpp       # CLI argument parsing tests
├── test_reader.cpp    # File reader tests
├── test_header.cpp    # ELF header parsing tests
├── test_parser.cpp    # High-level parser tests
├── test_sections.cpp  # Section parsing tests
└── test_symbols.cpp   # Symbol parsing tests
```

### Writing Tests

#### Test Naming Convention
```cpp
// Test class: ComponentTest
class HeaderTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup test data
    }
    
    void TearDown() override {
        // Cleanup if needed
    }
};

// Test method: ComponentTest_Scenario_ExpectedResult
TEST_F(HeaderTest, ValidELF64Header_ReturnsSuccess) {
    // Test implementation
}

TEST_F(HeaderTest, InvalidMagic_ReturnsError) {
    // Test implementation
}
```

#### Test Patterns

**Happy Path Testing**:
```cpp
TEST_F(HeaderTest, ValidELF64Header) {
    auto header = elf::Header::from_reader(*reader_);
    ASSERT_TRUE(header.has_value());
    EXPECT_TRUE(header->is_valid());
    EXPECT_TRUE(header->is_64bit());
    EXPECT_EQ(header->get_machine_string(), "Advanced Micro Devices X86-64");
}
```

**Error Path Testing**:
```cpp
TEST_F(HeaderTest, InvalidMagic) {
    std::vector<uint8_t> invalid_data = {0x00, 0x01, 0x02, 0x03};
    auto reader = elf::Reader::from_buffer(invalid_data);
    auto header = elf::Header::from_reader(*reader);
    
    ASSERT_FALSE(header.has_value());
    EXPECT_EQ(header.error().code, util::ErrorCode::INVALID_ELF_MAGIC);
}
```

**Edge Case Testing**:
```cpp
TEST_F(HeaderTest, EmptyFile) {
    std::vector<uint8_t> empty_data;
    auto reader = elf::Reader::from_buffer(empty_data);
    auto header = elf::Header::from_reader(*reader);
    
    ASSERT_FALSE(header.has_value());
    EXPECT_EQ(header.error().code, util::ErrorCode::INVALID_ELF_MAGIC);
}
```

### Running Tests

```bash
# Run all tests
make test

# Run specific test
./tests/elf_explorer_tests --gtest_filter=HeaderTest*

# Run with verbose output
./tests/elf_explorer_tests --gtest_output=verbose

# Run with sanitizers
cmake -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON ..
make test
```

### Test Coverage

Aim for **>90% line coverage** for new code:

```bash
# Generate coverage report (when implemented)
cmake -DENABLE_COVERAGE=ON ..
make coverage
```

## Submitting Changes

### Commit Guidelines

Follow **Conventional Commits** format:

```
<type>[optional scope]: <description>

[optional body]

[optional footer(s)]
```

#### Commit Types
- **feat**: New feature
- **fix**: Bug fix
- **docs**: Documentation changes
- **style**: Code style changes (formatting, etc.)
- **refactor**: Code refactoring
- **test**: Adding or updating tests
- **chore**: Maintenance tasks

#### Examples
```bash
feat: add section header parsing support
fix: bounds check string table offset
docs: add API documentation for Parser class
test: add unit tests for symbol table parsing
refactor: extract common ELF validation logic
```

### Pull Request Process

1. **Create a feature branch**:
   ```bash
   git checkout -b feature/your-feature-name
   ```

2. **Make your changes**:
   - Write code following the style guide
   - Add comprehensive tests
   - Update documentation if needed

3. **Test your changes**:
   ```bash
   make test
   ./tests/elf_explorer_tests --gtest_filter=*YourTest*
   ```

4. **Format your code**:
   ```bash
   find src tests -name "*.cpp" -o -name "*.hpp" | xargs clang-format -i
   ```

5. **Commit your changes**:
   ```bash
   git add .
   git commit -m "feat: add your feature description"
   ```

6. **Push to your fork**:
   ```bash
   git push origin feature/your-feature-name
   ```

7. **Create a Pull Request**:
   - Use the PR template
   - Describe your changes clearly
   - Link any related issues
   - Request review from maintainers

### Pull Request Template

```markdown
## Description
Brief description of the changes

## Type of Change
- [ ] Bug fix
- [ ] New feature
- [ ] Documentation update
- [ ] Code refactoring
- [ ] Test addition/update

## Testing
- [ ] All tests pass
- [ ] Added new tests for new functionality
- [ ] Updated existing tests if needed

## Checklist
- [ ] Code follows the style guide
- [ ] Self-review completed
- [ ] Documentation updated
- [ ] No breaking changes (or documented if necessary)

## Related Issues
Closes #123
```

## Areas for Contribution

### High Priority (v0.2)
- **Section Header Parsing**: Implement `elf::Sections::from_reader()`
- **Program Header Parsing**: Implement `elf::Segments::from_reader()`
- **String Extraction**: Implement string extraction from sections
- **Output Formatting**: Complete JSON output implementation

### Medium Priority (v0.3)
- **Symbol Table Parsing**: Implement `elf::Symbols::from_reader()`
- **Hex Dump Functionality**: Implement section hex dumping
- **Pattern Search**: Implement `--grep` functionality
- **Performance Optimization**: Improve parsing speed and memory usage

### Low Priority (v0.4+)
- **32-bit ELF Support**: Add ELF32 parsing capabilities
- **Binary Comparison**: Implement `--diff` functionality
- **Relocation Analysis**: Parse relocation tables
- **Dynamic Analysis**: Add runtime analysis features

### Documentation and Infrastructure
- **API Documentation**: Expand and improve API docs
- **Examples**: Create more usage examples
- **CI/CD**: Improve build and test automation
- **Performance Benchmarks**: Add benchmarking suite

### Good First Issues

For new contributors, these are good starting points:

1. **Add missing error codes** in `src/util/error.hpp`
2. **Improve error messages** with more context
3. **Add validation tests** for edge cases
4. **Create test fixtures** for different ELF file types
5. **Improve documentation** for existing functions

## Communication

### Getting Help

- **GitHub Issues**: For bug reports and feature requests
- **GitHub Discussions**: For questions and general discussion
- **Pull Request Comments**: For specific code review feedback

### Code Review Process

1. **Automated Checks**: CI will run tests and style checks
2. **Maintainer Review**: At least one maintainer must approve
3. **Address Feedback**: Respond to review comments and make changes
4. **Merge**: Once approved, changes will be merged

### Review Guidelines

When reviewing code, consider:

- **Correctness**: Does the code work as intended?
- **Safety**: Are there potential security or memory issues?
- **Performance**: Is the implementation efficient?
- **Maintainability**: Is the code clear and well-documented?
- **Testability**: Are there adequate tests?

### Feedback Guidelines

- **Be constructive**: Focus on the code, not the person
- **Be specific**: Point to exact lines and explain why
- **Be helpful**: Suggest improvements when possible
- **Be respectful**: Maintain a positive and welcoming environment

## Recognition

Contributors will be recognized in:

- **README.md**: List of contributors
- **Release Notes**: Credit for significant contributions
- **GitHub**: Contributor statistics and profile

## License

By contributing to ELF Explorer, you agree that your contributions will be licensed under the MIT License.

---

Thank you for contributing to ELF Explorer! Your help makes the project better for everyone in the reverse engineering and security communities. 