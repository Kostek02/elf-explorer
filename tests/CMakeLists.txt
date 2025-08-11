# Test source files
set(TEST_SOURCES
    unit/test_cli.cpp
    unit/test_reader.cpp
    unit/test_header.cpp
    unit/test_parser.cpp
    unit/test_sections.cpp
    unit/test_symbols.cpp
)

# Create test executable
add_executable(elf_explorer_tests ${TEST_SOURCES})

# Link against the core library
target_link_libraries(elf_explorer_tests PRIVATE elfexplorer)

# Link against GTest static libraries (Homebrew installation)
target_include_directories(elf_explorer_tests PRIVATE /opt/homebrew/include)
target_link_libraries(elf_explorer_tests PRIVATE 
    /opt/homebrew/Cellar/googletest/1.17.0/lib/libgtest.a
    /opt/homebrew/Cellar/googletest/1.17.0/lib/libgtest_main.a
)

# Add test
add_test(NAME elf_explorer_tests COMMAND elf_explorer_tests)

# Set test properties
set_tests_properties(elf_explorer_tests PROPERTIES
    TIMEOUT 30
) 