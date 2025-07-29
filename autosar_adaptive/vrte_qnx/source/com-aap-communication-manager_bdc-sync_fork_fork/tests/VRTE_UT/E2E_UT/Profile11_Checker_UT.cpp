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
#include "Profile11_Checker.cpp"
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
using E2ECheckStatus = ::com::e2e::InternalProfileCheckStatus;
using e2eResult      = ::com::e2e::InternalResult;

/// @defgroup E2E_UT_Profile11_Checker_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile11_Checker_UT
///     :id: TS_UT_E2E_Profile11_Checker
///     :status: accepted
///     :tests: PRS_E2E_00322, PRS_E2E_EXT_00323_00001, PRS_E2E_00508, PRS_E2E_00513, PRS_E2E_00516, PRS_E2E_00517,
///             PRS_E2E_00518, PRS_E2E_00519, PRS_E2E_00521, PRS_E2E_00540,
///             PRS_E2E_00541, PRS_E2E_00582, PRS_E2E_00583, PRS_E2E_00594,
///             PRS_E2E_00662, SWS_CM_EXT_90411, SWS_CM_EXT_90413, SC_COM_E2E
///     :tags: test_req_based
///
///      **Test Scope**
///
///         Testing checker functionality of E2E Profile11.
///
///      **Test Design**
///
///         Check the checker function of E2E Profile11.
///
///         .. doxygengroup:: E2E_UT_Profile11_Checker_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class Profile11_Checker_UT : public ::testing::Test
{
public:
    Profile11_Checker_UT()
    {
        checker       = std::make_unique<Checker>(cfgValid);
        checkerNibble = std::make_unique<Checker>(cfgValidNibble);
    }

    // If the received header values are valid but the delta counter is not,
    // we shouldn't return kWrongSequence or kRepeated for the first sample.
    void checkFirstSample()
    {
        e2eResult result = checker->check(protectedValidBuffer.data(), protectedValidBuffer.size(), nullptr, 0);
        EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    }

    void checkFirstSampleNibble()
    {
        e2eResult result = checkerNibble->check(protectedValidBufferNibble.data(),
                                                protectedValidBufferNibble.size(),
                                                nullptr,
                                                0);
        EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    }

    std::vector<uint8_t> protectedValidBuffer       = {0x23, 0x00, 0x00, 0x00, 0x00, '1', '2', '3'};
    std::vector<uint8_t> protectedValidBufferNibble = {0xC5, 0x10, 0x00, 0x00, 0x00, '1', '2', '3'};

    std::unique_ptr<Checker> checker{nullptr};
    std::unique_ptr<Checker> checkerNibble{nullptr};
};

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with correct header length**
///
/// **Test Steps**
///  1. Call getE2EHeaderLength.
///
/// **Expected Result**
///  E2E Check function shall have headers' size equal to its correct values.
///
/// @endverbatim
TEST_F(Profile11_Checker_UT, CorrectHeaderLengthDataIdBoth)
{
    const std::size_t expectedHeaderLength = 2;
    std::size_t checkerHeaderLength        = checker->getE2EHeaderLength();
    EXPECT_EQ(checkerHeaderLength, expectedHeaderLength);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with incorrect e2e-protection header values**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  The check function returns the correct error depending on the input.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00323_00001]}
// @ID{[PRS_E2E_00516]}
// @ID{[PRS_E2E_00517]}
TEST_F(Profile11_Checker_UT, CheckVerifyInputs)
{
    std::size_t dummyLen = 0x40;

    e2eResult result = checker->check(nullptr, 0, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kNoNewData);

    result = checker->check(nullptr, dummyLen, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);

    std::uint8_t buf[2];
    result = checker->check(buf, 0, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);

    result = checker->check(buf, cfgValid.dataLength / 8 - 1, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);

    result = checker->check(buf, cfgValid.dataLength / 8 + 1, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with DATAID_BOTH and null buffer provided**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check function shall return the kNoNewData status in case a null data with length 0 is given.
///
/// @endverbatim
// @ID{[PRS_E2E_00521]}
TEST_F(Profile11_Checker_UT, CheckNoNewData)
{
    e2eResult result = checker->check(nullptr, 0, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kNoNewData);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with DATAID_BOTH and invalid received counter**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns kError status after performing the check with a received counter that is bigger than 0x0E.
///
/// @endverbatim
TEST_F(Profile11_Checker_UT, CheckInvalidReceivedCounterDataIdBoth)
{
    std::vector<uint8_t> buf{0xEC, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check crc verification fail**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check status is equal to kError.
///
/// @endverbatim
// @ID{[PRS_E2E_00508]}
// @ID{[PRS_E2E_00519]}
// @ID{[PRS_E2E_00521]}
TEST_F(Profile11_Checker_UT, CheckWrongCrc)
{
    std::vector<uint8_t> buf = protectedValidBuffer;

    // Modify crc byte
    buf[0] = static_cast<uint8_t>(~buf[0]);

    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);

    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with DATAID_NIBBLE and wrong data nibble provided**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns kError status after performing the check with the wrong nibble value in buffer.
///
/// @endverbatim
// @ID{[PRS_E2E_00521]}
// @ID{[PRS_E2E_00582]}
TEST_F(Profile11_Checker_UT, CheckWrongNibbleDataIdNibble)
{
    std::vector<uint8_t> buf{0x01, 0x7D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    e2eResult result = checkerNibble->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with DATAID_BOTH and wrong data sequence provided**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns kWrongSequence status after performing the check with the wrong sequence of data due to counter
///  jump changed more than the allowed delta.
///
/// @endverbatim
// @ID{[PRS_E2E_00518]}
// @ID{[PRS_E2E_00521]}
TEST_F(Profile11_Checker_UT, CheckkWrongSequenceDataIdBoth)
{
    checkFirstSample();

    std::vector<uint8_t> buf{0xc4, 0x03, 0x00, 0x00, 0x00, '1', '2', '3'};
    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kWrongSequence);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with DATAID_NIBBLE and wrong data sequence provided**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns kWrongSequence status after performing the check with the wrong sequence of data due to counter
///  jump changed more than the allowed delta.
///
/// @endverbatim
// @ID{[PRS_E2E_00518]}
// @ID{[PRS_E2E_00521]}
TEST_F(Profile11_Checker_UT, CheckkWrongSequenceDataIdNibble)
{
    checkFirstSampleNibble();

    std::vector<uint8_t> buf{0x22, 0x13, 0x00, 0x00, 0x00, '1', '2', '3'};
    e2eResult result = checkerNibble->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kWrongSequence);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with DATAID_BOTH and repeated counter provided**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns kRepeated status after performing the check with repeated counter.
///
/// @endverbatim
// @ID{[PRS_E2E_00518]}
// @ID{[PRS_E2E_00521]}
TEST_F(Profile11_Checker_UT, CheckkRepeteadDataIdBoth)
{
    checkFirstSample();

    e2eResult result = checker->check(protectedValidBuffer.data(), protectedValidBuffer.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kRepeated);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with DATAID_NIBBLE and repeated counter provided**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns kRepeated status after performing the check with repeated counter.
///
/// @endverbatim
// @ID{[PRS_E2E_00518]}
// @ID{[PRS_E2E_00521]}
TEST_F(Profile11_Checker_UT, CheckkRepeteadDataIdNibble)
{
    checkFirstSampleNibble();

    e2eResult result = checkerNibble->check(protectedValidBufferNibble.data(),
                                            protectedValidBufferNibble.size(),
                                            nullptr,
                                            0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kRepeated);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with DATAID_BOTH**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns the kok status
///
/// @endverbatim
// @ID{[PRS_E2E_00322]}
// @ID{[PRS_E2E_00508]}
// @ID{[PRS_E2E_00513]}
// @ID{[PRS_E2E_00516]}
// @ID{[PRS_E2E_00518]}
// @ID{[PRS_E2E_00519]}
// @ID{[PRS_E2E_00521]}
// @ID{[PRS_E2E_00540]}
// @ID{[PRS_E2E_00583]}
TEST_F(Profile11_Checker_UT, CheckkOkSomeLostDataIdBoth)
{
    checkFirstSample();

    std::vector<uint8_t> buf{0x99, 0x02, 0x00, 0x00, 0x00, '1', '2', '3'};
    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with DATAID_NIBBLE**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00508]}
// @ID{[PRS_E2E_00513]}
// @ID{[PRS_E2E_00516]}
// @ID{[PRS_E2E_00518]}
// @ID{[PRS_E2E_00519]}
// @ID{[PRS_E2E_00521]}
// @ID{[PRS_E2E_00541]}
// @ID{[PRS_E2E_00582]}
// @ID{[PRS_E2E_00583]}
TEST_F(Profile11_Checker_UT, CheckkOkSomeLostDataIdNibble)
{
    checkFirstSampleNibble();

    std::vector<uint8_t> buf{0x7f, 0x12, 0x00, 0x00, 0x00, '1', '2', '3'};
    e2eResult result = checkerNibble->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with DATAID_BOTH**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00508]}
// @ID{[PRS_E2E_00513]}
// @ID{[PRS_E2E_00516]}
// @ID{[PRS_E2E_00518]}
// @ID{[PRS_E2E_00519]}
// @ID{[PRS_E2E_00521]}
// @ID{[PRS_E2E_00540]}
// @ID{[PRS_E2E_00583]}
TEST_F(Profile11_Checker_UT, CheckkOkDataIdBoth)
{
    checkFirstSample();

    std::vector<uint8_t> buf{0x7e, 0x01, 0x00, 0x00, 0x00, '1', '2', '3'};
    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with DATAID_NIBBLE**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00508]}
// @ID{[PRS_E2E_00513]}
// @ID{[PRS_E2E_00516]}
// @ID{[PRS_E2E_00518]}
// @ID{[PRS_E2E_00519]}
// @ID{[PRS_E2E_00521]}
// @ID{[PRS_E2E_00541]}
// @ID{[PRS_E2E_00582]}
// @ID{[PRS_E2E_00583]}
TEST_F(Profile11_Checker_UT, CheckkOkDataIdNibble)
{
    checkFirstSampleNibble();

    std::vector<uint8_t> buf{0x98, 0x11, 0x00, 0x00, 0x00, '1', '2', '3'};
    e2eResult result = checkerNibble->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with max length of data**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check function returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00508]}
// @ID{[PRS_E2E_00513]}
// @ID{[PRS_E2E_00516]}
// @ID{[PRS_E2E_00518]}
// @ID{[PRS_E2E_00519]}
// @ID{[PRS_E2E_00540]}
// @ID{[PRS_E2E_00583]}
TEST_F(Profile11_Checker_UT, CheckMaxDataLengthMultipleOf8_DataIdBoth)
{
    std::vector<uint8_t> buf{0xBC, 0x00, 0x00, 0x00, 0x00, '1', '2', '3', 0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3',
                             0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3', 0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3'};
    checker->mConfig.dataLength = 32U;

    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with max length of data**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check function returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00508]}
// @ID{[PRS_E2E_00513]}
// @ID{[PRS_E2E_00516]}
// @ID{[PRS_E2E_00518]}
// @ID{[PRS_E2E_00519]}
// @ID{[PRS_E2E_00541]}
// @ID{[PRS_E2E_00582]}
// @ID{[PRS_E2E_00583]}
TEST_F(Profile11_Checker_UT, CheckMaxDataLengthMultipleOf8_DataIdNibble)
{
    std::vector<uint8_t> buf{0x13, 0x10, 0x00, 0x00, 0x00, '1', '2', '3', 0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3',
                             0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3', 0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3'};
    checkerNibble->mConfig.dataLength = 32U;

    e2eResult result = checkerNibble->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with DATAID_BOTH and offset**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00508]}
// @ID{[PRS_E2E_00513]}
// @ID{[PRS_E2E_00516]}
// @ID{[PRS_E2E_00518]}
// @ID{[PRS_E2E_00519]}
// @ID{[PRS_E2E_00540]}
// @ID{[PRS_E2E_00583]}
TEST_F(Profile11_Checker_UT, TestSetOffsetBoth)
{
    std::vector<uint8_t> buf = {'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0x5F, 0, 'd', 'u', 'm', 'm', 'y'};
    checker->setOffset(8);
    checker->mConfig.dataLength = 15U;

    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with DATAID_NIBBLE and offset**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00508]}
// @ID{[PRS_E2E_00513]}
// @ID{[PRS_E2E_00516]}
// @ID{[PRS_E2E_00518]}
// @ID{[PRS_E2E_00519]}
// @ID{[PRS_E2E_00541]}
// @ID{[PRS_E2E_00582]}
// @ID{[PRS_E2E_00583]}
TEST_F(Profile11_Checker_UT, TestSetOffsetNibble)
{
    std::vector<uint8_t> buf = {'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0x70, 0x10, 'd', 'u', 'm', 'm', 'y'};
    checkerNibble->setOffset(8);
    checkerNibble->mConfig.dataLength = 15U;

    e2eResult result = checkerNibble->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with offset and no payload**
///
/// **Test Steps**
///  1. Call check.
///
/// **Expected Result**
///  E2E Check returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_00508]}
// @ID{[PRS_E2E_00513]}
// @ID{[PRS_E2E_00516]}
// @ID{[PRS_E2E_00518]}
// @ID{[PRS_E2E_00519]}
// @ID{[PRS_E2E_00540]}
// @ID{[PRS_E2E_00583]}
TEST_F(Profile11_Checker_UT, TestSetOffsetWithNoPayload)
{
    std::vector<uint8_t> buf = {'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0x67};
    checker->setOffset(8);
    checker->mConfig.dataLength = 9U;

    e2eResult result = checker->check(buf.data(), buf.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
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
TEST_F(Profile11_Checker_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer = {0x00, 0x00, 0x00, 0x00, 0x00, '1', '2', '3'};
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

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check checkStatus of E2E check function**
///
/// **Test Steps**
///  1. Use decltype and declval to check the type of the profile11::Checker::check().checkStatus.
///
/// **Expected Result**
///  The profile11::Checker::check().checkStatus type is InternalProfileCheckStatus.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_90413]}
TEST_F(Profile11_Checker_UT, CheckCheckerStatusReturnType)
{
    EXPECT_TRUE(
        (std::is_same<decltype(std::declval<com::e2e::profile11::Checker>().check(nullptr, 0, nullptr, 0).checkStatus),
                      InternalProfileCheckStatus>::value));
}

/// @addtogroup E2E_UT_Profile11_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: InternalProfileCheckStatus has values mentioned in the requirement PRS_E2E_00594**
///
/// **Test Steps**
///  1. Use static_cast<void> for all InternalProfileCheckStatus values mentioned in the requirement.
///
/// **Expected Result**
///  Code compiles as we are static casting existing enum values.
///
/// @endverbatim
// @ID{[PRS_E2E_00594]}
// @ID{[SWS_CM_EXT_90413]}
TEST_F(Profile11_Checker_UT, CheckInternalProfileCheckStatusEnumValuesExist)
{
    static_cast<void>(InternalProfileCheckStatus::kOk);
    static_cast<void>(InternalProfileCheckStatus::kRepeated);
    static_cast<void>(InternalProfileCheckStatus::kWrongSequence);
    static_cast<void>(InternalProfileCheckStatus::kError);
    static_cast<void>(InternalProfileCheckStatus::kNoNewData);
}

} // namespace testing
} // namespace profile11
} // namespace e2e
} // namespace com
