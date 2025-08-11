#pragma once

#include <vector>
#include "elf/header.hpp"
#include "elf/reader.hpp"
#include "elf/types.hpp"
#include "util/error.hpp"

namespace elf {

class Segments {
 public:
  // TODO: Implement segment parsing
  static util::Expected<Segments> from_reader(const Reader& reader, const Header& header);

  // TODO: Add segment access methods
  size_t count() const {
    return 0;
  }

  // Default constructor to make it complete
  Segments() = default;

 private:
  // TODO: Add segment data members
};

}  // namespace elf