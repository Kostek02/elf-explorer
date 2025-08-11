#include "elf/reader.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>

namespace elf {

util::Expected<Reader> Reader::from_file(const std::string& path) {
  std::ifstream file(path, std::ios::binary | std::ios::ate);
  if (!file.is_open()) {
    return util::make_expected_error<Reader>(util::ErrorCode::FILE_NOT_FOUND,
                                             "Could not open file: " + path);
  }

  auto file_size = file.tellg();
  if (file_size <= 0) {
    return util::make_expected_error<Reader>(util::ErrorCode::FILE_READ_ERROR,
                                             "Invalid file size: " + path);
  }

  std::vector<uint8_t> data(static_cast<size_t>(file_size));
  file.seekg(0);
  file.read(reinterpret_cast<char*>(data.data()), file_size);

  if (file.gcount() != file_size) {
    return util::make_expected_error<Reader>(util::ErrorCode::FILE_READ_ERROR,
                                             "Failed to read entire file: " + path);
  }

  return util::make_expected(Reader(std::move(data)));
}

util::Expected<Reader> Reader::from_buffer(std::vector<uint8_t> data) {
  return util::make_expected(Reader(std::move(data)));
}

util::Expected<std::string> Reader::read_string(size_t offset) const {
  if (!is_valid_offset(offset)) {
    return util::make_expected_error<std::string>(util::ErrorCode::OUT_OF_BOUNDS_READ,
                                                  "String offset out of bounds");
  }

  // Find null terminator
  auto start = data_.begin() + offset;
  auto end = data_.end();
  auto null_pos = std::find(start, end, '\0');

  if (null_pos == end) {
    return util::make_expected_error<std::string>(util::ErrorCode::STRING_NOT_FOUND,
                                                  "String not null-terminated");
  }

  return std::string(start, null_pos);
}

util::Expected<std::string> Reader::read_string(size_t offset, size_t max_length) const {
  if (!is_valid_offset(offset)) {
    return util::make_expected_error<std::string>(util::ErrorCode::OUT_OF_BOUNDS_READ,
                                                  "String offset out of bounds");
  }

  size_t available = data_.size() - offset;
  size_t length = std::min(max_length, available);

  auto start = data_.begin() + offset;
  auto end = start + length;
  auto null_pos = std::find(start, end, '\0');

  if (null_pos != end) {
    length = null_pos - start;
  }

  return std::string(start, start + length);
}

util::Expected<std::span<const uint8_t>> Reader::subspan(size_t offset, size_t size) const {
  if (!is_valid_range(offset, size)) {
    return util::make_expected_error<std::span<const uint8_t>>(util::ErrorCode::OUT_OF_BOUNDS_READ,
                                                               "Subspan out of bounds");
  }

  return std::span<const uint8_t>(&data_[offset], size);
}

}  // namespace elf