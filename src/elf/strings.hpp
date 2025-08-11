#pragma once

#include <string>
#include <vector>
#include "elf/reader.hpp"
#include "elf/types.hpp"
#include "util/error.hpp"

namespace elf {

class Strings {
 public:
  // TODO: Implement string parsing
  static util::Expected<Strings> from_section(const Reader& reader,
                                              const std::string& section_name);

  // TODO: Add string access methods
  size_t count() const {
    return 0;
  }

  // Default constructor to make it complete
  Strings() = default;

 private:
  // TODO: Add string data members
};

}  // namespace elf