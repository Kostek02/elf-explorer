#pragma once

#include "elf/reader.hpp"
#include "elf/types.hpp"
#include "elf/header.hpp"
#include "elf/sections.hpp"
#include "elf/segments.hpp"
#include "elf/symbols.hpp"
#include "elf/strings.hpp"
#include "util/error.hpp"
#include <memory>
#include <string>

namespace elf {

class Parser {
public:
    // Create parser from file
    static util::Expected<Parser> from_file(const std::string& path);
    
    // Create parser from buffer
    static util::Expected<Parser> from_buffer(std::vector<uint8_t> data);
    
    // Get ELF header
    util::Expected<Header> get_header() const;
    
    // Get section headers
    util::Expected<Sections> get_sections() const;
    
    // Get program headers (segments)
    util::Expected<Segments> get_segments() const;
    
    // Get symbol table
    util::Expected<Symbols> get_symbols() const;
    
    // Get strings from specific section
    util::Expected<Strings> get_strings(const std::string& section_name) const;
    
    // Dump section contents as hex
    util::Expected<std::vector<uint8_t>> dump_section(const std::string& section_name) const;
    
    // Get file reader
    const Reader& reader() const { return *reader_; }
    
    // Check if ELF is 64-bit
    bool is_64bit() const;
    
    // Check if ELF is little endian
    bool is_little_endian() const;

private:
    explicit Parser(std::unique_ptr<Reader> reader) : reader_(std::move(reader)) {}
    
    std::unique_ptr<Reader> reader_;
    mutable std::unique_ptr<Header> cached_header_;
    mutable std::unique_ptr<Sections> cached_sections_;
    mutable std::unique_ptr<Segments> cached_segments_;
    mutable std::unique_ptr<Symbols> cached_symbols_;
};

} // namespace elf 