#pragma once

#include <cstdint>
#include <cstring>

namespace util {

// Endianness conversion utilities
template<typename T>
T swap_endian(T value) {
    union {
        T value;
        uint8_t bytes[sizeof(T)];
    } src, dst;
    
    src.value = value;
    for (size_t i = 0; i < sizeof(T); ++i) {
        dst.bytes[i] = src.bytes[sizeof(T) - 1 - i];
    }
    return dst.value;
}

// Byte order detection
inline bool is_little_endian() {
    uint16_t test = 0x0102;
    return *reinterpret_cast<uint8_t*>(&test) == 0x02;
}

// Conditional endian swap
template<typename T>
T conditional_swap(T value, bool swap) {
    return swap ? swap_endian(value) : value;
}

} // namespace util 