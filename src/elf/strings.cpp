#include "elf/strings.hpp"

namespace elf {

util::Expected<Strings> Strings::from_section(const Reader& reader,
                                              const std::string& section_name) {
  // TODO: Implement string parsing
  return util::make_expected_error<Strings>(util::ErrorCode::UNSUPPORTED_FEATURE,
                                            "String parsing not yet implemented");
}

}  // namespace elf