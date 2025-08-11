#include "elf/symbols.hpp"

namespace elf {

util::Expected<Symbols> Symbols::from_reader(const Reader& reader, const Header& header) {
  // TODO: Implement symbol parsing
  return util::make_expected_error<Symbols>(util::ErrorCode::UNSUPPORTED_FEATURE,
                                            "Symbol parsing not yet implemented");
}

}  // namespace elf