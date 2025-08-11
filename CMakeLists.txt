cmake_minimum_required(VERSION 3.16)
project(elf_explorer VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler flags
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra -fsanitize=address")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

# Enable testing
enable_testing()

# Core library source files (everything except main.cpp)
set(ELF_EXPLORER_LIB_SOURCES
    src/cli/args.cpp
    src/elf/header.cpp
    src/elf/parser.cpp
    src/elf/reader.cpp
    src/elf/sections.cpp
    src/elf/segments.cpp
    src/elf/symbols.cpp
    src/elf/strings.cpp
    src/fmt/table.cpp
    src/util/bytes.cpp
)

# Create the core library
add_library(elfexplorer STATIC ${ELF_EXPLORER_LIB_SOURCES})

# Set include directories for the library
target_include_directories(elfexplorer PUBLIC src)

# Main executable
add_executable(elf-explore src/main.cpp)
target_link_libraries(elf-explore PRIVATE elfexplorer)

# Find GTest
find_package(GTest QUIET)
if(NOT GTest_FOUND)
    find_package(googletest QUIET)
endif()

if(NOT GTest_FOUND AND NOT googletest_FOUND)
    # Try to find GTest manually - prefer static libraries
    find_path(GTEST_INCLUDE_DIR gtest/gtest.h
        PATHS
        /usr/include
        /usr/local/include
        /opt/homebrew/include
        /opt/local/include
    )
    
    find_library(GTEST_LIBRARY
        NAMES gtest
        PATHS
        /usr/lib
        /usr/local/lib
        /opt/homebrew/lib
        /opt/local/lib
        /opt/homebrew/Cellar/googletest/*/lib
    )
    
    find_library(GTEST_MAIN_LIBRARY
        NAMES gtest_main
        PATHS
        /usr/lib
        /usr/local/lib
        /opt/homebrew/lib
        /opt/local/lib
        /opt/homebrew/Cellar/googletest/*/lib
    )
    
    if(GTEST_INCLUDE_DIR AND GTEST_LIBRARY AND GTEST_MAIN_LIBRARY)
        set(GTEST_FOUND TRUE)
        set(GTEST_INCLUDE_DIRS ${GTEST_INCLUDE_DIR})
        set(GTEST_LIBRARIES ${GTEST_LIBRARY} ${GTEST_MAIN_LIBRARY})
    endif()
endif()

if(GTEST_FOUND)
    # Test executable
    add_subdirectory(tests)
else()
    message(WARNING "GoogleTest not found. Tests will be disabled.")
endif() 