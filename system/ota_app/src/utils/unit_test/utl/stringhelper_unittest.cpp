#include <algorithm>

#include "gtest/gtest.h"
#include "stringhelper.hpp"

namespace {

using bosch::bsw::swupdate::utl::Array16;
using bosch::bsw::swupdate::utl::array2HexStr;
using bosch::bsw::swupdate::utl::hexStr2Array;
using bosch::bsw::swupdate::utl::replaceStr;
using bosch::bsw::swupdate::utl::stringSplit;

TEST(StringHelperTest, StringSplitSplitsAndSkipsEmptySegments)
{
    const auto result = stringSplit("aa::bb:cc", ":");

    ASSERT_EQ(result.size(), 3u);
    EXPECT_EQ(result[0], "aa");
    EXPECT_EQ(result[1], "bb");
    EXPECT_EQ(result[2], "cc");
}

TEST(StringHelperTest, ReplaceStrReplacesFirstOccurrence)
{
    std::string path = "$Root/data/map/demo.bin";
    replaceStr(path, "$Root", "/home");

    EXPECT_EQ(path, "/home/data/map/demo.bin");
}

TEST(StringHelperTest, HexStr2ArrayRejectsInvalidInput)
{
    Array16 out{};

    EXPECT_FALSE(hexStr2Array(out, "123"));
    EXPECT_FALSE(hexStr2Array(out, "GG"));
}

TEST(StringHelperTest, HexStr2ArrayAndArray2HexStrRoundTrip)
{
    Array16 array{};
    const std::string hex = "00112233445566778899AABBCCDDEEFF";
    std::string encoded;

    ASSERT_TRUE(hexStr2Array(array, hex));
    ASSERT_TRUE(array2HexStr(encoded, array));

    std::transform(encoded.begin(), encoded.end(), encoded.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    EXPECT_EQ(encoded, hex);
}

}  // namespace