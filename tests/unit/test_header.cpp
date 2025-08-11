#include <gtest/gtest.h>
#include <memory>
#include "elf/header.hpp"
#include "elf/reader.hpp"
#include "util/error.hpp"

class HeaderTest : public ::testing::Test {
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

    auto reader_result = elf::Reader::from_buffer(elf_data);
    ASSERT_TRUE(reader_result);
    reader_ = std::make_unique<elf::Reader>(std::move(reader_result.value()));
  }

  std::unique_ptr<elf::Reader> reader_;
};

TEST_F(HeaderTest, ValidELF64Header) {
  auto header_result = elf::Header::from_reader(*reader_);
  ASSERT_TRUE(header_result);

  auto header = header_result.value();
  EXPECT_EQ(header.get_class(), elf::Class::ELF64);
  EXPECT_EQ(header.get_data(), elf::Data::LSB);
  EXPECT_EQ(header.get_version(), elf::Version::CURRENT);
  EXPECT_EQ(header.get_type(), elf::Type::EXEC);
  EXPECT_EQ(header.get_machine(), elf::Machine::X86_64);
  EXPECT_TRUE(header.is_valid());
}

TEST_F(HeaderTest, InvalidMagic) {
  std::vector<uint8_t> invalid_data = {0x00, 0x00, 0x00, 0x00};
  auto reader_result = elf::Reader::from_buffer(invalid_data);
  ASSERT_TRUE(reader_result);

  auto header_result = elf::Header::from_reader(reader_result.value());
  EXPECT_FALSE(header_result);
  EXPECT_EQ(header_result.error().code, util::ErrorCode::INVALID_ELF_MAGIC);
}

TEST_F(HeaderTest, HeaderProperties) {
  auto header_result = elf::Header::from_reader(*reader_);
  ASSERT_TRUE(header_result);

  auto header = header_result.value();
  EXPECT_TRUE(header.is_64bit());
  EXPECT_TRUE(header.is_little_endian());
  EXPECT_FALSE(header.is_big_endian());

  EXPECT_EQ(header.get_type_string(), "EXEC");
  EXPECT_EQ(header.get_machine_string(), "Advanced Micro Devices X86-64");
  EXPECT_EQ(header.get_osabi_string(), "UNIX - System V");
}