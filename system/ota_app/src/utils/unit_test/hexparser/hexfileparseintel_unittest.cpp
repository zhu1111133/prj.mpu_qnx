#include "gtest/gtest.h"
#include "hexfileparseintel.hpp"

using namespace bosch::bsw::swupdate::hexparse;

TEST(HexFileParserIntelTest, ParseDataExtractsAddressAndVolume)
{
    const std::string hex =
        ":020000040800F2\n"
        ":0400000041424344F8\n"
        ":00000001FF\n";

    FileLoader loader;
    HexFileParser_Intel parser(&loader);

    parser.ParseData(hex.c_str(), static_cast<uint32_t>(hex.size()));

    EXPECT_EQ(parser.GetAddress(), 0x08000000U);
    EXPECT_EQ(parser.GetVolume(), 4U);
}

TEST(HexFileParserIntelTest, ParseDataWithNullLoaderDoesNotCrash)
{
    HexFileParser_Intel parser(static_cast<FileLoader*>(nullptr));

    EXPECT_EQ(parser.GetAddress(), 0U);
    EXPECT_EQ(parser.GetVolume(), 0U);
}
