#include <gtest/gtest.h>
#include "elf/header.hpp"
#include "elf/parser.hpp"
#include "util/error.hpp"

class ParserTest : public ::testing::Test {
 protected:
  void SetUp() override {
    // Create minimal valid ELF64 header
    std::vector<uint8_t> elf_data = {// ELF magic
                                     0x7f, 'E', 'L', 'F',
                                     // Class (64-bit)
                                     0x02,
                                     // Data (little endian)
                                     0x01,
                                     // Version
                                     0x01,
                                     // OS/ABI
                                     0x00,
                                     // ABI version
                                     0x00,
                                     // Padding
                                     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                     // Type (executable)
                                     0x02, 0x00,
                                     // Machine (x86-64)
                                     0x3e, 0x00,
                                     // Version
                                     0x01, 0x00, 0x00, 0x00,
                                     // Entry point
                                     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                     // Program header offset
                                     0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                     // Section header offset
                                     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                     // Flags
                                     0x00, 0x00, 0x00, 0x00,
                                     // ELF header size
                                     0x40, 0x00,
                                     // Program header entry size
                                     0x38, 0x00,
                                     // Program header count
                                     0x01, 0x00,
                                     // Section header entry size
                                     0x40, 0x00,
                                     // Section header count
                                     0x01, 0x00,
                                     // Section name string table index
                                     0x00, 0x00};

    test_data_ = std::move(elf_data);
  }

  std::vector<uint8_t> test_data_;
};

TEST_F(ParserTest, FromBuffer) {
  auto parser_result = elf::Parser::from_buffer(test_data_);
  ASSERT_TRUE(parser_result);

  auto parser = std::move(parser_result.value());
  EXPECT_TRUE(parser.is_64bit());
  EXPECT_TRUE(parser.is_little_endian());
}

TEST_F(ParserTest, GetHeader) {
  auto parser_result = elf::Parser::from_buffer(test_data_);
  ASSERT_TRUE(parser_result);

  auto parser = std::move(parser_result.value());
  auto header_result = parser.get_header();
  ASSERT_TRUE(header_result);

  auto header = header_result.value();
  EXPECT_EQ(header.get_class(), elf::Class::ELF64);
  EXPECT_EQ(header.get_data(), elf::Data::LSB);
  EXPECT_EQ(header.get_type(), elf::Type::EXEC);
  EXPECT_EQ(header.get_machine(), elf::Machine::X86_64);
}

TEST_F(ParserTest, UnsupportedFeatures) {
  auto parser_result = elf::Parser::from_buffer(test_data_);
  ASSERT_TRUE(parser_result);

  auto parser = std::move(parser_result.value());

  // Test that unsupported features return appropriate errors
  auto sections = parser.get_sections();
  EXPECT_FALSE(sections);
  EXPECT_EQ(sections.error().code, util::ErrorCode::UNSUPPORTED_FEATURE);

  auto segments = parser.get_segments();
  EXPECT_FALSE(segments);
  EXPECT_EQ(segments.error().code, util::ErrorCode::UNSUPPORTED_FEATURE);

  auto symbols = parser.get_symbols();
  EXPECT_FALSE(symbols);
  EXPECT_EQ(symbols.error().code, util::ErrorCode::UNSUPPORTED_FEATURE);

  auto strings = parser.get_strings(".text");
  EXPECT_FALSE(strings);
  EXPECT_EQ(strings.error().code, util::ErrorCode::UNSUPPORTED_FEATURE);

  auto dump = parser.dump_section(".text");
  EXPECT_FALSE(dump);
  EXPECT_EQ(dump.error().code, util::ErrorCode::UNSUPPORTED_FEATURE);
}