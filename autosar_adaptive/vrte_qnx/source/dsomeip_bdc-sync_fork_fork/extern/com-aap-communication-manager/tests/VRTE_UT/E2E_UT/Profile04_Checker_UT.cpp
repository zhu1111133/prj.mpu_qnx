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
#include "Profile04_Checker.cpp"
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
using E2ECheckStatus = ::com::e2e::InternalProfileCheckStatus;
using e2eResult      = ::com::e2e::InternalResult;

/// @defgroup E2E_UT_Profile04_Checker_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile04_Checker_UT
///     :id: TS_UT_E2E_Profile04_Checker
///     :status: accepted
///     :tests: PRS_E2E_00322, PRS_E2E_EXT_00323_00001, PRS_E2E_00329, PRS_E2E_00330, PRS_E2E_00355, PRS_E2E_00356,
///             PRS_E2E_00357, PRS_E2E_00358, PRS_E2E_00359, PRS_E2E_00360,
///             PRS_E2E_EXT_00361_00001, PRS_E2E_EXT_00367_00002, PRS_E2E_EXT_00590_00001,
///             PRS_E2E_00650, SWS_CM_EXT_90411, SWS_CM_EXT_90413, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing checker functionality of E2E Profile04.
///
///     **Test Design**
///
///         Check the checker function of E2E Profile04.
///
///         .. doxygengroup:: E2E_UT_Profile04_Checker_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class Profile04_Checker_UT : public ::testing::Test
{
public:
    Profile04_Checker_UT()
    {
        profile4Checker = std::make_unique<Checker>(cfgValid);
    }

    // If the received header values are valid but the delta counter is not,
    // we shouldn't return kWrongSequence or kRepeated for the first sample.
    void checkFirstSample()
    {
        e2eResult result = profile4Checker->check(protectedValidBuffer.data(), protectedValidBuffer.size(), nullptr, 0);
        EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    }

    std::vector<uint8_t> protectedValidBuffer
        = {0x00, 0x0f, 0x00, 0x00, 0x12, 0x34, 0x56, 0x78, 0xfa, 0x74, 0xa0, 0x8f, 'T', 'S', 'T'};
    std::unique_ptr<Checker> profile4Checker{nullptr};
};

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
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
TEST_F(Profile04_Checker_UT, VerifyProfile4HeaderLen)
{
    // 12 = CRC(4 bytes) + Length(2 bytes) + Counter(2 bytes) + DataID(4 bytes)
    EXPECT_EQ(profile4Checker->getE2EHeaderLength(), (HEADER_BIT_LEN / 8));
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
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
// @ID{[PRS_E2E_00355]}
// @ID{[PRS_E2E_00356]}
TEST_F(Profile04_Checker_UT, CheckInconsistencyBetweenBufferAndLength)
{
    e2eResult result = profile4Checker->check(nullptr, 15, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);

    uint8_t buffer[15] = {0};
    result             = profile4Checker->check(buffer, 0, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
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
// @ID{[PRS_E2E_00360]}
// @ID{[PRS_E2E_EXT_00361_00001]}
TEST_F(Profile04_Checker_UT, CheckInvalidCRC)
{
    std::vector<uint8_t> buffer(protectedValidBuffer);
    buffer[8] = static_cast<uint8_t>(~buffer[8]);

    e2eResult result = profile4Checker->check(buffer.data(), buffer.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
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
// @ID{[PRS_E2E_00359]}
// @ID{[PRS_E2E_EXT_00361_00001]}
TEST_F(Profile04_Checker_UT, CheckInvalidDataID)
{
    std::vector<uint8_t> buffer = {0x00, 0x0f, 0x00, 0x00, 0x12, 0xcb, 0x56, 0x78, 0xc1, 0x97, 0x77, 0xd5, 'T', 'S', 'T'};

    e2eResult result = profile4Checker->check(buffer.data(), buffer.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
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
// @ID{[PRS_E2E_00357]}
// @ID{[PRS_E2E_EXT_00361_00001]}
TEST_F(Profile04_Checker_UT, CheckInvalidReceivedLength)
{
    std::vector<uint8_t> buffer = {0xff, 0x0f, 0x00, 0x00, 0x12, 0x34, 0x56, 0x78, 0x56, 0x38, 0xef, 0xd0, 'T', 'S', 'T'};

    e2eResult result = profile4Checker->check(buffer.data(), buffer.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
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
// @ID{[PRS_E2E_00358]}
// @ID{[PRS_E2E_EXT_00361_00001]}
TEST_F(Profile04_Checker_UT, CheckLostMoreThanExpected)
{
    checkFirstSample();

    std::vector<uint8_t> buffer = {0x00, 0x0f, 0x00, 0x04, 0x12, 0x34, 0x56, 0x78, 0x1b, 0x33, 0x9d, 0xe5, 'T', 'S', 'T'};

    EXPECT_EQ(profile4Checker->mCounter, 0);
    e2eResult result = profile4Checker->check(buffer.data(), buffer.size(), nullptr, 0);

    EXPECT_EQ(profile4Checker->mCounter, 4);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kWrongSequence);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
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
// @ID{[PRS_E2E_00355]}
// @ID{[PRS_E2E_00356]}
// @ID{[PRS_E2E_EXT_00361_00001]}
TEST_F(Profile04_Checker_UT, CheckNoNewData)
{
    e2eResult result = profile4Checker->check(nullptr, 0, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kNoNewData);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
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
// @ID{[PRS_E2E_00358]}
// @ID{[PRS_E2E_EXT_00361_00001]}
TEST_F(Profile04_Checker_UT, CheckLostSomeButStillOk)
{
    checkFirstSample();

    std::vector<uint8_t> buffer = {0x00, 0x0f, 0x00, 0x02, 0x12, 0x34, 0x56, 0x78, 0x8a, 0xd7, 0x3e, 0x3a, 'T', 'S', 'T'};

    EXPECT_EQ(profile4Checker->mCounter, 0);
    e2eResult result = profile4Checker->check(buffer.data(), buffer.size(), nullptr, 0);

    EXPECT_EQ(profile4Checker->mCounter, 2);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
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
// @ID{[PRS_E2E_00358]}
// @ID{[PRS_E2E_EXT_00361_00001]}
TEST_F(Profile04_Checker_UT, CheckSameMessageVerifiedTwice)
{
    EXPECT_EQ(profile4Checker->mCounter, CHECKCOUNTER_INIT);
    e2eResult result = profile4Checker->check(protectedValidBuffer.data(), protectedValidBuffer.size(), nullptr, 0);

    EXPECT_EQ(profile4Checker->mCounter, 0);
    result = profile4Checker->check(protectedValidBuffer.data(), protectedValidBuffer.size(), nullptr, 0);

    EXPECT_EQ(profile4Checker->mCounter, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kRepeated);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with correct data with payload**
///
/// **Test Steps**
///  1. Compute CRC.
///  2. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_00322]}
// @ID{[PRS_E2E_EXT_00323_00001]}
// @ID{[PRS_E2E_00329]}
// @ID{[PRS_E2E_00330]}
// @ID{[PRS_E2E_00355]}
// @ID{[PRS_E2E_00356]}
// @ID{[PRS_E2E_00357]}
// @ID{[PRS_E2E_00358]}
// @ID{[PRS_E2E_00359]}
// @ID{[PRS_E2E_00360]}
// @ID{[PRS_E2E_EXT_00361_00001]}
// @ID{[PRS_E2E_EXT_00367_00002]}
TEST_F(Profile04_Checker_UT, CheckMessageVerifyOkWithPayload)
{
    checkFirstSample();

    std::vector<uint8_t> buffer = {0x00, 0x0f, 0x00, 0x01, 0x12, 0x34, 0x56, 0x78, 0x00, 0x00, 0x00, 0x00, 'T', 'S', 'T'};
    const uint32_t headerLength = 12U;
    const uint32_t crcPosition  = 8U;

    // compute CRC mannualy
    {
        uint32_t crcResult = crc::crc32(&buffer[0], profile4Checker->mConfig.offset + crcPosition, 0, true);
        if (buffer.size() > (profile4Checker->mConfig.offset + headerLength))
        {
            crcResult = crc::crc32(&buffer[profile4Checker->mConfig.offset + headerLength],
                                   static_cast<uint32_t>(buffer.size()) - profile4Checker->mConfig.offset - headerLength,
                                   crcResult,
                                   false);
        }
        buffer[8]  = static_cast<uint8_t>((crcResult >> (8 * 3)) & 0xFF);
        buffer[9]  = static_cast<uint8_t>((crcResult >> (8 * 2)) & 0xFF);
        buffer[10] = static_cast<uint8_t>((crcResult >> (8 * 1)) & 0xFF);
        buffer[11] = static_cast<uint8_t>((crcResult >> (8 * 0)) & 0xFF);
    }

    EXPECT_EQ(profile4Checker->mCounter, 0);
    e2eResult result = profile4Checker->check(buffer.data(), buffer.size(), nullptr, 0);

    EXPECT_EQ(profile4Checker->mCounter, 1);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with correct data with no payload**
///
/// **Test Steps**
///  1. Compute CRC.
///  2. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00323_00001]}
TEST_F(Profile04_Checker_UT, CheckMessageVerifyOkWithNoPayload)
{
    checkFirstSample();

    std::vector<uint8_t> buffer = {0x00, 0x0c, 0x00, 0x01, 0x12, 0x34, 0x56, 0x78, 0x00, 0x00, 0x00, 0x00};
    const uint32_t crcPosition  = 8U;

    // compute CRC mannualy
    {
        uint32_t crcResult = crc::crc32(&buffer[0], profile4Checker->mConfig.offset + crcPosition, 0, true);
        buffer[8]          = static_cast<uint8_t>((crcResult >> (8 * 3)) & 0xFF);
        buffer[9]          = static_cast<uint8_t>((crcResult >> (8 * 2)) & 0xFF);
        buffer[10]         = static_cast<uint8_t>((crcResult >> (8 * 1)) & 0xFF);
        buffer[11]         = static_cast<uint8_t>((crcResult >> (8 * 0)) & 0xFF);
    }

    EXPECT_EQ(profile4Checker->mCounter, 0);
    e2eResult result = profile4Checker->check(buffer.data(), buffer.size(), nullptr, 0);

    EXPECT_EQ(profile4Checker->mCounter, 1);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with Offset and Data which have dummy element for the Offset at the beginning**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00367_00002]}
TEST_F(Profile04_Checker_UT, TestSetOffset)
{
    profile4Checker->setOffset(8);

    std::vector<uint8_t> buffer{'T',  'E',  'S',  'T',  'T',  'E',  'S',  'T',  0,   23,  0,  0,
                                0x12, 0x34, 0x56, 0x78, 0xD4, 0xEE, 0xC5, 0x31, 'T', 'S', 'T'};

    e2eResult result = profile4Checker->check(buffer.data(), buffer.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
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
TEST_F(Profile04_Checker_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'T', 'S', 'T'};
    uint32_t dataId{0};
    uint32_t counter{0};
    uint32_t sourceId{0};

    e2eResult result = profile4Checker->check(MessageType::kRequest,
                                              MessageResult::kOk,
                                              counter,
                                              buffer.data(),
                                              buffer.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInvalid);

    result = profile4Checker->check(MessageType::kRequest,
                                    MessageResult::kOk,
                                    dataId,
                                    sourceId,
                                    counter,
                                    buffer.data(),
                                    buffer.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInvalid);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: 2E Checker function with buffer length smaller than MinDataLength**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00355]}
// @ID{[PRS_E2E_00356]}
TEST_F(Profile04_Checker_UT, CheckInvalidBufferLengthSmallerMinDataLength)
{
    const uint32_t bufferLen = (cfgValid.minDataLength / 8) - 1;
    std::vector<uint8_t> buffer;
    buffer.resize(bufferLen);

    e2eResult result = profile4Checker->check(buffer.data(), bufferLen, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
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
// @ID{[PRS_E2E_00355]}
// @ID{[PRS_E2E_00356]}
TEST_F(Profile04_Checker_UT, CheckInvalidBufferLengthLargerMaxDataLength)
{
    const uint32_t bufferLen = (cfgValid.maxDataLength / 8) + 1;
    std::vector<uint8_t> buffer;
    buffer.resize(bufferLen);

    e2eResult result = profile4Checker->check(buffer.data(), bufferLen, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E check function returns status of type InternalProfileCheckStatus**
///
/// **Test Steps**
///  1. Call profile04::Checker::check().checkStatus.
///
/// **Expected Result**
///  The profile04::Checker::check().checkStatus type is InternalProfileCheckStatus.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00590_00001]}
// @ID{[SWS_CM_EXT_90413]}
TEST_F(Profile04_Checker_UT, CheckCheckerStatusReturnType)
{
    EXPECT_TRUE(
        (std::is_same<decltype(std::declval<com::e2e::profile04::Checker>().check(nullptr, 0, nullptr, 0).checkStatus),
                      InternalProfileCheckStatus>::value));
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: InternalProfileCheckStatus has values mentioned in the requirement PRS_E2E_00832**
///
/// **Test Steps**
///  1. Cast the following InternalProfileCheckStatus: kOk, kRepeated, kWrongSequence, kError, kNoNewData.
///
/// **Expected Result**
///  Code compiles as we are static casting existing enum values.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00590_00001]}
// @ID{[SWS_CM_EXT_90413]}
TEST_F(Profile04_Checker_UT, CheckInternalProfileCheckStatusEnumValuesExist)
{
    static_cast<void>(InternalProfileCheckStatus::kOk);
    static_cast<void>(InternalProfileCheckStatus::kRepeated);
    static_cast<void>(InternalProfileCheckStatus::kWrongSequence);
    static_cast<void>(InternalProfileCheckStatus::kError);
    static_cast<void>(InternalProfileCheckStatus::kNoNewData);
}

/// @addtogroup E2E_UT_Profile04_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: State variables of Checker class**
///
/// **Test Steps**
///  1. Cast mCounter and m_msStatus.
///
/// **Expected Result**
///  The code compiles, meaning mCounter & m_smStatus are present.
///
/// @endverbatim
// @ID{[PRS_E2E_00650]}
TEST_F(Profile04_Checker_UT, CheckStateExists)
{
    static_cast<void>(decltype(std::declval<Checker>().mCounter)());
    static_cast<void>(decltype(std::declval<Checker>().m_smStatus)());
}

} // namespace testing
} // namespace profile04
} // namespace e2e
} // namespace com
