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
#include "Profile07_Checker.cpp"
#undef private
#undef protected

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile07
{
namespace testing
{
using E2ECheckStatus = ::com::e2e::InternalProfileCheckStatus;
using e2eResult      = ::com::e2e::InternalResult;

/// @defgroup E2E_UT_Profile07_Checker_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile07_Checker_UT
///     :id: TS_UT_E2E_Profile07_Checker
///     :status: accepted
///     :tests: PRS_E2E_00322, PRS_E2E_EXT_00323_00001, PRS_E2E_00484, PRS_E2E_00485, PRS_E2E_EXT_00492_00002,
///             PRS_E2E_00495, PRS_E2E_00496, PRS_E2E_00497, PRS_E2E_00498, PRS_E2E_00499,
///             PRS_E2E_00500, PRS_E2E_EXT_00501_00001, PRS_E2E_EXT_00593_00001,
///             PRS_E2E_00659, SWS_CM_EXT_90411, SWS_CM_EXT_90413, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing checker functionality of E2E Profile07.
///
///     **Test Design**
///
///         Check the checker function of E2E Profile07.
///
///         .. doxygengroup:: E2E_UT_Profile07_Checker_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class Profile07_Checker_UT : public ::testing::Test
{
public:
    Profile07_Checker_UT()
    {
        profile7Checker = std::make_unique<Checker>(cfgValid);
    }

    // If the received header values are valid but the delta counter is not,
    // we shouldn't return kWrongSequence or kRepeated for the first sample.
    void checkFirstSample()
    {
        e2eResult result = profile7Checker->check(protectedValidBuffer.data(), protectedValidBuffer.size(), nullptr, 0);
        EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    }

    std::vector<uint8_t> protectedValidBuffer = {0x62, 0x04, 0x89, 0x95, 0x5C, 0xD9, 0x43, 0x59, 0,
                                                 0,    0,    26,   0,    0,    0,    0,    0x1A, 0x1B,
                                                 0x1C, 0x1D, 'C',  'R',  'C',  '-',  '6',  '4'};
    std::unique_ptr<Checker> profile7Checker{nullptr};
};

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker functions with correct header length**
///
/// **Test Steps**
///  1. Call getE2EHeaderLength.
///
/// **Expected Result**
///  E2E Checker functions shall have the size of the header equal to their correct values.
///
/// @endverbatim
TEST_F(Profile07_Checker_UT, VerifyProfile7HeaderLen)
{
    // 20 = CRC(8 bytes) + Length(4 bytes) + Counter(4 bytes) + DataID(4 bytes)
    EXPECT_TRUE(profile7Checker->getE2EHeaderLength() == 20);
}

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with inconsistency between buffer and buffer size**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00495]}
// @ID{[PRS_E2E_00496]}
TEST_F(Profile07_Checker_UT, CheckInconsistencyBetweenBufferAndLength)
{
    std::vector<uint8_t> buffer;
    buffer.resize(profile7Checker->mConfig.minDataLength);

    e2eResult result = profile7Checker->check(nullptr, profile7Checker->mConfig.minDataLength, nullptr, 0);
    EXPECT_TRUE(result.checkStatus == E2ECheckStatus::kError);

    result = profile7Checker->check(buffer.data(), 0, nullptr, 0);
    EXPECT_TRUE(result.checkStatus == E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with no data**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kNoNewData status.
///
/// @endverbatim
// @ID{[PRS_E2E_00495]}
// @ID{[PRS_E2E_00496]}
// @ID{[PRS_E2E_EXT_00501_00001]}
TEST_F(Profile07_Checker_UT, CheckNoNewData)
{
    e2eResult result = profile7Checker->check(nullptr, 0, nullptr, 0);
    EXPECT_TRUE(result.checkStatus == E2ECheckStatus::kNoNewData);
}

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with invalid CRC**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00500]}
// @ID{[PRS_E2E_EXT_00501_00001]}
TEST_F(Profile07_Checker_UT, CheckInvalidCRC)
{
    std::vector<uint8_t> buffer = protectedValidBuffer;
    buffer[0]                   = static_cast<uint8_t>(~buffer[0]);

    e2eResult result = profile7Checker->check(buffer.data(), buffer.size(), nullptr, 0);
    EXPECT_TRUE(result.checkStatus == E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with invalid data ID**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00499]}
// @ID{[PRS_E2E_EXT_00501_00001]}
TEST_F(Profile07_Checker_UT, CheckInvalidDataID)
{
    std::vector<uint8_t> invalidBuffer = {0x70, 0x82, 0x7a, 0x68, 0x77, 0x59, 0x60, 0xe1, 0x00, 0x00, 0x00, 26,  0x00,
                                          0x00, 0x00, 0x00, 0xe5, 0x1B, 0x1C, 0x1D, 'C',  'R',  'C',  '-',  '6', '4'};

    e2eResult result = profile7Checker->check(invalidBuffer.data(), invalidBuffer.size(), nullptr, 0);
    EXPECT_TRUE(result.checkStatus == E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with invalid received length**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00497]}
// @ID{[PRS_E2E_EXT_00501_00001]}
TEST_F(Profile07_Checker_UT, CheckInvalidReceivedLength)
{
    std::vector<uint8_t> invalidBuffer = {0x75, 0xc2, 0x67, 0xa6, 0x86, 0xd1, 0xf0, 0x64, 0xff, 0x00, 0x00, 26,  0x00,
                                          0x00, 0x00, 0x00, 0x1A, 0x1B, 0x1C, 0x1D, 'C',  'R',  'C',  '-',  '6', '4'};

    e2eResult result = profile7Checker->check(invalidBuffer.data(), invalidBuffer.size(), nullptr, 0);
    EXPECT_TRUE(result.checkStatus == E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with DeltaCounter over MaxDeltaCounter**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kWrongSequence status.
///
/// @endverbatim
// @ID{[PRS_E2E_00498]}
// @ID{[PRS_E2E_EXT_00501_00001]}
TEST_F(Profile07_Checker_UT, CheckLostMoreThanExpected)
{
    checkFirstSample();
    EXPECT_EQ(profile7Checker->mCounter, 0);

    uint8_t buffer[26] = {0x78, 0xf8, 0x9a, 0xba, 0x59, 0x3e, 0x32, 0x20, 0x00, 0x00, 0x00, 0x1a, 0x00,
                          0x00, 0x00, 0x03, 0x1a, 0x1b, 0x1c, 0x1d, 'C',  'R',  'C',  '-',  '6',  '4'};
    e2eResult result   = profile7Checker->check(buffer, 26, nullptr, 0);

    EXPECT_TRUE(result.checkStatus == E2ECheckStatus::kWrongSequence);
    EXPECT_EQ(profile7Checker->mCounter, 3);
}

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with DeltaCounter over one but under MaxDeltaCounter**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_00498]}
// @ID{[PRS_E2E_EXT_00501_00001]}
TEST_F(Profile07_Checker_UT, CheckLostSomeButStillOk)
{
    checkFirstSample();
    EXPECT_EQ(profile7Checker->mCounter, 0);

    uint8_t buffer[26] = {0x71, 0x53, 0x6b, 0xa0, 0xa5, 0x9c, 0xe2, 0xf7, 0x00, 0x00, 0x00, 0x1a, 0x00,
                          0x00, 0x00, 0x02, 0x1a, 0x1b, 0x1c, 0x1d, 'C',  'R',  'C',  '-',  '6',  '4'};
    e2eResult result   = profile7Checker->check(buffer, 26, nullptr, 0);

    EXPECT_TRUE(result.checkStatus == E2ECheckStatus::kOk);
    EXPECT_EQ(profile7Checker->mCounter, 2);
}

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with DeltaCounter zero**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kRepeated status.
///
/// @endverbatim
// @ID{[PRS_E2E_00498]}
// @ID{[PRS_E2E_EXT_00501_00001]}
TEST_F(Profile07_Checker_UT, CheckSameMessageVerifiedTwice)
{
    EXPECT_EQ(profile7Checker->mCounter, CHECKCOUNTER_INIT);
    checkFirstSample();
    EXPECT_EQ(profile7Checker->mCounter, 0);

    e2eResult result = profile7Checker->check(protectedValidBuffer.data(), protectedValidBuffer.size(), nullptr, 0);

    EXPECT_TRUE(result.checkStatus == E2ECheckStatus::kRepeated);
    EXPECT_EQ(profile7Checker->mCounter, 0);
}

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with correct data**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_00322]}
// @ID{[PRS_E2E_EXT_00323_00001]}
// @ID{[PRS_E2E_00484]}
// @ID{[PRS_E2E_00485]}
// @ID{[PRS_E2E_EXT_00492_00002]}
// @ID{[PRS_E2E_00495]}
// @ID{[PRS_E2E_00496]}
// @ID{[PRS_E2E_00497]}
// @ID{[PRS_E2E_00498]}
// @ID{[PRS_E2E_00499]}
// @ID{[PRS_E2E_00500]}
// @ID{[PRS_E2E_EXT_00501_00001]}
TEST_F(Profile07_Checker_UT, CheckMessageVerifyOk)
{
    checkFirstSample();
    EXPECT_EQ(profile7Checker->mCounter, 0);

    std::vector<uint8_t> buffer = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1a, 0x00,
                                   0x00, 0x00, 0x01, 0x1a, 0x1b, 0x1c, 0x1d, 'C',  'R',  'C',  '-',  '6',  '4'};
    constexpr uint32_t CRC_BYTE_SIZE{8U};
    uint64_t crcResult = 0;
    uint32_t bufLength = static_cast<uint32_t>(buffer.size());

    // compute CRC manually
    {
        crcResult = crc::crc64(&buffer[CRC_BYTE_SIZE], bufLength - CRC_BYTE_SIZE, crcResult, true);

        buffer[0] = static_cast<uint8_t>((crcResult >> (8 * 7)) & 0xFF);
        buffer[1] = static_cast<uint8_t>((crcResult >> (8 * 6)) & 0xFF);
        buffer[2] = static_cast<uint8_t>((crcResult >> (8 * 5)) & 0xFF);
        buffer[3] = static_cast<uint8_t>((crcResult >> (8 * 4)) & 0xFF);
        buffer[4] = static_cast<uint8_t>((crcResult >> (8 * 3)) & 0xFF);
        buffer[5] = static_cast<uint8_t>((crcResult >> (8 * 2)) & 0xFF);
        buffer[6] = static_cast<uint8_t>((crcResult >> (8 * 1)) & 0xFF);
        buffer[7] = static_cast<uint8_t>((crcResult >> (8 * 0)) & 0xFF);
    }

    e2eResult result = profile7Checker->check(buffer.data(), buffer.size(), nullptr, 0);
    EXPECT_TRUE(result.checkStatus == E2ECheckStatus::kOk);
    EXPECT_EQ(profile7Checker->mCounter, 1);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
}

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with Offset and Data which have dummy element for the Offset at the beginning**
///
/// **Test Steps**
///  1. Set offset.
///  2. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00492_00002]}
TEST_F(Profile07_Checker_UT, TestSetOffset)
{
    std::vector<uint8_t> buffer = {'T',  'E',  'S',  'T',  'T',  'E',  'S', 'T', 0xA8, 0x69, 0xC9,
                                   0xF1, 0x12, 0x73, 0xC1, 0xCD, 0,    0,   0,   0x1F, 0,    0,
                                   0,    0,    0x1A, 0x1B, 0x1C, 0x1D, 'T', 'S', 'T'};
    profile7Checker->setOffset(8);

    e2eResult result = profile7Checker->check(buffer.data(), buffer.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker unsupported function**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker unsupported function returns the kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00322]}
// @ID{[SWS_CM_EXT_90411]}
TEST_F(Profile07_Checker_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer = {0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,
                                   0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
    uint32_t dataId{0};
    uint32_t counter{0};
    uint32_t sourceId{0};

    e2eResult result = profile7Checker->check(MessageType::kRequest,
                                              MessageResult::kOk,
                                              counter,
                                              buffer.data(),
                                              buffer.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInvalid);

    result = profile7Checker->check(MessageType::kRequest,
                                    MessageResult::kOk,
                                    dataId,
                                    sourceId,
                                    counter,
                                    buffer.data(),
                                    buffer.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInvalid);
}

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with buffer length smaller than MinDataLength**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00495]}
// @ID{[PRS_E2E_00496]}
TEST_F(Profile07_Checker_UT, CheckInvalidBufferLengthSmallerMinDataLength)
{
    const uint32_t bufferLen = (cfgValid.minDataLength / 8) - 1;
    std::vector<uint8_t> buffer;
    buffer.resize(bufferLen);

    e2eResult result = profile7Checker->check(buffer.data(), bufferLen, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with buffer length larger than MaxDataLength**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00495]}
// @ID{[PRS_E2E_00496]}
TEST_F(Profile07_Checker_UT, CheckInvalidBufferLengthLargerMaxDataLength)
{
    const uint32_t bufferLen = (cfgValid.maxDataLength / 8) + 1;
    std::vector<uint8_t> buffer(8);

    e2eResult result = profile7Checker->check(buffer.data(), bufferLen, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E check function returns status of type InternalProfileCheckStatus**
///
/// **Test Steps**
///  1. Use decltype and declval to check the type of the profile07::Checker::check().checkStatus.
///
/// **Expected Result**
///  The profile04::Checker::check().checkStatus type is InternalProfileCheckStatus.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00593_00001]}
// @ID{[SWS_CM_EXT_90413]}
TEST_F(Profile07_Checker_UT, CheckCheckerStatusReturnType)
{
    EXPECT_TRUE(
        (std::is_same<decltype(std::declval<com::e2e::profile07::Checker>().check(nullptr, 0, nullptr, 0).checkStatus),
                      InternalProfileCheckStatus>::value));
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: InternalProfileCheckStatus has values mentioned in the requirement PRS_E2E_EXT_00593_00001**
///
/// **Test Steps**
///  1. Use static_cast<void> for all InternalProfileCheckStatus values mentioned in the requirement.
///
/// **Expected Result**
///  Code compiles as we are static casting existing enum values.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00593_00001]}
// @ID{[SWS_CM_EXT_90413]}
TEST_F(Profile07_Checker_UT, CheckInternalProfileCheckStatusEnumValuesExist)
{
    static_cast<void>(InternalProfileCheckStatus::kOk);
    static_cast<void>(InternalProfileCheckStatus::kRepeated);
    static_cast<void>(InternalProfileCheckStatus::kWrongSequence);
    static_cast<void>(InternalProfileCheckStatus::kError);
    static_cast<void>(InternalProfileCheckStatus::kNoNewData);
}

/// @addtogroup E2E_UT_Profile07_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: State variables of Checker class**
///
/// **Test Steps**
///  1. Use static_cast<void> for mCounter and m_smStatus.
///
/// **Expected Result**
///  The code compiles, meaning mCounter & m_smStatus are present.
///
/// @endverbatim
// @ID{[PRS_E2E_00659]}
TEST_F(Profile07_Checker_UT, CheckStateExists)
{
    static_cast<void>(decltype(std::declval<Checker>().mCounter)());
    static_cast<void>(decltype(std::declval<Checker>().m_smStatus)());
}

} // namespace testing
} // namespace profile07
} // namespace e2e
} // namespace com
