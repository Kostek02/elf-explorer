#include "elf/segments.hpp"

namespace elf {

util::Expected<Segments> Segments::from_reader(const Reader& reader, const Header& header) {
  // TODO: Implement segment parsing
  return util::make_expected_error<Segments>(util::ErrorCode::UNSUPPORTED_FEATURE,
                                             "Segment parsing not yet implemented");
}

}  // namespace elf