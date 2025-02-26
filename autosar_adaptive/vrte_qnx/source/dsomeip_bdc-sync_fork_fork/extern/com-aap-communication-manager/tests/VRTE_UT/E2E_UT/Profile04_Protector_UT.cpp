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
#define private public
#define protected public
#include "Profile04_Protector.cpp"
#undef private
#undef protected

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile04
{
namespace testing
{
/// @defgroup E2E_UT_Profile04_Protector_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile04_Protector_UT
///     :id: TS_UT_E2E_Profile04_Protector
///     :status: accepted
///     :tests: PRS_E2E_EXT_00323_00001, PRS_E2E_00326, PRS_E2E_00329, PRS_E2E_00330, PRS_E2E_00362,
///             PRS_E2E_00363, PRS_E2E_EXT_00364_00001, PRS_E2E_00365, PRS_E2E_00366,
///             PRS_E2E_EXT_00367_00001, PRS_E2E_EXT_00368_00001, PRS_E2E_EXT_00369_00001,
///             PRS_E2E_00372, PRS_E2E_00478, PRS_E2E_EXT_00649_00001, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing protector functionality of E2E Profile04.
///
///     **Test Design**
///
///         Check the protector function of E2E Profile04.
///
///         .. doxygengroup:: E2E_UT_Profile04_Protector_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class Profile04_Protector_UT : public ::testing::Test
{
public:
    Profile04_Protector_UT()
    {
        profile4Protector = std::make_unique<Protector>(cfgValid);
    }

    std::unique_ptr<Protector> profile4Protector{nullptr};
};

/// @addtogroup E2E_UT_Profile04_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector functions with correct header length**
///
/// **Test Steps**
///  1. Call getE2EHeaderLength.
///
/// **Expected Result**
///  E2E Protector functions shall have the size of the header equal to their correct values.
///
/// @endverbatim
TEST_F(Profile04_Protector_UT, VerifyProfile4HeaderLen)
{
    // 12 = CRC(4 bytes) + Length(2 bytes) + Counter(2 bytes) + DataID(4 bytes)
    EXPECT_EQ(profile4Protector->getE2EHeaderLength(), (HEADER_BIT_LEN / 8));
}

/// @addtogroup E2E_UT_Profile04_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function with valid input is configured 'ok'**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector function's result is 'ok'.
///
/// @endverbatim
TEST_F(Profile04_Protector_UT, ProtectValidInput)
{
    std::vector<uint8_t> buffer = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'T', 'S', 'T'};
    EXPECT_EQ(profile4Protector->protect(buffer.data(), buffer.size(), nullptr, 0), ProtectStatus::kOk);
}

/// @addtogroup E2E_UT_Profile04_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function with correct error status**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector function is expected to return the correct error depending on the input of null buffer.
///
/// @endverbatim
// @ID{[PRS_E2E_00362]}
// @ID{[PRS_E2E_00363]}
TEST_F(Profile04_Protector_UT, ProtectNullBufferInput)
{
    EXPECT_EQ(profile4Protector->protect(nullptr, 0, nullptr, 0), ProtectStatus::kNullBuffer);
}

/// @addtogroup E2E_UT_Profile04_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function with incorrect length smaller than MinDataLength and larger than MaxDataLength**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector function is expected to return the correct error depending on the input of incorrect length.
///
/// @endverbatim
// @ID{[PRS_E2E_00362]}
// @ID{[PRS_E2E_00363]}
TEST_F(Profile04_Protector_UT, ProtectIncorrectBuffLen)
{
    const uint32_t bufferLenMin = (cfgValid.minDataLength / 8) - 1;
    std::vector<uint8_t> bufferMin;
    bufferMin.resize(bufferLenMin);
    EXPECT_EQ(profile4Protector->protect(bufferMin.data(), bufferLenMin, nullptr, 0), ProtectStatus::kIncorrectLength);

    const uint32_t bufferLenMax = (cfgValid.maxDataLength / 8) + 1;
    std::vector<uint8_t> bufferMax;
    bufferMax.resize(bufferLenMax);
    EXPECT_EQ(profile4Protector->protect(bufferMax.data(), bufferLenMax, nullptr, 0), ProtectStatus::kIncorrectLength);
}

/// @addtogroup E2E_UT_Profile04_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function performs the protect**
///
/// **Test Steps**
///  1. Compute CRC.
///  2. Call protect.
///
/// **Expected Result**
///  E2E Protector returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00323_00001]}
// @ID{[PRS_E2E_00326]}
// @ID{[PRS_E2E_00329]}
// @ID{[PRS_E2E_00330]}
// @ID{[PRS_E2E_00362]}
// @ID{[PRS_E2E_00363]}
// @ID{[PRS_E2E_EXT_00364_00001]}
// @ID{[PRS_E2E_00365]}
// @ID{[PRS_E2E_00366]}
// @ID{[PRS_E2E_EXT_00367_00001]}
// @ID{[PRS_E2E_EXT_00368_00001]}
// @ID{[PRS_E2E_00372]}
TEST_F(Profile04_Protector_UT, VerifyProfile4Protect)
{
    std::vector<uint8_t> buffer          = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'T', 'S', 'T'};
    std::vector<uint8_t> expected_output = {0, 15, 0, 0, 0x12, 0x34, 0x56, 0x78, 0, 0, 0, 0, 'T', 'S', 'T'};
    const uint32_t headerLength          = 12U;
    const uint32_t crcPosition           = 8U;

    // compute CRC mannualy
    {
        uint32_t crcResult = crc::crc32(&expected_output[0], profile4Protector->mConfig.offset + crcPosition, 0, true);
        if (expected_output.size() > (profile4Protector->mConfig.offset + headerLength))
        {
            crcResult = crc::crc32(&expected_output[profile4Protector->mConfig.offset + headerLength],
                                   static_cast<uint32_t>(expected_output.size()) - profile4Protector->mConfig.offset
                                       - headerLength,
                                   crcResult,
                                   false);
        }
        expected_output[8]  = static_cast<uint8_t>((crcResult >> (8 * 3)) & 0xFF);
        expected_output[9]  = static_cast<uint8_t>((crcResult >> (8 * 2)) & 0xFF);
        expected_output[10] = static_cast<uint8_t>((crcResult >> (8 * 1)) & 0xFF);
        expected_output[11] = static_cast<uint8_t>((crcResult >> (8 * 0)) & 0xFF);
    }

    EXPECT_EQ(profile4Protector->protect(buffer.data(), buffer.size(), nullptr, 0), ProtectStatus::kOk);

    EXPECT_EQ(buffer, expected_output);
}

/// @addtogroup E2E_UT_Profile04_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function with Offset and Data which have dummy element for the Offset at the beginning**
///
/// **Test Steps**
///  1. Set offset.
///  2. Call protect.
///
/// **Expected Result**
///  E2E Protector function verifies the input values and returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00367_00001]}
TEST_F(Profile04_Protector_UT, TestSetOffset)
{
    profile4Protector->setOffset(8);

    std::vector<uint8_t> buffer          = {'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0,   0,   0,  0,
                                   0,   0,   0,   0,   0,   0,   0,   0,   'T', 'S', 'T'};
    std::vector<uint8_t> expected_output = {'T',  'E',  'S',  'T',  'T',  'E',  'S',  'T',  0,   23,  0,  0,
                                            0x12, 0x34, 0x56, 0x78, 0xD4, 0xEE, 0xC5, 0x31, 'T', 'S', 'T'};

    EXPECT_EQ(profile4Protector->protect(buffer.data(), buffer.size(), nullptr, 0), ProtectStatus::kOk);

    EXPECT_EQ(buffer, expected_output);
}

/// @addtogroup E2E_UT_Profile04_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector unsupported function**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector unsupported function returns the kError status.
///
/// @endverbatim
TEST_F(Profile04_Protector_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'T', 'S', 'T'};
    uint32_t counter{0};
    uint32_t sourceId{0};

    EXPECT_EQ(profile4Protector
                  ->protect(MessageType::kRequest, MessageResult::kOk, counter, buffer.data(), buffer.size()),
              ProtectStatus::kError);
    EXPECT_EQ(profile4Protector
                  ->protect(MessageType::kRequest, MessageResult::kOk, sourceId, counter, buffer.data(), buffer.size()),
              ProtectStatus::kError);
}

/// @addtogroup E2E_UT_Profile04_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function increment counter**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector function performs the protect correctly and counter is initialized 0 and incremented by 1.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00369_00001]}
// @ID{[PRS_E2E_00478]}
TEST_F(Profile04_Protector_UT, VerifyProfile4ProtectCounterIncrement)
{
    std::vector<uint8_t> buffer          = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'T', 'S', 'T'};
    std::vector<uint8_t> expected_output = {0, 15, 0, 0, 0x12, 0x34, 0x56, 0x78, 0xFA, 0x74, 0xA0, 0x8F, 'T', 'S', 'T'};

    EXPECT_EQ(profile4Protector->mCounter, 0);

    EXPECT_EQ(profile4Protector->protect(buffer.data(), buffer.size(), nullptr, 0), ProtectStatus::kOk);
    EXPECT_EQ(profile4Protector->mCounter, 1);

    EXPECT_EQ(buffer, expected_output);
}

/// @addtogroup E2E_UT_Profile04_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function increment counter max to 0**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector function performs the protect correctly and counter is incremented max to 0.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00369_00001]}
// @ID{[PRS_E2E_00478]}
TEST_F(Profile04_Protector_UT, VerifyProfile4ProtectCounterOverflow)
{
    std::vector<uint8_t> buffer = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'T', 'S', 'T'};
    std::vector<uint8_t> expected_output
        = {0, 15, 0xFF, 0xFF, 0x12, 0x34, 0x56, 0x78, 0x80, 0x10, 0x22, 0x1C, 'T', 'S', 'T'};

    profile4Protector->mCounter = 0xFFFF;

    EXPECT_EQ(profile4Protector->protect(buffer.data(), buffer.size(), nullptr, 0), ProtectStatus::kOk);
    EXPECT_EQ(profile4Protector->mCounter, 0);

    EXPECT_EQ(buffer, expected_output);
}

/// @addtogroup E2E_UT_Profile04_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: State variables of Protector class**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  The code compiles, meaning mCounter is present.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00649_00001]}
TEST_F(Profile04_Protector_UT, CheckStateExists)
{
    static_cast<void>(decltype(std::declval<Protector>().mCounter)());
}

} // namespace testing
} // namespace profile04
} // namespace e2e
} // namespace com
