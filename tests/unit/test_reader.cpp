#include <gtest/gtest.h>
#include "elf/reader.hpp"
#include "util/error.hpp"

class ReaderTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create test data
        test_data_ = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
    }
    
    std::vector<uint8_t> test_data_;
};

TEST_F(ReaderTest, FromBuffer) {
    auto reader_result = elf::Reader::from_buffer(test_data_);
    ASSERT_TRUE(reader_result);
    
    auto reader = reader_result.value();
    EXPECT_EQ(reader.size(), test_data_.size());
}

TEST_F(ReaderTest, ReadUint32) {
    auto reader_result = elf::Reader::from_buffer(test_data_);
    ASSERT_TRUE(reader_result);
    
    auto reader = reader_result.value();
    auto value = reader.read<uint32_t>(0);
    ASSERT_TRUE(value);
    EXPECT_EQ(value.value(), 0x04030201); // Little endian
}

TEST_F(ReaderTest, ReadString) {
    std::vector<uint8_t> string_data = {'H', 'e', 'l', 'l', 'o', '\0', 'W', 'o', 'r', 'l', 'd'};
    auto reader_result = elf::Reader::from_buffer(string_data);
    ASSERT_TRUE(reader_result);
    
    auto reader = reader_result.value();
    auto str = reader.read_string(0);
    ASSERT_TRUE(str);
    EXPECT_EQ(str.value(), "Hello");
}

TEST_F(ReaderTest, OutOfBoundsRead) {
    auto reader_result = elf::Reader::from_buffer(test_data_);
    ASSERT_TRUE(reader_result);
    
    auto reader = reader_result.value();
    auto value = reader.read<uint32_t>(10); // Beyond data size
    EXPECT_FALSE(value);
    EXPECT_EQ(value.error().code, util::ErrorCode::OUT_OF_BOUNDS_READ);
}

TEST_F(ReaderTest, ValidRangeCheck) {
    auto reader_result = elf::Reader::from_buffer(test_data_);
    ASSERT_TRUE(reader_result);
    
    auto reader = reader_result.value();
    EXPECT_TRUE(reader.is_valid_range(0, 4));
    EXPECT_FALSE(reader.is_valid_range(5, 4)); // Would read beyond end
    EXPECT_FALSE(reader.is_valid_range(10, 1)); // Offset beyond end
} 