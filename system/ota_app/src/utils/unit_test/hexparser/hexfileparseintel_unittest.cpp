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

TEST(HexFileParserIntelTest, GetDataRecordReturnsData)
{
    const std::string hex =
        ":020000040800F2\n"
        ":0400000041424344F8\n"
        ":00000001FF\n";

    FileLoader loader;
    HexFileParser_Intel parser(&loader);
    parser.ParseData(hex.c_str(), static_cast<uint32_t>(hex.size()));

    uint8_t size = 0;
    uint8_t* data = parser.GetDataRecord(&size);

    EXPECT_NE(data, nullptr);
    EXPECT_EQ(size, 4U);
}

TEST(HexFileParserIntelTest, GetDataRecordWithBufferCopiesData)
{
    const std::string hex =
        ":020000040800F2\n"
        ":0400000041424344F8\n"
        ":00000001FF\n";

    FileLoader loader;
    HexFileParser_Intel parser(&loader);
    parser.ParseData(hex.c_str(), static_cast<uint32_t>(hex.size()));

    uint8_t buffer[16] = {0};
    uint32_t copied = parser.GetDataRecord(buffer, 4);

    EXPECT_EQ(copied, 4U);
    EXPECT_EQ(buffer[0], 0x41);
    EXPECT_EQ(buffer[1], 0x42);
    EXPECT_EQ(buffer[2], 0x43);
    EXPECT_EQ(buffer[3], 0x44);
}

TEST(HexFileParserIntelTest, GetDataRecordWithLargeBufferHandlesPartialData)
{
    const std::string hex =
        ":020000040800F2\n"
        ":0400000041424344F8\n"
        ":00000001FF\n";

    FileLoader loader;
    HexFileParser_Intel parser(&loader);
    parser.ParseData(hex.c_str(), static_cast<uint32_t>(hex.size()));

    uint8_t buffer[64] = {0};
    uint32_t copied = parser.GetDataRecord(buffer, 64);

    EXPECT_EQ(copied, 4U);
}

TEST(HexFileParserIntelTest, GetDataRecordWithSmallBufferSplitsData)
{
    const std::string hex =
        ":020000040800F2\n"
        ":0400000041424344F8\n"
        ":00000001FF\n";

    FileLoader loader;
    HexFileParser_Intel parser(&loader);
    parser.ParseData(hex.c_str(), static_cast<uint32_t>(hex.size()));

    uint8_t buffer1[2] = {0};
    uint32_t copied1 = parser.GetDataRecord(buffer1, 2);
    EXPECT_EQ(copied1, 2U);

    uint8_t buffer2[2] = {0};
    uint32_t copied2 = parser.GetDataRecord(buffer2, 2);
    EXPECT_EQ(copied2, 2U);
}

TEST(HexFileParserIntelTest, GetDataRecordWithSmallBufferFromInternalBuffer)
{
    const std::string hex =
        ":020000040800F2\n"
        ":0800000041424344454647485C\n"
        ":00000001FF\n";

    FileLoader loader;
    HexFileParser_Intel parser(&loader);
    parser.ParseData(hex.c_str(), static_cast<uint32_t>(hex.size()));

    uint8_t buffer1[3] = {0};
    uint32_t copied1 = parser.GetDataRecord(buffer1, 3);
    EXPECT_EQ(copied1, 3U);

    uint8_t buffer2[1] = {0};
    uint32_t copied2 = parser.GetDataRecord(buffer2, 1);
    EXPECT_EQ(copied2, 1U);
}
