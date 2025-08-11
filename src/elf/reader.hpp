#pragma once

#include <vector>
#include <string>
#include <span>
#include "util/error.hpp"

namespace elf {

class Reader {
public:
    // Create reader from file path
    static util::Expected<Reader> from_file(const std::string& path);
    
    // Create reader from memory buffer
    static util::Expected<Reader> from_buffer(std::vector<uint8_t> data);
    
    // Get file size
    size_t size() const { return data_.size(); }
    
    // Check if offset is within bounds
    bool is_valid_offset(size_t offset) const { return offset < data_.size(); }
    
    // Check if range is within bounds
    bool is_valid_range(size_t offset, size_t size) const {
        return offset < data_.size() && size <= data_.size() - offset;
    }
    
    // Read single value at offset
    template<typename T>
    util::Expected<T> read(size_t offset) const {
        if (!is_valid_range(offset, sizeof(T))) {
            return util::make_expected_error<T>(
                util::ErrorCode::OUT_OF_BOUNDS_READ, 
                "Offset " + std::to_string(offset) + " out of bounds");
        }
        return *reinterpret_cast<const T*>(&data_[offset]);
    }
    
    // Read array of values
    template<typename T>
    util::Expected<std::span<const T>> read_array(size_t offset, size_t count) const {
        size_t total_size = count * sizeof(T);
        if (!is_valid_range(offset, total_size)) {
            return util::make_expected_error<std::span<const T>>(
                util::ErrorCode::OUT_OF_BOUNDS_READ,
                "Array read out of bounds");
        }
        return std::span<const T>(
            reinterpret_cast<const T*>(&data_[offset]), count);
    }
    
    // Read string at offset (null-terminated)
    util::Expected<std::string> read_string(size_t offset) const;
    
    // Read string at offset with maximum length
    util::Expected<std::string> read_string(size_t offset, size_t max_length) const;
    
    // Get raw data span
    std::span<const uint8_t> data() const { return data_; }
    
    // Get subspan of data
    util::Expected<std::span<const uint8_t>> subspan(size_t offset, size_t size) const;

private:
    explicit Reader(std::vector<uint8_t> data) : data_(std::move(data)) {}
    
    std::vector<uint8_t> data_;
};

} // namespace elf 