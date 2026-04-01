#include "gtest/gtest.h"
#include "typesdefine.hpp"
#include "zipUtility.hpp"

namespace {

using bosch::bsw::swupdate::zip::DecompressHandler;

TEST(DecompressHandlerTest, DecompressReturnsFalseForEmptyPath)
{
    DecompressHandler handler("", "/tmp/out");

    EXPECT_FALSE(handler.decompress());
    EXPECT_FALSE(handler.isOK());
    EXPECT_EQ(handler.getInfo(), "input file path is empty");
}

TEST(DecompressHandlerTest, DecompressReturnsFalseForNonExistentFile)
{
    DecompressHandler handler("/tmp/no_such_file_12345.zip", "/tmp/out");

    EXPECT_FALSE(handler.decompress());
    EXPECT_FALSE(handler.isOK());
    EXPECT_EQ(handler.getInfo(), "input file not exist or cannot be opened");
}

TEST(DecompressHandlerTest, DecompressSingleFileReturnsFalseForEmptyPath)
{
    DecompressHandler handler("", "/tmp/out");

    EXPECT_FALSE(handler.decompress("entry.bin"));
    EXPECT_FALSE(handler.isOK());
    EXPECT_EQ(handler.getInfo(), "input file path is empty");
}

TEST(DecompressHandlerTest, DecompressSingleFileReturnsFalseForNonExistentFile)
{
    DecompressHandler handler("/tmp/no_such_file_12345.zip", "/tmp/out");

    EXPECT_FALSE(handler.decompress("entry.bin"));
    EXPECT_FALSE(handler.isOK());
    EXPECT_EQ(handler.getInfo(), "input file not exist or cannot be opened");
}

}  // namespace
