#pragma once

#include <cstdint>
#include <string>
#include <vector>

// Forward declarations for ELF types
namespace elf {
class Header;
}

namespace fmt {

// Formatting structures
struct Header;
struct Section;
struct Segment;
struct Symbol;
struct String;

// Output functions
void print_header(const elf::Header& header, bool json_output = false);
void print_sections(const std::vector<Section>& sections, bool json_output = false);
void print_segments(const std::vector<Segment>& segments, bool json_output = false);
void print_symbols(const std::vector<Symbol>& symbols, bool json_output = false);
void print_strings(const std::vector<String>& strings, const std::string& section_name,
                   bool json_output = false);
void print_hex_dump(const std::vector<uint8_t>& data, const std::string& section_name);

}  // namespace fmt