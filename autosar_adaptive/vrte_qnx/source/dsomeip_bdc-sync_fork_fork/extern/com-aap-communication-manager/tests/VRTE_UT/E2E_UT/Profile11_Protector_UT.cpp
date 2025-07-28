//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Common.hpp"

// Unit under Test
#define protected public
#include "Profile11_Protector.cpp"
#undef protected

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile11
{
namespace testing
{
/// @defgroup E2E_UT_Profile11_Protector_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile11_Protector_UT
///     :id: TS_UT_E2E_Profile11_Protector
///     :status: accepted
///     :tests: PRS_E2E_EXT_00323_00001, PRS_E2E_00503, PRS_E2E_00504, PRS_E2E_00505, PRS_E2E_00506,
///             PRS_E2E_00509, PRS_E2E_00510, PRS_E2E_00511, PRS_E2E_00512,
///             PRS_E2E_00513, PRS_E2E_EXT_00514_00001, PRS_E2E_EXT_00515_00001,
///             PRS_E2E_EXT_00661_00001, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing protector functionality of E2E Profile11.
///
///     **Test Design**
///
///         Check the protector function of E2E Profile11.
///
///         .. doxygengroup:: E2E_UT_Profile11_Protector_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class Profile11_Protector_UT : public ::testing::Test
{
public:
    Profile11_Protector_UT()
    {
        protector       = std::make_unique<Protector>(cfgValid);
        protectorNibble = std::make_unique<Protector>(cfgValidNibble);
    }

    std::unique_ptr<Protector> protector{nullptr};
    std::unique_ptr<Protector> protectorNibble{nullptr};
};

/// @addtogroup E2E_UT_Profile11_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check E2E Protector function with correct header length**
///
/// **Test Steps**
///  1. Call getE2EHeaderLength.
///
/// **Expected Result**
///  E2E Protector function shall have headers' sizes equal to its correct value.
///
/// @endverbatim
TEST_F(Profile11_Protector_UT, CorrectHeaderLengthDataIdBoth)
{
    const std::size_t expectedHeaderLength = 2;
    std::size_t protectorHeaderLength      = protector->getE2EHeaderLength();
    EXPECT_EQ(protectorHeaderLength, expectedHeaderLength);
}

/// @addtogroup E2E_UT_Profile11_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check E2E Protector function with null buffer**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  protect returns the correct error depending on the input.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00323_00001]}
// @ID{[PRS_E2E_00509]}
// @ID{[PRS_E2E_00510]}
TEST_F(Profile11_Protector_UT, ProtectVerifyInputs)
{
    std::size_t dummyLen = 0x40;

    EXPECT_EQ(protector->protect(nullptr, 0, nullptr, 0), ProtectStatus::kNullBuffer);

    EXPECT_EQ(protector->protect(nullptr, dummyLen, nullptr, 0), ProtectStatus::kNullBuffer);

    std::uint8_t buf[10];
    EXPECT_EQ(protector->protect(buf, 0, nullptr, 0), ProtectStatus::kIncorrectLength);

    EXPECT_EQ(protector->protect(buf, cfgValid.dataLength / 8 - 1, nullptr, 0), ProtectStatus::kIncorrectLength);

    EXPECT_EQ(protector->protect(buf, cfgValid.dataLength / 8 + 1, nullptr, 0), ProtectStatus::kIncorrectLength);

    EXPECT_EQ(protector->protect(buf, cfgValid.dataLength / 8, nullptr, 0), ProtectStatus::kOk);
}

/// @addtogroup E2E_UT_Profile11_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check E2E Protector function with max length of data (multiple of 8 and DATAID_BOTH{0U})**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector function verifies the input data and its length and returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00503]}
// @ID{[PRS_E2E_00505]}
// @ID{[PRS_E2E_00509]}
// @ID{[PRS_E2E_00510]}
// @ID{[PRS_E2E_00512]}
// @ID{[PRS_E2E_EXT_00514_00001]}
// @ID{[PRS_E2E_EXT_00661_00001]}
TEST_F(Profile11_Protector_UT, ProtectMaxDataLengthMultipleOf8_DataIdBoth)
{
    std::vector<uint8_t> buf{0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3', 0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3',
                             0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3', 0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3'};
    std::vector<uint8_t> expected_output = {0xBC, 0x00, 0x00, 0x00, 0x00, '1',  '2',  '3',  0x00, 0x00, 0x00,
                                            0x00, 0x00, '1',  '2',  '3',  0x00, 0x00, 0x00, 0x00, 0x00, '1',
                                            '2',  '3',  0x00, 0x00, 0x00, 0x00, 0x00, '1',  '2',  '3'};
    protector->mConfig.dataLength        = 32U;

    EXPECT_EQ(protector->protect(buf.data(), buf.size(), nullptr, 0), ProtectStatus::kOk);
    for (unsigned int i = 0; i < expected_output.size(); i++)
    {
        EXPECT_EQ(buf[i], expected_output[i]);
    }
}

/// @addtogroup E2E_UT_Profile11_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check E2E Protector function with max length of data (multiple of 8 and DATAID_NIBBLE{3U})**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector function verifies the input data and its length and returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00503]}
// @ID{[PRS_E2E_00506]}
// @ID{[PRS_E2E_00509]}
// @ID{[PRS_E2E_00510]}
// @ID{[PRS_E2E_00511]}
// @ID{[PRS_E2E_00512]}
// @ID{[PRS_E2E_EXT_00514_00001]}
// @ID{[PRS_E2E_EXT_00661_00001]}
TEST_F(Profile11_Protector_UT, ProtectMaxDataLengthMultipleOf8_DataIdNibble)
{
    std::vector<uint8_t> buf{0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3', 0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3',
                             0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3', 0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3'};
    std::vector<uint8_t> expected_output = {0x13, 0x10, 0x00, 0x00, 0x00, '1',  '2',  '3',  0x00, 0x00, 0x00,
                                            0x00, 0x00, '1',  '2',  '3',  0x00, 0x00, 0x00, 0x00, 0x00, '1',
                                            '2',  '3',  0x00, 0x00, 0x00, 0x00, 0x00, '1',  '2',  '3'};
    protectorNibble->mConfig.dataLength  = 32U;

    EXPECT_EQ(protectorNibble->protect(buf.data(), buf.size(), nullptr, 0), ProtectStatus::kOk);
    for (unsigned int i = 0; i < expected_output.size(); i++)
    {
        EXPECT_EQ(buf[i], expected_output[i]);
    }
}

/// @addtogroup E2E_UT_Profile11_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protect verify counter overflow**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  After <N> E2E Protect's, the counter should have correct value taking into account the overflow.
///
/// @endverbatim
// @ID{[PRS_E2E_00503]}
// @ID{[PRS_E2E_00504]}
// @ID{[PRS_E2E_00505]}
// @ID{[PRS_E2E_00509]}
// @ID{[PRS_E2E_00510]}
// @ID{[PRS_E2E_00512]}
// @ID{[PRS_E2E_EXT_00514_00001]}
// @ID{[PRS_E2E_EXT_00515_00001]}
// @ID{[PRS_E2E_EXT_00661_00001]}
TEST_F(Profile11_Protector_UT, ProtectVerifyCounterOverflow)
{
    std::vector<uint8_t> input(2);
    protector->mConfig.dataLength = 5U;

    std::string payload{"inp"};
    for (uint32_t i = 0; i < payload.size(); ++i)
    {
        input.push_back(payload[i]);
    }

    uint8_t crc     = 0xCAU;
    uint8_t counter = 4;

    std::vector<uint8_t> expected = input;
    expected[0]                   = crc;
    expected[1]                   = (expected[1] & 0xF0U) | (counter);

    for (uint32_t i = 0; i < 20; i++)
    {
        EXPECT_EQ(protector->protect(input.data(), input.size(), nullptr, 0), ProtectStatus::kOk);
    }

    for (uint32_t i = 0; i < input.size(); ++i)
    {
        EXPECT_EQ(input[i], expected[i]) << "byte: " << i;
    }
}

/// @addtogroup E2E_UT_Profile11_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function with DATAID_BOTH performs the protect with offset**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protect returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00503]}
// @ID{[PRS_E2E_00505]}
// @ID{[PRS_E2E_00509]}
// @ID{[PRS_E2E_00510]}
// @ID{[PRS_E2E_00512]}
// @ID{[PRS_E2E_EXT_00514_00001]}
// @ID{[PRS_E2E_EXT_00661_00001]}
TEST_F(Profile11_Protector_UT, TestSetOffsetBoth)
{
    std::vector<uint8_t> buf{'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0, 0, 'd', 'u', 'm', 'm', 'y'};
    std::vector<uint8_t> expected_output = {'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0x5F, 0, 'd', 'u', 'm', 'm', 'y'};
    protector->mConfig.dataLength        = 15U;
    protector->setOffset(8);

    EXPECT_EQ(protector->protect(buf.data(), buf.size(), nullptr, 0), ProtectStatus::kOk);
    for (unsigned int i = 0; i < expected_output.size(); i++)
    {
        EXPECT_EQ(buf[i], expected_output[i]);
    }
}

/// @addtogroup E2E_UT_Profile11_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function with DATAID_NIBBLE performs the protect with offset**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protect returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00503]}
// @ID{[PRS_E2E_00506]}
// @ID{[PRS_E2E_00509]}
// @ID{[PRS_E2E_00510]}
// @ID{[PRS_E2E_00511]}
// @ID{[PRS_E2E_00512]}
// @ID{[PRS_E2E_EXT_00514_00001]}
// @ID{[PRS_E2E_EXT_00661_00001]}
TEST_F(Profile11_Protector_UT, TestSetOffsetNibble)
{
    std::vector<uint8_t> buf{'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0, 0, 'd', 'u', 'm', 'm', 'y'};
    std::vector<uint8_t> expected_output = {'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0x70, 0x10, 'd', 'u', 'm', 'm', 'y'};
    protectorNibble->mConfig.dataLength  = 15U;
    protectorNibble->setOffset(8);

    EXPECT_EQ(protectorNibble->protect(buf.data(), buf.size(), nullptr, 0), ProtectStatus::kOk);
    for (unsigned int i = 0; i < expected_output.size(); i++)
    {
        EXPECT_EQ(buf[i], expected_output[i]);
    }
}

/// @addtogroup E2E_UT_Profile11_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check E2E Protector function for method communication**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector returns kError.
///
/// @endverbatim
TEST_F(Profile11_Protector_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer = {0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3'};
    uint32_t counter{0};
    uint32_t sourceId{0};

    EXPECT_EQ(protector->protect(MessageType::kRequest, MessageResult::kOk, counter, buffer.data(), buffer.size()),
              ProtectStatus::kError);
    EXPECT_EQ(protector
                  ->protect(MessageType::kRequest, MessageResult::kOk, sourceId, counter, buffer.data(), buffer.size()),
              ProtectStatus::kError);
}

} // namespace testing
} // namespace profile11
} // namespace e2e
} // namespace com
