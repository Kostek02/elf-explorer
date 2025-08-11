#pragma once

#include <string>
#include <variant>
#include <system_error>
#include <iostream>

namespace util {

// Error codes for ELF parsing
enum class ErrorCode {
    FILE_NOT_FOUND,
    FILE_READ_ERROR,
    INVALID_ELF_MAGIC,
    INVALID_ELF_CLASS,
    UNSUPPORTED_ELF_CLASS,
    UNSUPPORTED_ELF_DATA,
    INVALID_ELF_VERSION,
    INVALID_ELF_TYPE,
    INVALID_ELF_MACHINE,
    INVALID_HEADER_SIZE,
    INVALID_SECTION_HEADER,
    INVALID_PROGRAM_HEADER,
    INVALID_SYMBOL_TABLE,
    INVALID_STRING_TABLE,
    OUT_OF_BOUNDS_READ,
    INVALID_SECTION_NAME,
    INVALID_SECTION_TYPE,
    INVALID_PROGRAM_TYPE,
    INVALID_SYMBOL_BINDING,
    INVALID_SYMBOL_TYPE,
    STRING_NOT_FOUND,
    SECTION_NOT_FOUND,
    SYMBOL_NOT_FOUND,
    INVALID_OFFSET,
    INVALID_SIZE,
    INVALID_ALIGNMENT,
    INVALID_ARGUMENTS,
    UNSUPPORTED_FEATURE
};

// Error message mapping
inline std::string error_message(ErrorCode code) {
    switch (code) {
        case ErrorCode::FILE_NOT_FOUND:
            return "File not found";
        case ErrorCode::FILE_READ_ERROR:
            return "Failed to read file";
        case ErrorCode::INVALID_ELF_MAGIC:
            return "Invalid ELF magic number";
        case ErrorCode::INVALID_ELF_CLASS:
            return "Invalid ELF class";
        case ErrorCode::UNSUPPORTED_ELF_CLASS:
            return "Unsupported ELF class (32/64 bit)";
        case ErrorCode::UNSUPPORTED_ELF_DATA:
            return "Unsupported ELF data encoding (endianness)";
        case ErrorCode::INVALID_ELF_VERSION:
            return "Invalid ELF version";
        case ErrorCode::INVALID_ELF_TYPE:
            return "Invalid ELF type";
        case ErrorCode::INVALID_ELF_MACHINE:
            return "Invalid ELF machine type";
        case ErrorCode::INVALID_HEADER_SIZE:
            return "Invalid ELF header size";
        case ErrorCode::INVALID_SECTION_HEADER:
            return "Invalid section header";
        case ErrorCode::INVALID_PROGRAM_HEADER:
            return "Invalid program header";
        case ErrorCode::INVALID_SYMBOL_TABLE:
            return "Invalid symbol table";
        case ErrorCode::INVALID_STRING_TABLE:
            return "Invalid string table";
        case ErrorCode::OUT_OF_BOUNDS_READ:
            return "Attempted to read beyond file bounds";
        case ErrorCode::INVALID_SECTION_NAME:
            return "Invalid section name";
        case ErrorCode::INVALID_SECTION_TYPE:
            return "Invalid section type";
        case ErrorCode::INVALID_PROGRAM_TYPE:
            return "Invalid program header type";
        case ErrorCode::INVALID_SYMBOL_BINDING:
            return "Invalid symbol binding";
        case ErrorCode::INVALID_SYMBOL_TYPE:
            return "Invalid symbol type";
        case ErrorCode::STRING_NOT_FOUND:
            return "String not found in string table";
        case ErrorCode::SECTION_NOT_FOUND:
            return "Section not found";
        case ErrorCode::SYMBOL_NOT_FOUND:
            return "Symbol not found";
        case ErrorCode::INVALID_OFFSET:
            return "Invalid offset";
        case ErrorCode::INVALID_SIZE:
            return "Invalid size";
        case ErrorCode::INVALID_ALIGNMENT:
            return "Invalid alignment";
        case ErrorCode::INVALID_ARGUMENTS:
            return "Invalid arguments";
        case ErrorCode::UNSUPPORTED_FEATURE:
            return "Unsupported feature";
        default:
            return "Unknown error";
    }
}

// Error structure
struct Error {
    ErrorCode code;
    std::string message;
    std::string context;

    Error(ErrorCode code, std::string context = "")
        : code(code), message(error_message(code)), context(std::move(context)) {}

    Error(ErrorCode code, std::string message, std::string context)
        : code(code), message(std::move(message)), context(std::move(context)) {}

    std::string to_string() const {
        if (context.empty()) {
            return message;
        }
        return message + " (" + context + ")";
    }
};

// Stream operator for Error
inline std::ostream& operator<<(std::ostream& os, const Error& error) {
    return os << error.to_string();
}

// Expected<T> implementation for error handling
template<typename T>
class Expected {
    std::variant<T, Error> data_;

public:
    Expected(const T& value) : data_(value) {}
    Expected(T&& value) : data_(std::move(value)) {}
    Expected(const Error& error) : data_(error) {}
    Expected(Error&& error) : data_(std::move(error)) {}

    bool has_value() const { return std::holds_alternative<T>(data_); }
    bool has_error() const { return std::holds_alternative<Error>(data_); }

    const T& value() const { return std::get<T>(data_); }
    T& value() { return std::get<T>(data_); }

    const Error& error() const { return std::get<Error>(data_); }
    Error& error() { return std::get<Error>(data_); }

    const T* operator->() const { return &std::get<T>(data_); }
    T* operator->() { return &std::get<T>(data_); }

    const T& operator*() const { return std::get<T>(data_); }
    T& operator*() { return std::get<T>(data_); }

    // Conversion operators for bool checks
    explicit operator bool() const { return has_value(); }
};

// Helper functions for creating errors
inline Error make_error(ErrorCode code, std::string context = "") {
    return Error(code, std::move(context));
}

inline Error make_error(ErrorCode code, std::string message, std::string context) {
    return Error(code, std::move(message), std::move(context));
}

// Helper for Expected<T> creation
template<typename T>
Expected<T> make_expected(const T& value) {
    return Expected<T>(value);
}

template<typename T>
Expected<T> make_expected(T&& value) {
    return Expected<T>(std::move(value));
}

template<typename T>
Expected<T> make_expected_error(ErrorCode code, std::string context = "") {
    return Expected<T>(make_error(code, std::move(context)));
}

template<typename T>
Expected<T> make_expected_error(ErrorCode code, std::string message, std::string context) {
    return Expected<T>(make_error(code, std::move(message), std::move(context)));
}

} // namespace util 