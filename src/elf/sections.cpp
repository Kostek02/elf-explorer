#include "elf/sections.hpp"

namespace elf {

util::Expected<Sections> Sections::from_reader(const Reader& reader, const Header& header) {
  // TODO: Implement section parsing
  return util::make_expected_error<Sections>(util::ErrorCode::UNSUPPORTED_FEATURE,
                                             "Section parsing not yet implemented");
}

}  // namespace elf