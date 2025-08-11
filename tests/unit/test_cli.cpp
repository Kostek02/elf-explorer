#include <gtest/gtest.h>
#include "cli/args.hpp"
#include "util/error.hpp"

class CLITest : public ::testing::Test {
protected:
    void SetUp() override {
        // Set up test command line arguments
    }
};

TEST_F(CLITest, BasicUsage) {
    const char* argv[] = {"elf-explore", "/bin/ls"};
    int argc = 2;
    
    auto args_result = cli::parse_args(argc, const_cast<char**>(argv));
    ASSERT_TRUE(args_result);
    
    auto args = args_result.value();
    EXPECT_EQ(args.input_file, "/bin/ls");
    EXPECT_TRUE(args.show_header); // Default behavior
    EXPECT_FALSE(args.show_sections); // Not default behavior
}

TEST_F(CLITest, HeaderOnly) {
    const char* argv[] = {"elf-explore", "/bin/ls", "--header"};
    int argc = 3;
    
    auto args_result = cli::parse_args(argc, const_cast<char**>(argv));
    ASSERT_TRUE(args_result);
    
    auto args = args_result.value();
    EXPECT_EQ(args.input_file, "/bin/ls");
    EXPECT_TRUE(args.show_header);
    EXPECT_FALSE(args.show_sections); // Not specified
}

TEST_F(CLITest, JSONOutput) {
    const char* argv[] = {"elf-explore", "/bin/ls", "--json"};
    int argc = 3;
    
    auto args_result = cli::parse_args(argc, const_cast<char**>(argv));
    ASSERT_TRUE(args_result);
    
    auto args = args_result.value();
    EXPECT_TRUE(args.json_output);
}

TEST_F(CLITest, NoInputFile) {
    const char* argv[] = {"elf-explore"};
    int argc = 1;
    
    auto args_result = cli::parse_args(argc, const_cast<char**>(argv));
    EXPECT_FALSE(args_result);
    EXPECT_EQ(args_result.error().code, util::ErrorCode::INVALID_ARGUMENTS);
}

TEST_F(CLITest, HelpFlag) {
    const char* argv[] = {"elf-explore", "--help"};
    int argc = 2;
    
    // This should exit, but we can't easily test that in a unit test
    // Just verify it doesn't crash
    EXPECT_NO_THROW({
        cli::parse_args(argc, const_cast<char**>(argv));
    });
} 