#pragma once

#include <string>
#include "elf/reader.hpp"
#include "elf/types.hpp"
#include "util/error.hpp"

namespace elf {

class Header {
 public:
  // Create header from reader
  static util::Expected<Header> from_reader(const Reader& reader);

  // Getters for header fields
  Class get_class() const {
    return class_;
  }
  Data get_data() const {
    return data_;
  }
  Version get_version() const {
    return version_;
  }
  OsAbi get_osabi() const {
    return osabi_;
  }
  Type get_type() const {
    return type_;
  }
  Machine get_machine() const {
    return machine_;
  }
  Address get_entry() const {
    return entry_;
  }
  Offset get_phoff() const {
    return phoff_;
  }
  Offset get_shoff() const {
    return shoff_;
  }
  std::uint32_t get_flags() const {
    return flags_;
  }
  std::uint16_t get_ehsize() const {
    return ehsize_;
  }
  std::uint16_t get_phentsize() const {
    return phentsize_;
  }
  std::uint16_t get_phnum() const {
    return phnum_;
  }
  std::uint16_t get_shentsize() const {
    return shentsize_;
  }
  std::uint16_t get_shnum() const {
    return shnum_;
  }
  std::uint16_t get_shstrndx() const {
    return shstrndx_;
  }

  // Utility methods
  bool is_64bit() const {
    return class_ == Class::ELF64;
  }
  bool is_little_endian() const {
    return data_ == Data::LSB;
  }
  bool is_big_endian() const {
    return data_ == Data::MSB;
  }

  // Validation
  bool is_valid() const;
  std::string get_type_string() const;
  std::string get_machine_string() const;
  std::string get_osabi_string() const;

 private:
  Header() = default;

  Class class_ = Class::NONE;
  Data data_ = Data::NONE;
  Version version_ = Version::NONE;
  OsAbi osabi_ = OsAbi::NONE;
  Type type_ = Type::NONE;
  Machine machine_ = Machine::NONE;
  Address entry_ = 0;
  Offset phoff_ = 0;
  Offset shoff_ = 0;
  std::uint32_t flags_ = 0;
  std::uint16_t ehsize_ = 0;
  std::uint16_t phentsize_ = 0;
  std::uint16_t phnum_ = 0;
  std::uint16_t shentsize_ = 0;
  std::uint16_t shnum_ = 0;
  std::uint16_t shstrndx_ = 0;
};

}  // namespace elf