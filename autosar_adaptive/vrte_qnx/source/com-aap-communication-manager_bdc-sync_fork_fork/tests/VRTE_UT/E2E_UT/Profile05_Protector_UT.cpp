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
#include "Profile05_Protector.cpp"
#undef protected

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile05
{
namespace testing
{
/// @defgroup E2E_UT_Profile05_Protector_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile05_Protector_UT
///     :id: TS_UT_E2E_Profile05_Protector
///     :status: accepted
///     :tests: PRS_E2E_EXT_00323_00001, PRS_E2E_00394, PRS_E2E_00397, PRS_E2E_00399, PRS_E2E_00400,
///             PRS_E2E_00401, PRS_E2E_00403, PRS_E2E_00404, PRS_E2E_00405,
///             PRS_E2E_00406, PRS_E2E_EXT_00407_00001, PRS_E2E_EXT_00409_00001, PRS_E2E_EXT_00652_00001,
///             SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing protector functionality of E2E Profile05.
///
///     **Test Design**
///
///         Check the protector function of E2E Profile05.
///
///         .. doxygengroup:: E2E_UT_Profile05_Protector_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class Profile05_Protector_UT : public ::testing::Test
{
public:
    Profile05_Protector_UT()
    {
        protector = std::make_unique<Protector>(cfgValid);
    }

    std::unique_ptr<Protector> protector{nullptr};
};

/// @addtogroup E2E_UT_Profile05_Protector_Test_Cases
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
TEST_F(Profile05_Protector_UT, CorrectHeaderLength)
{
    const std::size_t expectedHeaderLength = 3;
    std::size_t protectorHeaderLEngth      = protector->getE2EHeaderLength();
    EXPECT_EQ(protectorHeaderLEngth, expectedHeaderLength);
}

/// @addtogroup E2E_UT_Profile05_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function with no data**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector function is expected to return the correct error depending on the input of null buffer.
///
/// @endverbatim
// @ID{[PRS_E2E_00403]}
// @ID{[PRS_E2E_00404]}
TEST_F(Profile05_Protector_UT, ProtectNullBufferInput)
{
    EXPECT_EQ(protector->protect(nullptr, 0, nullptr, 0), ProtectStatus::kNullBuffer);
}

/// @addtogroup E2E_UT_Profile05_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function with incorrect length**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector function is expected to return the correct error depending on the input of incorrect length.
///
/// @endverbatim
// @ID{[PRS_E2E_00403]}
// @ID{[PRS_E2E_00404]}
TEST_F(Profile05_Protector_UT, ProtectIncorrectBuffLen)
{
    std::vector<uint8_t> buf;
    buf.resize(protector->mConfig.dataLength);
    EXPECT_EQ(protector->protect(buf.data(), 0, nullptr, 0), ProtectStatus::kIncorrectLength);
    EXPECT_EQ(protector->protect(buf.data(), protector->mConfig.dataLength + 1, nullptr, 0),
              ProtectStatus::kIncorrectLength);
}

/// @addtogroup E2E_UT_Profile05_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function performs the protect correctly**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00323_00001]}
// @ID{[PRS_E2E_00394]}
// @ID{[PRS_E2E_00399]}
// @ID{[PRS_E2E_00400]}
// @ID{[PRS_E2E_00401]}
// @ID{[PRS_E2E_00403]}
// @ID{[PRS_E2E_00404]}
// @ID{[PRS_E2E_00405]}
// @ID{[PRS_E2E_00406]}
// @ID{[PRS_E2E_EXT_00407_00001]}
TEST_F(Profile05_Protector_UT, VerifyProfile5Protect)
{
    std::vector<uint8_t> buffer          = {0x00, 0x00, 0x00, 'd', 'u', 'm', 'm', 'y'};
    std::vector<uint8_t> expected_output = {0x00, 0x00, 0x00, 'd', 'u', 'm', 'm', 'y'};
    constexpr uint16_t crcSize{2U};
    uint16_t crcResult = 0U;
    uint16_t bufLength = static_cast<uint16_t>(expected_output.size());

    EXPECT_EQ(protector->mCounter, 0);

    EXPECT_EQ(protector->protect(buffer.data(), buffer.size(), nullptr, 0), ProtectStatus::kOk);
    EXPECT_EQ(protector->mCounter, 1);

    // compute CRC mannualy
    {
        crcResult = crc::crc16(&expected_output[crcSize], bufLength - crcSize, 0, true);

        uint8_t dataIdLSB = static_cast<uint8_t>(protector->mConfig.dataId & 0xFFU);
        crcResult         = crc::crc16(&dataIdLSB, 1UL, crcResult, false);

        uint8_t dataIdMSB = static_cast<uint8_t>((protector->mConfig.dataId & 0xFF00U) >> 8u);
        crcResult         = crc::crc16(&dataIdMSB, 1UL, crcResult, false);

        expected_output[0] = static_cast<uint8_t>((crcResult >> (8 * 0)) & 0xFF);
        expected_output[1] = static_cast<uint8_t>((crcResult >> (8 * 1)) & 0xFF);
    }

    EXPECT_EQ(buffer, expected_output);
}

/// @addtogroup E2E_UT_Profile05_Protector_Test_Cases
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
// @ID{[PRS_E2E_00406]}
TEST_F(Profile05_Protector_UT, TestSetOffset)
{
    std::vector<uint8_t> buf{'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0, 0, 0, 'd', 'u', 'm', 'm', 'y'};
    std::vector<uint8_t> expected_output
        = {'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0x03, 0x0F, 0x00, 'd', 'u', 'm', 'm', 'y'};
    protector->mConfig.dataLength = 16U;
    protector->setOffset(8);

    protector->protect(buf.data(), buf.size(), nullptr, 0);

    EXPECT_EQ(buf, expected_output);
}

/// @addtogroup E2E_UT_Profile05_Protector_Test_Cases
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
TEST_F(Profile05_Protector_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer{0x00, 0x00, 0x00, 'd', 'u', 'm', 'm', 'y'};
    uint32_t counter{0};
    uint32_t sourceId{0};

    EXPECT_EQ(protector->protect(MessageType::kRequest, MessageResult::kOk, counter, buffer.data(), buffer.size()),
              ProtectStatus::kError);
    EXPECT_EQ(protector
                  ->protect(MessageType::kRequest, MessageResult::kOk, sourceId, counter, buffer.data(), buffer.size()),
              ProtectStatus::kError);
}

/// @addtogroup E2E_UT_Profile05_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function increment counter correctly**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector function performs the protect correctly and counter is initialized 0 and incremented by 1.
///
/// @endverbatim
// @ID{[PRS_E2E_00397]}
// @ID{[PRS_E2E_EXT_00409_00001]}
TEST_F(Profile05_Protector_UT, VerifyProfile5ProtectCounterIncrement)
{
    std::vector<uint8_t> buffer          = {0x00, 0x00, 0x00, 'd', 'u', 'm', 'm', 'y'};
    std::vector<uint8_t> expected_output = {0x36, 0xa0, 0x00, 'd', 'u', 'm', 'm', 'y'};

    EXPECT_EQ(protector->mCounter, 0);

    EXPECT_EQ(protector->protect(buffer.data(), buffer.size(), nullptr, 0), ProtectStatus::kOk);
    EXPECT_EQ(protector->mCounter, 1);

    EXPECT_EQ(buffer, expected_output);
}

/// @addtogroup E2E_UT_Profile05_Protector_Test_Cases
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
// @ID{[PRS_E2E_00397]}
// @ID{[PRS_E2E_EXT_00409_00001]}
TEST_F(Profile05_Protector_UT, VerifyProfile5ProtectCounterOverflow)
{
    std::vector<uint8_t> buffer          = {0x00, 0x00, 0x00, 'd', 'u', 'm', 'm', 'y'};
    std::vector<uint8_t> expected_output = {0x79, 0x34, 0xFF, 'd', 'u', 'm', 'm', 'y'};

    protector->mCounter = 0xFF;

    EXPECT_EQ(protector->protect(buffer.data(), buffer.size(), nullptr, 0), ProtectStatus::kOk);
    EXPECT_EQ(protector->mCounter, 0);

    EXPECT_EQ(buffer, expected_output);
}

/// @addtogroup E2E_UT_Profile05_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: State variables of Protector class**
///
/// **Test Steps**
///  1. Check if mCounter is present.
///
/// **Expected Result**
///  The code compiles, meaning mCounter is present.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00652_00001]}
TEST_F(Profile05_Protector_UT, CheckStateExists)
{
    static_cast<void>(decltype(std::declval<Protector>().mCounter)());
}

} // namespace testing
} // namespace profile05
} // namespace e2e
} // namespace com
