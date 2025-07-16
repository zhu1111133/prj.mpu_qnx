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
#include "Profile06_Checker.cpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile06
{
namespace testing
{
using E2ECheckStatus = ::com::e2e::InternalProfileCheckStatus;
using e2eResult      = ::com::e2e::InternalResult;

/// @defgroup E2E_UT_Profile06_Checker_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile06_Checker_UT
///     :id: TS_UT_E2E_Profile06_Checker
///     :status: accepted
///     :tests: PRS_E2E_00322, PRS_E2E_EXT_00323_00001, PRS_E2E_00420, PRS_E2E_00427, PRS_E2E_00430, PRS_E2E_00431,
///             PRS_E2E_00432, PRS_E2E_00433, PRS_E2E_00434, PRS_E2E_00436,
///             PRS_E2E_00470, PRS_E2E_00479, PRS_E2E_00592, PRS_E2E_00656,
///             SWS_CM_EXT_90411, SWS_CM_EXT_90413, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing checker functionality of E2E Profile06.
///
///     **Test Design**
///
///         Check the checker function of E2E Profile06.
///
///         .. doxygengroup:: E2E_UT_Profile06_Checker_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class Profile06_Checker_UT : public ::testing::Test
{
public:
    Profile06_Checker_UT()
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

    std::vector<uint8_t> protectedValidBuffer = {0x77, 0x4D, 0x00, 0x0A, 0x00, 'd', 'u', 'm', 'm', 'y'};
    std::unique_ptr<Checker> checker{nullptr};
};

/// @addtogroup E2E_UT_Profile06_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with correct header length**
///
/// **Test Steps**
///  1. Call getE2EHeaderLength.
///
/// **Expected Result**
///  E2E Check function shall have the size of the header equal to its correct value.
///
/// @endverbatim
TEST_F(Profile06_Checker_UT, CorrectHeaderLength)
{
    const std::size_t expectedHeaderLength = 5;
    std::size_t checkerHeaderLength        = checker->getE2EHeaderLength();
    EXPECT_EQ(checkerHeaderLength, expectedHeaderLength);
}

/// @addtogroup E2E_UT_Profile06_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with incorrect e2e-protection header values**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check function verifies the input values in the header and returns the kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00430]}
// @ID{[PRS_E2E_00431]}
TEST_F(Profile06_Checker_UT, CheckVerifyInputs)
{
    std::size_t dummyLen = 42;

    e2eResult result = checker->check(nullptr, dummyLen, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);

    std::uint8_t buf[2];

    result = checker->check(buf, cfgValid.minDataLength / 8 - 1, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);

    result = checker->check(buf, cfgValid.maxDataLength / 8 + 1, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile06_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function in case a null data with length 0 is given**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns kNoNewData.
///
/// @endverbatim
// @ID{[PRS_E2E_00431]}
TEST_F(Profile06_Checker_UT, CheckNoNewData)
{
    e2eResult result = checker->check(nullptr, 0, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kNoNewData);
}

/// @addtogroup E2E_UT_Profile06_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with wrong CRC provided**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns kError status after performing the check with the wrong value of CRC.
///
/// @endverbatim
// @ID{[PRS_E2E_00420]}
// @ID{[PRS_E2E_00427]}
// @ID{[PRS_E2E_00434]}
// @ID{[PRS_E2E_00436]}
TEST_F(Profile06_Checker_UT, CheckWrongCrc)
{
    std::vector<uint8_t> buf{0x12, 0x34, 0x00, 0x0A, 0x00, '1', '2', '3', '4', '5'};
    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile06_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with wrong buffer length provided**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns kError status after performing the check with the wrong length of the buffer.
///
/// @endverbatim
// @ID{[PRS_E2E_00432]}
// @ID{[PRS_E2E_00436]}
TEST_F(Profile06_Checker_UT, CheckWrongLength)
{
    std::vector<uint8_t> buf{0x98, 0xD5, 0x00, 0x00, 0x00, 'd', 'u', 'm', 'm', 'y'};
    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile06_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with wrong data sequence provided**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns kWrongSequence status after performing the check with the wrong sequence of data due to counter
///  jump changed more than the allowed delta.
///
/// @endverbatim
// @ID{[PRS_E2E_00433]}
// @ID{[PRS_E2E_00436]}
TEST_F(Profile06_Checker_UT, CheckWrongSequence)
{
    checkFirstSample();

    std::vector<uint8_t> buf{0x78, 0x20, 0x00, 0x0A, 0x04, 'd', 'u', 'm', 'm', 'y'};
    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kWrongSequence);
}

/// @addtogroup E2E_UT_Profile06_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with repeated counter provided**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns kRepeated status after performing the check with repeated counter.
///
/// @endverbatim
// @ID{[PRS_E2E_00433]}
// @ID{[PRS_E2E_00436]}
TEST_F(Profile06_Checker_UT, CheckRepeated)
{
    checkFirstSample();

    e2eResult result = checker->check(protectedValidBuffer.data(), protectedValidBuffer.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kRepeated);
}

/// @addtogroup E2E_UT_Profile06_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function performs the check correctly**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00420]}
// @ID{[PRS_E2E_00427]}
// @ID{[PRS_E2E_00430]}
// @ID{[PRS_E2E_00431]}
// @ID{[PRS_E2E_00432]}
// @ID{[PRS_E2E_00433]}
// @ID{[PRS_E2E_00434]}
// @ID{[PRS_E2E_00436]}
// @ID{[PRS_E2E_00479]}
TEST_F(Profile06_Checker_UT, CheckOkSomeLost)
{
    checkFirstSample();

    std::vector<uint8_t> buf{0xf8, 0xeb, 0x00, 0x0a, 0x02, 'd', 'u', 'm', 'm', 'y'};
    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile06_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function performs the check correctly**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00322]}
// @ID{[PRS_E2E_EXT_00323_00001]}
// @ID{[PRS_E2E_00420]}
// @ID{[PRS_E2E_00427]}
// @ID{[PRS_E2E_00430]}
// @ID{[PRS_E2E_00431]}
// @ID{[PRS_E2E_00432]}
// @ID{[PRS_E2E_00433]}
// @ID{[PRS_E2E_00434]}
// @ID{[PRS_E2E_00436]}
// @ID{[PRS_E2E_00479]}
TEST_F(Profile06_Checker_UT, CheckOk)
{
    checkFirstSample();

    std::vector<uint8_t> buf{0x30, 0x9e, 0x00, 0x0a, 0x01, 'd', 'u', 'm', 'm', 'y'};
    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
}

/// @addtogroup E2E_UT_Profile06_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function performs the check with offset correctly**
///
/// **Test Steps**
///  1. Set offset.
///  2. Call check.
///
/// **Expected Result**
///  E2E Check returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00420]}
// @ID{[PRS_E2E_00427]}
// @ID{[PRS_E2E_00430]}
// @ID{[PRS_E2E_00431]}
// @ID{[PRS_E2E_00432]}
// @ID{[PRS_E2E_00433]}
// @ID{[PRS_E2E_00434]}
// @ID{[PRS_E2E_00470]}
// @ID{[PRS_E2E_00479]}
TEST_F(Profile06_Checker_UT, TestSetOffset)
{
    std::vector<uint8_t> buf = {'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0x66, 0xFA, 0, 18, 0, 'd', 'u', 'm', 'm', 'y'};
    checker->setOffset(8);

    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile06_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check functions for method communication**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00322]}
// @ID{[SWS_CM_EXT_90411]}
TEST_F(Profile06_Checker_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer{0x00, 0x00, 0x00, 0x00, 0x00, 'd', 'u', 'm', 'm', 'y'};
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

/// @addtogroup E2E_UT_Profile06_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E check function returns status of type InternalProfileCheckStatus**
///
/// **Test Steps**
///  1. Use decltype and declval to check the type of the profile06::Checker::check().checkStatus.
///
/// **Expected Result**
///  The profile06::Checker::check().checkStatus type is InternalProfileCheckStatus.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_90413]}
TEST_F(Profile06_Checker_UT, CheckCheckerStatusReturnType)
{
    EXPECT_TRUE(
        (std::is_same<decltype(std::declval<com::e2e::profile06::Checker>().check(nullptr, 0, nullptr, 0).checkStatus),
                      InternalProfileCheckStatus>::value));
}

/// @addtogroup E2E_UT_Profile06_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: InternalProfileCheckStatus has values mentioned in the requirement PRS_E2E_00592**
///
/// **Test Steps**
///  1. Use static_cast<void> for all InternalProfileCheckStatus values mentioned in the requirement.
///
/// **Expected Result**
///  Code compiles as we are static casting existing enum values.
///
/// @endverbatim
// @ID{[PRS_E2E_00592]}
// @ID{[SWS_CM_EXT_90413]}
TEST_F(Profile06_Checker_UT, CheckInternalProfileCheckStatusEnumValuesExist)
{
    static_cast<void>(InternalProfileCheckStatus::kOk);
    static_cast<void>(InternalProfileCheckStatus::kRepeated);
    static_cast<void>(InternalProfileCheckStatus::kWrongSequence);
    static_cast<void>(InternalProfileCheckStatus::kError);
    static_cast<void>(InternalProfileCheckStatus::kNoNewData);
}

} // namespace testing
} // namespace profile06
} // namespace e2e
} // namespace com
