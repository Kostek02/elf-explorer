#pragma once

#include <string>
#include <vector>
#include "util/error.hpp"

namespace cli {

struct Arguments {
    std::string input_file;
    std::string diff_file;
    bool show_header = false;
    bool show_sections = false;
    bool show_segments = false;
    bool show_symbols = false;
    std::vector<std::string> strings_sections;
    std::string dump_section;
    std::string grep_pattern;
    bool json_output = false;
    bool quiet = false;
    bool color_output = false;
};

// Parse command line arguments
util::Expected<Arguments> parse_args(int argc, char* argv[]);

// Print usage information
void print_usage(const char* program_name);

// Print version information
void print_version();

} // namespace cli 