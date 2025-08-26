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
#include "Profile05_Checker.cpp"
#undef private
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
using E2ECheckStatus = ::com::e2e::InternalProfileCheckStatus;
using e2eResult      = ::com::e2e::InternalResult;

/// @defgroup E2E_UT_Profile05_Checker_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile05_Checker_UT
///     :id: TS_UT_E2E_Profile05_Checker
///     :status: accepted
///     :tests: PRS_E2E_00322, PRS_E2E_EXT_00323_00001, PRS_E2E_00400, PRS_E2E_00401, PRS_E2E_00406, PRS_E2E_00411,
///             PRS_E2E_00412, PRS_E2E_00413, PRS_E2E_00414, PRS_E2E_EXT_00416_00001,
///             PRS_E2E_EXT_00591_00001, PRS_E2E_00653, SWS_CM_EXT_90411, SWS_CM_EXT_90413, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing checker functionality of E2E Profile05.
///
///     **Test Design**
///
///         Check the checker function of E2E Profile05.
///
///         .. doxygengroup:: E2E_UT_Profile05_Checker_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class Profile05_Checker_UT : public ::testing::Test
{
public:
    Profile05_Checker_UT()
    {
        checker = std::make_unique<Checker>(cfgValid);
    }

    // If the received header values are valid but the delta counter is not,
    // we shouldn't return kWrongSequence or kRepeated for the first sample.
    void checkFirstSample()
    {
        e2eResult result = checker->check(protectedValidBuffer.data(), protectedValidBuffer.size(), nullptr, 0);
        EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    }

    std::vector<uint8_t> protectedValidBuffer = {0x36, 0xa0, 0x00, 'd', 'u', 'm', 'm', 'y'};
    std::unique_ptr<Checker> checker{nullptr};
};

/// @addtogroup E2E_UT_Profile05_Checker_Test_Cases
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
TEST_F(Profile05_Checker_UT, CorrectHeaderLength)
{
    const std::size_t expectedHeaderLength = 3;
    std::size_t checkerHeaderLEngth        = checker->getE2EHeaderLength();
    EXPECT_EQ(checkerHeaderLEngth, expectedHeaderLength);
}

/// @addtogroup E2E_UT_Profile05_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  E2E Checker function with inconsistency between buffer and buffer size**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Checker function verifies the input values and returns the kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00411]}
// @ID{[PRS_E2E_00412]}
TEST_F(Profile05_Checker_UT, CheckInvalidBufferLen)
{
    e2eResult result = checker->check(nullptr, checker->mConfig.dataLength, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);

    std::vector<uint8_t> buf;
    buf.resize(checker->mConfig.dataLength);
    result = checker->check(buf.data(), checker->mConfig.dataLength + 1, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);

    result = checker->check(buf.data(), 0, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile05_Checker_Test_Cases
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
// @ID{[PRS_E2E_00411]}
// @ID{[PRS_E2E_00412]}
// @ID{[PRS_E2E_EXT_00416_00001]}
TEST_F(Profile05_Checker_UT, CheckNoNewData)
{
    e2eResult result = checker->check(nullptr, 0, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kNoNewData);
}

/// @addtogroup E2E_UT_Profile05_Checker_Test_Cases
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
// @ID{[PRS_E2E_00414]}
// @ID{[PRS_E2E_EXT_00416_00001]}
TEST_F(Profile05_Checker_UT, CheckWrongCrc)
{
    std::vector<uint8_t> buf{0x00, 0x00, 0x00, 'd', 'u', 'm', 'm', 'y'};

    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile05_Checker_Test_Cases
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
// @ID{[PRS_E2E_00413]}
// @ID{[PRS_E2E_EXT_00416_00001]}
TEST_F(Profile05_Checker_UT, CheckWrongSequence)
{
    checkFirstSample();
    EXPECT_EQ(checker->mCounter, 0);

    std::vector<uint8_t> buf{0x5B, 0xAF, 0x04, 'd', 'u', 'm', 'm', 'y'};
    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);

    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kWrongSequence);
    EXPECT_EQ(checker->mCounter, 4);
}

/// @addtogroup E2E_UT_Profile05_Checker_Test_Cases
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
// @ID{[PRS_E2E_00413]}
// @ID{[PRS_E2E_EXT_00416_00001]}
TEST_F(Profile05_Checker_UT, CheckRepeated)
{
    checkFirstSample();
    EXPECT_EQ(checker->mCounter, 0);

    e2eResult result = checker->check(protectedValidBuffer.data(), protectedValidBuffer.size(), nullptr, 0);

    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kRepeated);
    EXPECT_EQ(checker->mCounter, 0);
}

/// @addtogroup E2E_UT_Profile05_Checker_Test_Cases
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
// @ID{[PRS_E2E_00413]}
// @ID{[PRS_E2E_EXT_00416_00001]}
TEST_F(Profile05_Checker_UT, CheckOkSomeLost)
{
    checkFirstSample();
    EXPECT_EQ(checker->mCounter, 0);

    std::vector<uint8_t> buf{0x90, 0x2f, 0x02, 'd', 'u', 'm', 'm', 'y'};
    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);

    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    EXPECT_EQ(checker->mCounter, 2);
}

/// @addtogroup E2E_UT_Profile05_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Checker function with correct data**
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
// @ID{[PRS_E2E_00400]}
// @ID{[PRS_E2E_00401]}
// @ID{[PRS_E2E_00406]}
// @ID{[PRS_E2E_00411]}
// @ID{[PRS_E2E_00412]}
// @ID{[PRS_E2E_00413]}
// @ID{[PRS_E2E_00414]}
// @ID{[PRS_E2E_EXT_00416_00001]}
TEST_F(Profile05_Checker_UT, CheckOk)
{
    checkFirstSample();
    EXPECT_EQ(checker->mCounter, 0);

    std::vector<uint8_t> buf{0x00, 0x00, 0x01, 'd', 'u', 'm', 'm', 'y'};
    constexpr uint16_t crcSize{2U};
    uint16_t crcResult = 0U;
    uint16_t bufLength = static_cast<uint16_t>(buf.size());

    // compute CRC mannualy
    {
        crcResult = crc::crc16(&buf[crcSize], bufLength - crcSize, 0, true);

        uint8_t dataIdLSB = static_cast<uint8_t>(checker->mConfig.dataId & 0xFFU);
        crcResult         = crc::crc16(&dataIdLSB, 1UL, crcResult, false);

        uint8_t dataIdMSB = static_cast<uint8_t>((checker->mConfig.dataId & 0xFF00U) >> 8u);
        crcResult         = crc::crc16(&dataIdMSB, 1UL, crcResult, false);

        buf[0] = static_cast<uint8_t>((crcResult >> (8 * 0)) & 0xFF);
        buf[1] = static_cast<uint8_t>((crcResult >> (8 * 1)) & 0xFF);
    }

    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    EXPECT_EQ(checker->mCounter, 1);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
}

/// @addtogroup E2E_UT_Profile05_Checker_Test_Cases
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
// @ID{[PRS_E2E_00406]}
TEST_F(Profile05_Checker_UT, TestSetOffset)
{
    std::vector<uint8_t> buf    = {'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0x03, 0x0F, 0x00, 'd', 'u', 'm', 'm', 'y'};
    checker->mConfig.dataLength = 16U;
    checker->setOffset(8);

    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile05_Checker_Test_Cases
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
TEST_F(Profile05_Checker_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer{0x00, 0x00, 0x00, '1', '2', '3'};
    uint32_t dataId{0};
    uint32_t counter{0};
    uint32_t sourceId{0};

    e2eResult result = checker->check(MessageType::kRequest, MessageResult::kOk, counter, buffer.data(), buffer.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInvalid);

    result = checker->check(MessageType::kRequest,
                            MessageResult::kOk,
                            dataId,
                            sourceId,
                            counter,
                            buffer.data(),
                            buffer.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInvalid);
}

/// @addtogroup E2E_UT_Profile05_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E check function returns status of type InternalProfileCheckStatus**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  The profile05::Checker::check().checkStatus type is InternalProfileCheckStatus.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00591_00001]}
// @ID{[SWS_CM_EXT_90413]}
TEST_F(Profile05_Checker_UT, CheckCheckerStatusReturnType)
{
    EXPECT_TRUE(
        (std::is_same<decltype(std::declval<com::e2e::profile05::Checker>().check(nullptr, 0, nullptr, 0).checkStatus),
                      InternalProfileCheckStatus>::value));
}

/// @addtogroup E2E_UT_Profile05_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: InternalProfileCheckStatus has values mentioned in the requirement PRS_E2E_EXT_00591_00001**
///
/// **Test Steps**
///  1. Use static_cast<void> for all InternalProfileCheckStatus values mentioned in the requirement.
///
/// **Expected Result**
///  Code compiles as we are static casting existing enum values.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00591_00001]}
// @ID{[SWS_CM_EXT_90413]}
TEST_F(Profile05_Checker_UT, CheckInternalProfileCheckStatusEnumValuesExist)
{
    static_cast<void>(InternalProfileCheckStatus::kOk);
    static_cast<void>(InternalProfileCheckStatus::kRepeated);
    static_cast<void>(InternalProfileCheckStatus::kWrongSequence);
    static_cast<void>(InternalProfileCheckStatus::kError);
    static_cast<void>(InternalProfileCheckStatus::kNoNewData);
}

/// @addtogroup E2E_UT_Profile05_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: State variables of Checker class**
///
/// **Test Steps**
///  1. Check if mCounter & m_smStatus are present.
///
/// **Expected Result**
///  The code compiles, meaning mCounter & m_smStatus are present.
///
/// @endverbatim
// @ID{[PRS_E2E_00653]}
TEST_F(Profile05_Checker_UT, CheckStateExists)
{
    static_cast<void>(decltype(std::declval<Checker>().mCounter)());
    static_cast<void>(decltype(std::declval<Checker>().m_smStatus)());
}

} // namespace testing
} // namespace profile05
} // namespace e2e
} // namespace com
