#include "fmt/table.hpp"
#include "elf/header.hpp"
#include <iostream>
#include <iomanip>

namespace fmt {

void print_header(const elf::Header& header, bool json_output) {
    if (json_output) {
        // TODO: Implement proper JSON output
        std::cout << "{\n"
                  << "  \"header\": {\n"
                  << "    \"class\": \"" << (header.is_64bit() ? "ELF64" : "ELF32") << "\",\n"
                  << "    \"data\": \"" << (header.is_little_endian() ? "2's complement, little endian" : "2's complement, big endian") << "\",\n"
                  << "    \"version\": \"1 (current)\",\n"
                  << "    \"osabi\": \"" << header.get_osabi_string() << "\",\n"
                  << "    \"type\": \"" << header.get_type_string() << "\",\n"
                  << "    \"machine\": \"" << header.get_machine_string() << "\"\n"
                  << "  }\n"
                  << "}" << std::endl;
    } else {
        std::cout << "ELF Header:\n"
                  << "  Class:   " << (header.is_64bit() ? "ELF64" : "ELF32") << "\n"
                  << "  Data:    " << (header.is_little_endian() ? "2's complement, little endian" : "2's complement, big endian") << "\n"
                  << "  Version: 1 (current)\n"
                  << "  OS/ABI:  " << header.get_osabi_string() << "\n"
                  << "  Type:    " << header.get_type_string() << "\n"
                  << "  Machine: " << header.get_machine_string() << std::endl;
    }
}

void print_sections(const std::vector<Section>& sections, bool json_output) {
    if (json_output) {
        std::cout << "{\n"
                  << "  \"sections\": {\n"
                  << "    \"status\": \"not implemented\",\n"
                  << "    \"version\": \"v0.2\"\n"
                  << "  }\n"
                  << "}" << std::endl;
    } else {
        std::cout << "Section Headers:\n"
                  << "  [Feature coming in v0.2 - Section parsing not yet implemented]\n"
                  << "  This will include:\n"
                  << "    - Section name resolution via .shstrtab\n"
                  << "    - Type, flags, and address information\n"
                  << "    - Pretty table formatting" << std::endl;
    }
}

void print_segments(const std::vector<Segment>& segments, bool json_output) {
    if (json_output) {
        std::cout << "{\n"
                  << "  \"segments\": {\n"
                  << "    \"status\": \"not implemented\",\n"
                  << "    \"version\": \"v0.2\"\n"
                  << "  }\n"
                  << "}" << std::endl;
    } else {
        std::cout << "Program Headers:\n"
                  << "  [Feature coming in v0.2 - Segment parsing not yet implemented]\n"
                  << "  This will include:\n"
                  << "    - PT_LOAD, PT_DYNAMIC segments\n"
                  << "    - Memory layout and permissions\n"
                  << "    - Segment flags and alignment" << std::endl;
    }
}

void print_symbols(const std::vector<Symbol>& symbols, bool json_output) {
    if (json_output) {
        std::cout << "{\n"
                  << "  \"symbols\": {\n"
                  << "    \"status\": \"not implemented\",\n"
                  << "    \"version\": \"v0.3\"\n"
                  << "  }\n"
                  << "}" << std::endl;
    } else {
        std::cout << "Symbol Table:\n"
                  << "  [Feature coming in v0.3 - Symbol parsing not yet implemented]\n"
                  << "  This will include:\n"
                  << "    - .symtab and .dynsym parsing\n"
                  << "    - Symbol binding and type analysis\n"
                  << "    - String table resolution" << std::endl;
    }
}

void print_strings(const std::vector<String>& strings, const std::string& section_name, bool json_output) {
    if (json_output) {
        std::cout << "{\n"
                  << "  \"strings\": {\n"
                  << "    \"section\": \"" << section_name << "\",\n"
                  << "    \"status\": \"not implemented\",\n"
                  << "    \"version\": \"v0.2\"\n"
                  << "  }\n"
                  << "}" << std::endl;
    } else {
        std::cout << "Strings from " << section_name << ":\n"
                  << "  [Feature coming in v0.2 - String extraction not yet implemented]\n"
                  << "  This will extract readable strings from:\n"
                  << "    - .rodata, .data sections\n"
                  << "    - String tables (.strtab, .dynstr)\n"
                  << "    - Other text-containing sections" << std::endl;
    }
}

void print_hex_dump(const std::vector<uint8_t>& data, const std::string& section_name) {
    std::cout << "Hex dump of " << section_name << ":\n"
              << "  [Feature coming in v0.3 - Hex dump not yet implemented]\n"
              << "  This will provide:\n"
              << "    - Canonical 16-byte rows with ASCII gutter\n"
              << "    - Offset and hex representation\n"
              << "    - Printable character display" << std::endl;
}

} // namespace fmt 