#include "elf/header.hpp"
#include <iomanip>
#include <sstream>
#include "elf/reader.hpp"
#include "util/error.hpp"

namespace elf {

util::Expected<Header> Header::from_reader(const Reader& reader) {
  if (reader.size() < 64) {  // Minimum ELF header size
    return util::make_expected_error<Header>(util::ErrorCode::INVALID_HEADER_SIZE,
                                             "File too small for ELF header");
  }

  Header header;

  // Read and validate ELF magic
  auto magic = reader.read<std::array<uint8_t, 4>>(0);
  if (!magic) {
    return util::make_expected_error<Header>(util::ErrorCode::INVALID_ELF_MAGIC,
                                             "Failed to read ELF magic");
  }

  if (magic.value()[0] != ELFMAG0 || magic.value()[1] != ELFMAG1 || magic.value()[2] != ELFMAG2 ||
      magic.value()[3] != ELFMAG3) {
    return util::make_expected_error<Header>(util::ErrorCode::INVALID_ELF_MAGIC,
                                             "Invalid ELF magic number");
  }

  // Read ELF class
  auto elf_class = reader.read<uint8_t>(4);
  if (!elf_class) {
    return util::make_expected_error<Header>(util::ErrorCode::INVALID_ELF_CLASS,
                                             "Failed to read ELF class");
  }

  switch (elf_class.value()) {
    case static_cast<uint8_t>(Class::ELF32):
      header.class_ = Class::ELF32;
      break;
    case static_cast<uint8_t>(Class::ELF64):
      header.class_ = Class::ELF64;
      break;
    default:
      return util::make_expected_error<Header>(util::ErrorCode::UNSUPPORTED_ELF_CLASS,
                                               "Unsupported ELF class");
  }

  // Read data encoding
  auto data = reader.read<uint8_t>(5);
  if (!data) {
    return util::make_expected_error<Header>(util::ErrorCode::UNSUPPORTED_ELF_DATA,
                                             "Failed to read data encoding");
  }

  switch (data.value()) {
    case static_cast<uint8_t>(Data::LSB):
      header.data_ = Data::LSB;
      break;
    case static_cast<uint8_t>(Data::MSB):
      header.data_ = Data::MSB;
      break;
    default:
      return util::make_expected_error<Header>(util::ErrorCode::UNSUPPORTED_ELF_DATA,
                                               "Unsupported data encoding");
  }

  // Read version
  auto version = reader.read<uint8_t>(6);
  if (!version) {
    return util::make_expected_error<Header>(util::ErrorCode::INVALID_ELF_VERSION,
                                             "Failed to read ELF version");
  }

  if (version.value() != static_cast<uint8_t>(Version::CURRENT)) {
    return util::make_expected_error<Header>(util::ErrorCode::INVALID_ELF_VERSION,
                                             "Unsupported ELF version");
  }
  header.version_ = Version::CURRENT;

  // Read OS/ABI
  auto osabi = reader.read<uint8_t>(7);
  if (!osabi) {
    return util::make_expected_error<Header>(util::ErrorCode::INVALID_ELF_MACHINE,
                                             "Failed to read OS/ABI");
  }
  header.osabi_ = static_cast<OsAbi>(osabi.value());

  // Read type
  auto type = reader.read<uint16_t>(16);
  if (!type) {
    return util::make_expected_error<Header>(util::ErrorCode::INVALID_ELF_TYPE,
                                             "Failed to read ELF type");
  }
  header.type_ = static_cast<Type>(type.value());

  // Read machine
  auto machine = reader.read<uint16_t>(18);
  if (!machine) {
    return util::make_expected_error<Header>(util::ErrorCode::INVALID_ELF_MACHINE,
                                             "Failed to read machine type");
  }
  header.machine_ = static_cast<Machine>(machine.value());

  // Read remaining fields based on ELF class
  if (header.class_ == Class::ELF64) {
    // Read 64-bit specific fields
    auto entry = reader.read<uint64_t>(24);
    if (!entry) {
      return util::make_expected_error<Header>(util::ErrorCode::INVALID_HEADER_SIZE,
                                               "Failed to read entry point");
    }
    header.entry_ = entry.value();

    auto phoff = reader.read<uint64_t>(32);
    if (!phoff) {
      return util::make_expected_error<Header>(util::ErrorCode::INVALID_HEADER_SIZE,
                                               "Failed to read program header offset");
    }
    header.phoff_ = phoff.value();

    auto shoff = reader.read<uint64_t>(40);
    if (!shoff) {
      return util::make_expected_error<Header>(util::ErrorCode::INVALID_HEADER_SIZE,
                                               "Failed to read section header offset");
    }
    header.shoff_ = shoff.value();

    auto flags = reader.read<uint32_t>(48);
    if (!flags) {
      return util::make_expected_error<Header>(util::ErrorCode::INVALID_HEADER_SIZE,
                                               "Failed to read flags");
    }
    header.flags_ = flags.value();

    auto ehsize = reader.read<uint16_t>(52);
    if (!ehsize) {
      return util::make_expected_error<Header>(util::ErrorCode::INVALID_HEADER_SIZE,
                                               "Failed to read ELF header size");
    }
    header.ehsize_ = ehsize.value();

    auto phentsize = reader.read<uint16_t>(54);
    if (!phentsize) {
      return util::make_expected_error<Header>(util::ErrorCode::INVALID_HEADER_SIZE,
                                               "Failed to read program header entry size");
    }
    header.phentsize_ = phentsize.value();

    auto phnum = reader.read<uint16_t>(56);
    if (!phnum) {
      return util::make_expected_error<Header>(util::ErrorCode::INVALID_HEADER_SIZE,
                                               "Failed to read program header count");
    }
    header.phnum_ = phnum.value();

    auto shentsize = reader.read<uint16_t>(58);
    if (!shentsize) {
      return util::make_expected_error<Header>(util::ErrorCode::INVALID_HEADER_SIZE,
                                               "Failed to read section header entry size");
    }
    header.shentsize_ = shentsize.value();

    auto shnum = reader.read<uint16_t>(60);
    if (!shnum) {
      return util::make_expected_error<Header>(util::ErrorCode::INVALID_HEADER_SIZE,
                                               "Failed to read section header count");
    }
    header.shnum_ = shnum.value();

    auto shstrndx = reader.read<uint16_t>(62);
    if (!shstrndx) {
      return util::make_expected_error<Header>(util::ErrorCode::INVALID_HEADER_SIZE,
                                               "Failed to read section name string table index");
    }
    header.shstrndx_ = shstrndx.value();
  } else {
    // TODO: Implement 32-bit header parsing
    return util::make_expected_error<Header>(util::ErrorCode::UNSUPPORTED_FEATURE,
                                             "32-bit ELF support not yet implemented");
  }

  return util::make_expected(std::move(header));
}

bool Header::is_valid() const {
  return class_ != Class::NONE && data_ != Data::NONE && version_ != Version::NONE;
}

std::string Header::get_type_string() const {
  switch (type_) {
    case Type::NONE:
      return "NONE";
    case Type::REL:
      return "REL";
    case Type::EXEC:
      return "EXEC";
    case Type::DYN:
      return "DYN";
    case Type::CORE:
      return "CORE";
    default:
      return "UNKNOWN";
  }
}

std::string Header::get_machine_string() const {
  switch (machine_) {
    case Machine::NONE:
      return "None";
    case Machine::X86_32:
      return "Intel 80386";
    case Machine::X86_64:
      return "Advanced Micro Devices X86-64";
    case Machine::ARM:
      return "ARM";
    case Machine::AARCH64:
      return "AArch64";
    case Machine::RISCV:
      return "RISC-V";
    default:
      return "Unknown";
  }
}

std::string Header::get_osabi_string() const {
  switch (osabi_) {
    case OsAbi::SYSV:
      return "UNIX - System V";
    case OsAbi::HPUX:
      return "UNIX - HP-UX";
    case OsAbi::NETBSD:
      return "UNIX - NetBSD";
    case OsAbi::LINUX:
      return "UNIX - Linux";
    case OsAbi::SOLARIS:
      return "UNIX - Solaris";
    case OsAbi::AIX:
      return "UNIX - AIX";
    case OsAbi::IRIX:
      return "UNIX - IRIX";
    case OsAbi::FREEBSD:
      return "UNIX - FreeBSD";
    case OsAbi::OPENBSD:
      return "UNIX - OpenBSD";
    default:
      return "Unknown";
  }
}

}  // namespace elf