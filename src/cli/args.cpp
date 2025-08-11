#include "cli/args.hpp"
#include <iostream>
#include <algorithm>
#include <cstring>

namespace cli {

util::Expected<Arguments> parse_args(int argc, char* argv[]) {
    if (argc < 2) {
        return util::make_expected_error<Arguments>(
            util::ErrorCode::INVALID_ARGUMENTS, "No input file specified");
    }

    Arguments args;
    bool input_file_set = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--help" || arg == "-h") {
            print_usage(argv[0]);
            std::exit(0);
        }

        if (arg == "--version" || arg == "-v") {
            print_version();
            std::exit(0);
        }

        if (arg == "--header" || arg == "-H") {
            args.show_header = true;
            continue;
        }

        if (arg == "--sections" || arg == "-S") {
            args.show_sections = true;
            continue;
        }

        if (arg == "--segments" || arg == "-P") {
            args.show_segments = true;
            continue;
        }

        if (arg == "--symbols" || arg == "-s") {
            args.show_symbols = true;
            continue;
        }

        if (arg == "--json" || arg == "-j") {
            args.json_output = true;
            continue;
        }

        if (arg == "--quiet" || arg == "-q") {
            args.quiet = true;
            continue;
        }

        if (arg == "--color" || arg == "-c") {
            args.color_output = true;
            continue;
        }

        if (arg.substr(0, 8) == "--strings") {
            if (arg == "--strings") {
                // Default to common string sections
                args.strings_sections = {".rodata", ".data", ".bss"};
            } else if (arg.substr(0, 9) == "--strings=") {
                std::string sections = arg.substr(9);
                // Parse comma-separated section names
                size_t pos = 0;
                while ((pos = sections.find(',')) != std::string::npos) {
                    args.strings_sections.push_back(sections.substr(0, pos));
                    sections.erase(0, pos + 1);
                }
                if (!sections.empty()) {
                    args.strings_sections.push_back(sections);
                }
            }
            continue;
        }

        if (arg.substr(0, 6) == "--dump") {
            if (arg == "--dump") {
                if (i + 1 >= argc) {
                    return util::make_expected_error<Arguments>(
                        util::ErrorCode::INVALID_ARGUMENTS, "--dump requires a section name");
                }
                args.dump_section = argv[++i];
            } else if (arg.substr(0, 7) == "--dump=") {
                args.dump_section = arg.substr(7);
            }
            continue;
        }

        if (arg.substr(0, 6) == "--grep") {
            if (arg == "--grep") {
                if (i + 1 >= argc) {
                    return util::make_expected_error<Arguments>(
                        util::ErrorCode::INVALID_ARGUMENTS, "--grep requires a pattern");
                }
                args.grep_pattern = argv[++i];
            } else if (arg.substr(0, 7) == "--grep=") {
                args.grep_pattern = arg.substr(7);
            }
            continue;
        }

        if (arg.substr(0, 6) == "--diff") {
            if (arg == "--diff") {
                if (i + 1 >= argc) {
                    return util::make_expected_error<Arguments>(
                        util::ErrorCode::INVALID_ARGUMENTS, "--diff requires a file path");
                }
                args.diff_file = argv[++i];
            } else if (arg.substr(0, 7) == "--diff=") {
                args.diff_file = arg.substr(7);
            }
            continue;
        }

        // If not a flag, treat as input file
        if (!input_file_set) {
            args.input_file = arg;
            input_file_set = true;
        } else {
            return util::make_expected_error<Arguments>(
                util::ErrorCode::INVALID_ARGUMENTS, "Multiple input files specified");
        }
    }

    if (!input_file_set) {
        return util::make_expected_error<Arguments>(
            util::ErrorCode::INVALID_ARGUMENTS, "No input file specified");
    }

    // If no specific operations requested, show header by default
    if (!args.show_header && !args.show_sections && !args.show_segments && 
        !args.show_symbols && args.strings_sections.empty() && 
        args.dump_section.empty() && args.grep_pattern.empty()) {
        args.show_header = true;
    }

    return util::make_expected(std::move(args));
}

void print_usage(const char* program_name) {
    std::cout << "ELF Explorer - Parse and explore ELF binaries\n\n";
    std::cout << "Usage: " << program_name << " <file> [options]\n\n";
    std::cout << "Options:\n";
    std::cout << "  -H, --header              Show ELF header information\n";
    std::cout << "  -S, --sections            List section headers\n";
    std::cout << "  -P, --segments            List program headers (segments)\n";
    std::cout << "  -s, --symbols             Show symbol table\n";
    std::cout << "  --strings[=SECTION,...]   Extract strings from sections\n";
    std::cout << "  --dump=SECTION            Hex dump of section contents\n";
    std::cout << "  --grep=PATTERN            Search for pattern in strings/symbols\n";
    std::cout << "  --diff=FILE               Compare with another ELF file\n";
    std::cout << "  -j, --json                Output in JSON format\n";
    std::cout << "  -q, --quiet               Minimal output for scripting\n";
    std::cout << "  -c, --color               Enable colored output\n";
    std::cout << "  -h, --help                Show this help message\n";
    std::cout << "  -v, --version             Show version information\n\n";
    std::cout << "Examples:\n";
    std::cout << "  " << program_name << " /bin/ls --header --sections\n";
    std::cout << "  " << program_name << " libm.so --symbols --strings .rodata\n";
    std::cout << "  " << program_name << " a.out --dump .text\n";
    std::cout << "  " << program_name << " one.elf --diff two.elf --json\n";
}

void print_version() {
    std::cout << "ELF Explorer v0.1.0\n";
    std::cout << "A modern C++ tool for parsing and exploring ELF binaries\n";
}

} // namespace cli 