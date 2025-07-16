/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#include "Crc.cpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace testing
{
///
/// @defgroup CRC_UT_tests CRC E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Crc_UT
///     :id: TS_UT_E2E_Crc
///     :status: accepted
///     :tests: PRS_E2E_EXT_00099, PRS_E2E_EXT_00100, PRS_E2E_EXT_00101, SC_COM_E2E
///
///         **Test Design**
///
///            Testing CRC calculation.
///
///         .. doxygengroup:: E2E_CRC_UT_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup E2E_CRC_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Compare crc8 result and CRC result described in SWS_Crc_00052.
///
/// **Test Steps:**
///
///  In seven cases, calculate CRC with crc8, and compare the result and CRC result described in SWS_Crc_00052.
///
/// **Expected Result:**
///
///  Match results for crc8 and SWS_Crc_00052.
///
/// @endverbatim
TEST(Crc_UT, CheckValidityCrc8)
{
    std::vector<uint8_t> buffer_1 = {0x00, 0x00, 0x00, 0x00};
    uint8_t expected_output       = 0x59;
    uint8_t crcResult             = crc::crc8(&buffer_1[0], static_cast<uint32_t>(buffer_1.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_2 = {0xF2, 0x01, 0x83};
    expected_output               = 0x37;
    crcResult                     = crc::crc8(&buffer_2[0], static_cast<uint32_t>(buffer_2.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_3 = {0x0F, 0xAA, 0x00, 0x55};
    expected_output               = 0x79;
    crcResult                     = crc::crc8(&buffer_3[0], static_cast<uint32_t>(buffer_3.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_4 = {0x00, 0xFF, 0x55, 0x11};
    expected_output               = 0xB8;
    crcResult                     = crc::crc8(&buffer_4[0], static_cast<uint32_t>(buffer_4.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_5 = {0x33, 0x22, 0x55, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    expected_output               = 0xCB;
    crcResult                     = crc::crc8(&buffer_5[0], static_cast<uint32_t>(buffer_5.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_6 = {0x92, 0x6B, 0x55};
    expected_output               = 0x8C;
    crcResult                     = crc::crc8(&buffer_6[0], static_cast<uint32_t>(buffer_6.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_7 = {0xFF, 0xFF, 0xFF, 0xFF};
    expected_output               = 0x74;
    crcResult                     = crc::crc8(&buffer_7[0], static_cast<uint32_t>(buffer_7.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);
}

/// @addtogroup E2E_CRC_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Compare crc16 result and CRC result described in SWS_Crc_00054.
///
/// **Test Steps:**
///
///  In seven cases, calculate CRC with crc16, and compare the result and CRC result described in SWS_Crc_00054.
///
/// **Expected Result:**
///
///  Match results for crc16 and SWS_Crc_00054.
///
/// **Tests Requirements:**
///
///  PRS_E2E_EXT_00099
///
/// @endverbatim
TEST(Crc_UT, CheckValidityCrc16)
{
    std::vector<uint8_t> buffer_1 = {0x00, 0x00, 0x00, 0x00};
    uint16_t expected_output      = 0x84C0;
    uint16_t crcResult            = crc::crc16(&buffer_1[0], static_cast<uint32_t>(buffer_1.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_2 = {0xF2, 0x01, 0x83};
    expected_output               = 0xD374;
    crcResult                     = crc::crc16(&buffer_2[0], static_cast<uint32_t>(buffer_2.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_3 = {0x0F, 0xAA, 0x00, 0x55};
    expected_output               = 0x2023;
    crcResult                     = crc::crc16(&buffer_3[0], static_cast<uint32_t>(buffer_3.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_4 = {0x00, 0xFF, 0x55, 0x11};
    expected_output               = 0xB8F9;
    crcResult                     = crc::crc16(&buffer_4[0], static_cast<uint32_t>(buffer_4.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_5 = {0x33, 0x22, 0x55, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    expected_output               = 0xF53F;
    crcResult                     = crc::crc16(&buffer_5[0], static_cast<uint32_t>(buffer_5.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_6 = {0x92, 0x6B, 0x55};
    expected_output               = 0x0745;
    crcResult                     = crc::crc16(&buffer_6[0], static_cast<uint32_t>(buffer_6.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_7 = {0xFF, 0xFF, 0xFF, 0xFF};
    expected_output               = 0x1D0F;
    crcResult                     = crc::crc16(&buffer_7[0], static_cast<uint32_t>(buffer_7.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);
}

/// @addtogroup E2E_CRC_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Compare crc32 result and CRC result described in SWS_Crc_00057.
///
/// **Test Steps:**
///
///  In seven cases, calculate CRC with crc32, and compare the result and CRC result described in SWS_Crc_00057.
///
/// **Expected Result:**
///
///  Match results for crc32 and SWS_Crc_00057.
///
/// **Tests Requirements:**
///
///  PRS_E2E_EXT_00100
///
/// @endverbatim
TEST(Crc_UT, CheckValidityCrc32)
{
    std::vector<uint8_t> buffer_1 = {0x00, 0x00, 0x00, 0x00};
    uint32_t expected_output      = 0x6FB32240;
    uint32_t crcResult            = crc::crc32(&buffer_1[0], static_cast<uint32_t>(buffer_1.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_2 = {0xF2, 0x01, 0x83};
    expected_output               = 0x4F721A25;
    crcResult                     = crc::crc32(&buffer_2[0], static_cast<uint32_t>(buffer_2.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_3 = {0x0F, 0xAA, 0x00, 0x55};
    expected_output               = 0x20662DF8;
    crcResult                     = crc::crc32(&buffer_3[0], static_cast<uint32_t>(buffer_3.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_4 = {0x00, 0xFF, 0x55, 0x11};
    expected_output               = 0x9BD7996E;
    crcResult                     = crc::crc32(&buffer_4[0], static_cast<uint32_t>(buffer_4.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_5 = {0x33, 0x22, 0x55, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    expected_output               = 0xA65A343D;
    crcResult                     = crc::crc32(&buffer_5[0], static_cast<uint32_t>(buffer_5.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_6 = {0x92, 0x6B, 0x55};
    expected_output               = 0xEE688A78;
    crcResult                     = crc::crc32(&buffer_6[0], static_cast<uint32_t>(buffer_6.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_7 = {0xFF, 0xFF, 0xFF, 0xFF};
    expected_output               = 0xFFFFFFFF;
    crcResult                     = crc::crc32(&buffer_7[0], static_cast<uint32_t>(buffer_7.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);
}

/// @addtogroup E2E_CRC_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Compare crc64 result and CRC result described in SWS_Crc_00063.
///
/// **Test Steps:**
///
///  In seven cases, calculate CRC with crc64, and compare the result and CRC result described in SWS_Crc_00063.
///
/// **Expected Result:**
///
///  Match results for crc64 and SWS_Crc_00063.
///
/// **Tests Requirements:**
///
///  PRS_E2E_EXT_00101
///
/// @endverbatim
TEST(Crc_UT, CheckValidityCrc64)
{
    std::vector<uint8_t> buffer_1 = {0x00, 0x00, 0x00, 0x00};
    uint64_t expected_output      = 0xF4A586351E1B9F4B;
    uint64_t crcResult            = crc::crc64(&buffer_1[0], static_cast<uint32_t>(buffer_1.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_2 = {0xF2, 0x01, 0x83};
    expected_output               = 0x319C27668164F1C6;
    crcResult                     = crc::crc64(&buffer_2[0], static_cast<uint32_t>(buffer_2.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_3 = {0x0F, 0xAA, 0x00, 0x55};
    expected_output               = 0x54C5D0F7667C1575;
    crcResult                     = crc::crc64(&buffer_3[0], static_cast<uint32_t>(buffer_3.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_4 = {0x00, 0xFF, 0x55, 0x11};
    expected_output               = 0xA63822BE7E0704E6;
    crcResult                     = crc::crc64(&buffer_4[0], static_cast<uint32_t>(buffer_4.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_5 = {0x33, 0x22, 0x55, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    expected_output               = 0x701ECEB219A8E5D5;
    crcResult                     = crc::crc64(&buffer_5[0], static_cast<uint32_t>(buffer_5.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_6 = {0x92, 0x6B, 0x55};
    expected_output               = 0x5FAA96A9B59F3E4E;
    crcResult                     = crc::crc64(&buffer_6[0], static_cast<uint32_t>(buffer_6.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);

    std::vector<uint8_t> buffer_7 = {0xFF, 0xFF, 0xFF, 0xFF};
    expected_output               = 0xFFFFFFFF00000000;
    crcResult                     = crc::crc64(&buffer_7[0], static_cast<uint32_t>(buffer_7.size()), 0, true);
    EXPECT_EQ(crcResult, expected_output);
}

} // namespace testing
} // namespace e2e
} // namespace com
