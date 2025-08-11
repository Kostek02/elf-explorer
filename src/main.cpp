#include "cli/args.hpp"
#include "elf/parser.hpp"
#include "fmt/table.hpp"
#include "util/error.hpp"
#include <iostream>
#include <cstdlib>

int main(int argc, char* argv[]) {
    try {
        // Parse command line arguments
        auto args = cli::parse_args(argc, argv);
        if (!args) {
            std::cerr << "Error: " << args.error() << std::endl;
            std::cerr << "Use --help for usage information" << std::endl;
            return EXIT_FAILURE;
        }

        // Parse ELF file
        auto parser = elf::Parser::from_file(args->input_file);
        if (!parser) {
            std::cerr << "Error: " << parser.error() << std::endl;
            return EXIT_FAILURE;
        }

        // Execute requested operations
        if (args->show_header) {
            auto header = parser->get_header();
            if (!header) {
                std::cerr << "Error reading header: " << header.error() << std::endl;
                return EXIT_FAILURE;
            }
            fmt::print_header(*header, args->json_output);
        }

        if (args->show_sections) {
            auto sections = parser->get_sections();
            if (!sections) {
                std::cerr << "Error reading sections: " << sections.error() << std::endl;
                return EXIT_FAILURE;
            }
            std::cout << "Section Headers:" << std::endl;
            std::cout << "  [Feature coming in v0.2 - Section parsing not yet implemented]" << std::endl;
        }

        if (args->show_segments) {
            auto segments = parser->get_segments();
            if (!segments) {
                std::cerr << "Error reading segments: " << segments.error() << std::endl;
                return EXIT_FAILURE;
            }
            std::cout << "Program Headers:" << std::endl;
            std::cout << "  [Feature coming in v0.2 - Segment parsing not yet implemented]" << std::endl;
        }

        if (args->show_symbols) {
            auto symbols = parser->get_symbols();
            if (!symbols) {
                std::cerr << "Error reading symbols: " << symbols.error() << std::endl;
                return EXIT_FAILURE;
            }
            std::cout << "Symbol Table:" << std::endl;
            std::cout << "  [Feature coming in v0.3 - Symbol parsing not yet implemented]" << std::endl;
        }

        if (!args->strings_sections.empty()) {
            for (const auto& section_name : args->strings_sections) {
                auto strings = parser->get_strings(section_name);
                if (!strings) {
                    std::cerr << "Error reading strings from " << section_name 
                              << ": " << strings.error() << std::endl;
                    continue;
                }
                std::cout << "Strings from " << section_name << ":" << std::endl;
                std::cout << "  [Feature coming in v0.2 - String extraction not yet implemented]" << std::endl;
            }
        }

        if (!args->dump_section.empty()) {
            auto dump = parser->dump_section(args->dump_section);
            if (!dump) {
                std::cerr << "Error dumping section " << args->dump_section 
                          << ": " << dump.error() << std::endl;
                return EXIT_FAILURE;
            }
            std::cout << "Hex dump of " << args->dump_section << ":" << std::endl;
            std::cout << "  [Feature coming in v0.3 - Hex dump not yet implemented]" << std::endl;
        }

        // If no specific options were given, show header by default
        if (!args->show_header && !args->show_sections && !args->show_segments && 
            !args->show_symbols && args->strings_sections.empty() && args->dump_section.empty()) {
            auto header = parser->get_header();
            if (header) {
                fmt::print_header(*header, args->json_output);
            }
        }

        return EXIT_SUCCESS;
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
} 