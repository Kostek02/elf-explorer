#include "elf/parser.hpp"
#include "elf/header.hpp"
#include "util/error.hpp"

namespace elf {

util::Expected<Parser> Parser::from_file(const std::string& path) {
  auto reader_result = Reader::from_file(path);
  if (!reader_result) {
    return util::make_expected_error<Parser>(reader_result.error().code,
                                             reader_result.error().message);
  }

  return util::make_expected(Parser(std::make_unique<Reader>(std::move(reader_result.value()))));
}

util::Expected<Parser> Parser::from_buffer(std::vector<uint8_t> data) {
  auto reader_result = Reader::from_buffer(std::move(data));
  if (!reader_result) {
    return util::make_expected_error<Parser>(reader_result.error().code,
                                             reader_result.error().message);
  }

  return util::make_expected(Parser(std::make_unique<Reader>(std::move(reader_result.value()))));
}

util::Expected<Header> Parser::get_header() const {
  if (!cached_header_) {
    auto header_result = Header::from_reader(*reader_);
    if (!header_result) {
      return header_result;
    }
    cached_header_ = std::make_unique<Header>(std::move(header_result.value()));
  }

  return *cached_header_;
}

util::Expected<Sections> Parser::get_sections() const {
  // TODO: Implement section parsing
  return util::make_expected_error<Sections>(util::ErrorCode::UNSUPPORTED_FEATURE,
                                             "Section parsing not yet implemented");
}

util::Expected<Segments> Parser::get_segments() const {
  // TODO: Implement segment parsing
  return util::make_expected_error<Segments>(util::ErrorCode::UNSUPPORTED_FEATURE,
                                             "Segment parsing not yet implemented");
}

util::Expected<Symbols> Parser::get_symbols() const {
  // TODO: Implement symbol parsing
  return util::make_expected_error<Symbols>(util::ErrorCode::UNSUPPORTED_FEATURE,
                                            "Symbol parsing not yet implemented");
}

util::Expected<Strings> Parser::get_strings(const std::string& section_name) const {
  // TODO: Implement string extraction
  return util::make_expected_error<Strings>(util::ErrorCode::UNSUPPORTED_FEATURE,
                                            "String extraction not yet implemented");
}

util::Expected<std::vector<uint8_t>> Parser::dump_section(const std::string& section_name) const {
  // TODO: Implement section dumping
  return util::make_expected_error<std::vector<uint8_t>>(util::ErrorCode::UNSUPPORTED_FEATURE,
                                                         "Section dumping not yet implemented");
}

bool Parser::is_64bit() const {
  auto header_result = get_header();
  if (!header_result) {
    return false;  // Default to 32-bit on error
  }
  return header_result->is_64bit();
}

bool Parser::is_little_endian() const {
  auto header_result = get_header();
  if (!header_result) {
    return true;  // Default to little endian on error
  }
  return header_result->is_little_endian();
}

}  // namespace elf