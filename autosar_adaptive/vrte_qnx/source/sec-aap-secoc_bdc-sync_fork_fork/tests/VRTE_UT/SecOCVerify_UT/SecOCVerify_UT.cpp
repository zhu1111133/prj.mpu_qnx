//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <memory>
#include <stdlib.h>
#include <string>
#include <unordered_map>
#define private public
#include "secoc/SecOCUtils.hpp"
#include "secoc/SecOCVerify.hpp"
#undef private
#include "FVMImplMock.hpp"

#include "SecOCMACStub.cpp"
#include <gmock/gmock.h> //This is a standard header file required to utilize gtest features.
#include <gtest/gtest.h> //This is a standard header file required to utilize gmock features.
#include <memory>

/// @defgroup  SecOCVerifyUnitTest Unit Test of SecOCVerify
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SecOCVerify_UT
///      :id: TS_SecOCVerify_UT
///      :status: accepted
///      :tests: PRS_SECOC_00303,PRS_SECOC_00304,PRS_SECOC_00305,PRS_SECOC_00306,
///              PRS_SECOC_00307,PRS_SECOC_00309,PRS_SECOC_00312,SWS_CM_11277_impl
///
///      **Test Scope**
///
///          This unit test case is to verify the functionality of SecOCVerify class and its methods
///          in case of authentication build and verification retry attempt counters feature/
///          requirements This Doxygen test specification is not applicable for all cases in verify
///          Because of the fact that some test cases in this class had to be linked
///          As part of and in scope of feature 1583 only, other cases within SecOCVerify remain
///          untouched
///
///      **Test Design**
///
///          Entire SecOCVerify.hpp and cpp file is treated as a unit and Unit testing is carried
///          out. These are tested with GTest SecOCUtils considered part of the unit. uses Mocks for
///          SecOCMac and FVMDummy
///
///      **Test cases**
///
///      .. doxygengroup:: SecOCVerify_Unit_Test_Cases
///         :project: sec-aap-secoc
///
/// @endverbatim
/// @}

using namespace bosch::vrte::sec::secoc;
using namespace ara::com::secoc;
using ::testing::Gt;
using ::testing::Lt;
using ::testing::NiceMock;
using ::testing::Return;
using ::testing::SetArgReferee;
using namespace std;

/*
 * Fixture class of SecOCVerify to mock mapShmToDaemon
 *
 */
class SecOCVerify_UT : public ::testing::Test
{
public:
    std::shared_ptr<SecOCMacMock> mSecOCMac;
    std::shared_ptr<SecOCVerify> mSecOCVerify;
    std::unique_ptr<NiceMock<FVMImplMock>> mFvmImplMock;

    std::uint16_t TestData_AuthenticationBuildAttempts = 1;
    std::uint16_t TestData_VerifyAttempts = 1;

    VerifyCfg mVerifyCfg_25{{0x0025, 64, 0, 64, 8},
                            TestData_AuthenticationBuildAttempts,
                            TestData_VerifyAttempts};
    VerifyCfg mVerifyCfg_26{{0x0026, 64, 0, 64, 8},
                            TestData_AuthenticationBuildAttempts,
                            TestData_VerifyAttempts};
    VerifyCfg mVerifyCfg_27{{0x0027, 64, 0, 64, 8},
                            TestData_AuthenticationBuildAttempts,
                            TestData_VerifyAttempts};
    VerifyCfg mVerifyCfg_28{{0x0028, 0, 2, 64, 0},
                            TestData_AuthenticationBuildAttempts,
                            TestData_VerifyAttempts};

    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};
    uint16_t buildAttempts = 10;

protected:
    SecOCVerify_UT()
    {
        // Initialize all basic and common inputs for test class. Or DoNothing.
        // This constructor is optional.
        mSecOCVerify = std::make_shared<SecOCVerify>(mVerifyCfg_25, csmMac);
        mFvmImplMock = std::make_unique<NiceMock<FVMImplMock>>();
        mSecOCMac = std::make_shared<SecOCMacMock>();
    }

    void SetUp()
    {
        // It is called before each test method begins.
    }

    void TearDown()
    {
        // It is called after each test method completes.
    }

    virtual ~SecOCVerify_UT()
    {
        // all pointers are smart
    }
};

namespace testing
{
namespace SecOCVerify_UT
{
TEST_F(SecOCVerify_UT, Constructor_Success_ExplicitCryptoProvider)
{
    VerifyCfg authCfg{{0x0025, 64, 0, 64, 8}, 1, 1};

    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

    SecOCVerify secocVerify{authCfg, csmMac};

    ASSERT_TRUE(secocVerify);
}

TEST_F(SecOCVerify_UT, Constructor_Success_ImplicitCryptoProvider)
{
    VerifyCfg authCfg{{0x0025, 64, 0, 64, 8}, 1, 1};

    ara::core::InstanceSpecifier keySlot{"aes128/symKey"};
    ara::core::String algorithm{"CMAC/AES-128"};

    SecOCVerify secocVerify{authCfg, algorithm, keySlot};

    ASSERT_TRUE(secocVerify);
}

TEST_F(SecOCVerify_UT, Constructor_BuildAttemptsZero)
{
    VerifyCfg authCfg{{0x0025, 64, 0, 64, 8}, 0, 1};

    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

    SecOCVerify secocVerify{authCfg, csmMac};

    ASSERT_TRUE(secocVerify);
}


TEST_F(SecOCVerify_UT, Constructor_VerifyAttemptsZero)
{
    VerifyCfg authCfg{{0x0025, 64, 0, 64, 8}, 1, 0};

    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

    SecOCVerify secocVerify{authCfg, csmMac};

    ASSERT_TRUE(secocVerify);
}

TEST_F(SecOCVerify_UT, Constructor_Failure)
{
    VerifyCfg authCfg{{0x0025, 136, 0, 64, 8}, 1, 1};

    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

    SecOCVerify secocVerify{authCfg, csmMac};

    ASSERT_FALSE(secocVerify);
}

TEST_F(SecOCVerify_UT, SecOCGetAuthenticationLen_Succcess)
{
    uint16_t expectedValue = 9;

    mSecOCVerify = std::make_shared<SecOCVerify>(mVerifyCfg_27, csmMac);
    auto retVal = mSecOCVerify->SecOCGetAuthenticationLen();

    EXPECT_EQ(retVal, expectedValue);
}

TEST_F(SecOCVerify_UT, SecOCVerifyMessage_FVMError)
{
    uint8_t pSecuredMsg[20];
    uint32_t securedMsgLength = 20;

    SecOcStatusResult retVal;
    SecOcStatusResult expectedResult = SecOcStatusResult::kSecOcFreshnessFailure;
    auto FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(
        SecOcFvmErrc::kFVInitializeFailed); // there is differentiation between recoverable and non
                                            // recoverable

    EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(FVMretvalue));

    mSecOCVerify = std::make_shared<SecOCVerify>(mVerifyCfg_25, csmMac);
    retVal = mSecOCVerify->SecOCVerifyMessage(pSecuredMsg, securedMsgLength);
    EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCVerifyMessage_MACError)
{
    uint8_t pSecuredMsg[20];
    uint32_t securedMsgLength = 20;

    SecOcStatusResult retVal;
    SecOcStatusResult expectedResult = SecOcStatusResult::kSecOcVerificationFailure;
    FVContainer fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
    auto FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
    SecOcStatusResult retcmac = SecOcStatusResult::kSecOcVerificationFailure;

    EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(FVMretvalue));
    EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC(testing::_, testing::_))
        .Times(1)
        .WillOnce(testing::Return(retcmac));

    mSecOCVerify = std::make_shared<SecOCVerify>(mVerifyCfg_25, csmMac);
    retVal = mSecOCVerify->SecOCVerifyMessage(pSecuredMsg, securedMsgLength);
    EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCVerifyMessage_VerifySuccess)
{
    uint8_t pSecuredMsg[20];
    uint32_t securedMsgLength = 20;

    SecOcStatusResult retVal;
    SecOcStatusResult expectedResult = SecOcStatusResult::kSecOcVerificationSuccess;
    FVContainer fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
    auto FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
    SecOcStatusResult retcmac = SecOcStatusResult::kSecOcVerificationSuccess;

    EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(FVMretvalue));
    EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC(testing::_, testing::_))
        .Times(1)
        .WillOnce(testing::Return(retcmac));

    mSecOCVerify = std::make_shared<SecOCVerify>(mVerifyCfg_25, csmMac);
    retVal = mSecOCVerify->SecOCVerifyMessage(pSecuredMsg, securedMsgLength);
    EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCVerifyMessage_NoTruncation_Success)
{
    uint8_t pSecuredMsg[30];
    uint32_t securedMsgLength = 30;

    SecOcStatusResult retVal;
    SecOcStatusResult expectedResult = SecOcStatusResult::kSecOcVerificationSuccess;
    FVContainer fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
    auto FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
    SecOcStatusResult retcmac = SecOcStatusResult::kSecOcVerificationSuccess;

    EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(FVMretvalue));
    EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC(testing::_, testing::_))
        .Times(1)
        .WillOnce(testing::Return(retcmac));

    mSecOCVerify = std::make_shared<SecOCVerify>(mVerifyCfg_28, csmMac);
    retVal = mSecOCVerify->SecOCVerifyMessage(pSecuredMsg, securedMsgLength);
    EXPECT_EQ(retVal, expectedResult);
}

//========================= test cases for build and verification counter  feature 1583 =====

/// @addtogroup SecOCVerify_Unit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SecOCVerifyMessage_RecoverableErrorFVM**
///      :tests: PRS_SECOC_00303,PRS_SECOC_00303,PRS_SECOC_00307
///
///        Verify handling of recoverable erros returned from FVM during call of SecOCVerifyMessage
/// =========================================================================================
/// ============================== Test Step Description Result
/// =========================================================================================
/// =========================================================================================
///     1  Initialize a SecOCAuthenticatorCfg map with valid config
///     2  Force FVM Mock to return kFVNotAvailable (recoverable error)
///
/// =========================================================================================
/// =========================================================================================
///
/// @endverbatim
/// @}

// for PRS_SecOc_00305, also PRS_SECOC_00303 also PRS_SECOC_00307
TEST_F(SecOCVerify_UT, SecOCVerifyMessage_RecoverableErrorFVM)
{
    uint8_t pSecuredMsg[20];
    uint32_t securedMsgLength = 20;

    SecOcStatusResult retVal;
    SecOcStatusResult expectedResult = SecOcStatusResult::kSecOcAuthenticationBuildFailure;
    auto FVMretvalue =
        ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVNotAvailable);

    std::uint16_t LocalTestData_AuthenticationBuildAttempts = 10;
    std::uint16_t LocalTestData_VerifyAttempts = 8;

    VerifyCfg verifyCfg{{0x0025, 64, 0, 64, 8},
                        LocalTestData_AuthenticationBuildAttempts,
                        LocalTestData_VerifyAttempts};
    ON_CALL(*mFvmImplMock, GetRxFreshness).WillByDefault(Return(FVMretvalue));
    EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_))
        .Times(LocalTestData_AuthenticationBuildAttempts)
        .WillRepeatedly(Return(FVMretvalue));
    // no call to verify , hence expect times 0
    EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC)
        .Times(0); // PRS_SECOC_00303 no attempt shall be made to authentication when If the query
                   // of the freshness value for the received PDU does not return a result

    mSecOCVerify = std::make_shared<SecOCVerify>(verifyCfg, csmMac);
    retVal = mSecOCVerify->SecOCVerifyMessage(pSecuredMsg, securedMsgLength);
    EXPECT_EQ(retVal, expectedResult);
}

/// @addtogroup SecOCVerify_Unit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SecOCVerifyMessage_NonRecoverableErrorFVM**
///      :tests: PRS_SECOC_00312
///
///        Verify handling of non-recoverable erros returned from FVM during call of
///        SecOCVerifyMessage
/// ===========================================================================================
/// ============================== Test Step Description Result================================
/// ===========================================================================================
/// ===========================================================================================
///     1     Initialize a SecOCAuthenticatorCfg map with valid config
///     2     Force FVM Mock to return kFVInitializeFailed (non-recoverable error)
///
/// ===========================================================================================
/// ===========================================================================================
///
/// @endverbatim
/// @}

// for PRS_SECOC_00312
TEST_F(SecOCVerify_UT, SecOCVerifyMessage_NonRecoverableErrorFVM)
{
    uint8_t pSecuredMsg[20];
    uint32_t securedMsgLength = 20;

    SecOcStatusResult retVal;
    SecOcStatusResult expectedResult = SecOcStatusResult::kSecOcFreshnessFailure;
    auto FVMretvalue =
        ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVInitializeFailed);

    std::uint16_t LocalTestData_AuthenticationBuildAttempts = 10;
    std::uint16_t LocalTestData_VerifyAttempts = 8;
    VerifyCfg verifyCfg{{0x0025, 64, 0, 64, 8},
                        LocalTestData_AuthenticationBuildAttempts,
                        LocalTestData_VerifyAttempts};

    ON_CALL(*mFvmImplMock, GetRxFreshness).WillByDefault(Return(FVMretvalue));
    EXPECT_CALL(
        *mFvmImplMock,
        GetRxFreshness(testing::_, testing::_, AllOf(Gt(-1), Lt(LocalTestData_VerifyAttempts))))
        .Times(LocalTestData_VerifyAttempts)
        .WillRepeatedly(Return(FVMretvalue)); //
    // no call to verify , hence expect times 0
    EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC)
        .Times(0); // PRS_SECOC_00303 no attempt shall be made to authentication when If the query
                   // of the freshness value for the received PDU does not return a result

    mSecOCVerify = std::make_shared<SecOCVerify>(verifyCfg, csmMac);
    retVal = mSecOCVerify->SecOCVerifyMessage(pSecuredMsg, securedMsgLength);
    EXPECT_EQ(retVal, expectedResult);
}

/// @addtogroup SecOCVerify_Unit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SecOCVerifyMessage_NonExistingKey**
///      :tests: PRS_SECOC_00309
///
///        Verify retries based on Authentication build counter and verification attempt counter
///        when Non exisiting key is configured
/// ===========================================================================================
/// ============================== Test Step Description Result ==
/// ===========================================================================================
/// ===========================================================================================
///     1   Initialize a VerifyCfg map with valid config
///     2   In case of Non Exisiting key, SecOCMac overloaded boolean operator returns false
///         Hence force it to return false using Fake/Mock
///
/// ===========================================================================================
/// ===========================================================================================
///
/// @endverbatim
/// @}
TEST_F(SecOCVerify_UT, SecOCVerifyMessage_NonRecoverableError_VectorOfFreshnessValueToSmall)
{
    uint8_t pSecuredMsg[20];
    uint32_t securedMsgLength = 20;

    SecOcStatusResult retVal;
    SecOcStatusResult expectedResult = SecOcStatusResult::kSecOcFreshnessFailure;
    FVContainer fvc{64U, {0x18U, 0x2DU}};
    auto FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);

    std::uint16_t LocalTestData_AuthenticationBuildAttempts = 10;
    std::uint16_t LocalTestData_VerifyAttempts = 8;
    VerifyCfg verifyCfg{{0x0025, 64, 0, 64, 8},
                        LocalTestData_AuthenticationBuildAttempts,
                        LocalTestData_VerifyAttempts};

    EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_))
        .WillRepeatedly(Return(FVMretvalue));

    mSecOCVerify = std::make_shared<SecOCVerify>(verifyCfg, csmMac);
    retVal = mSecOCVerify->SecOCVerifyMessage(pSecuredMsg, securedMsgLength);
    EXPECT_EQ(retVal, expectedResult);
}

// for PRS_SECOC_00309
TEST_F(SecOCVerify_UT, SecOCVerifyMessage_NonExistingKey)
{
    uint8_t pSecuredMsg[20];
    uint32_t securedMsgLength = 20;

    SecOcStatusResult retVal;
    SecOcStatusResult expectedResult = SecOcStatusResult::kSecOcVerificationFailure;

    std::uint16_t LocalTestData_AuthenticationBuildAttempts = 10;
    std::uint16_t LocalTestData_VerifyAttempts = 10;

    VerifyCfg verifyCfg = {{0x0025, 64, 0, 64, 8},
                           LocalTestData_AuthenticationBuildAttempts,
                           LocalTestData_VerifyAttempts};
    mSecOCVerify = std::make_shared<SecOCVerify>(verifyCfg, csmMac);

    // success of FVM call is precondition for failure due to wrongly configured keys
    FVContainer fvc{64U, {0x18U, 0x2DU, 0xD0U, 0x66U, 0xB4U, 0xFBU, 0x04U, 0xBDU}};
    auto FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);

    // equivalent to ON_CALL(*local_SecOCMac, BracketOp).WillByDefault(Return(false));
    mSecOCMac->SetMockedBoolOperator(false);

    EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_))
        .Times(0); // todo : this is not important here , also not necessary to call this when
                   // key configured is wrong

    retVal = mSecOCVerify->SecOCVerifyMessage(pSecuredMsg, securedMsgLength);
    EXPECT_EQ(retVal, expectedResult);
}

/// @addtogroup SecOCVerify_Unit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SecOCVerifyMessage_VerificationCounter_Reaches_MaxValue**
///      :tests: PRS_SECOC_00309 , PRS_SECOC_00306
///
///        To verify the return of SecOCVerifyMessage when verify attempt counter reaches max
///        value
/// ==========================================================================================
/// ============================== Test Step Description Result
/// ==========================================================================================
/// ==========================================================================================
///     1  Initialize a VerifyCfg map with valid config and verify counter to a value say 10
///     2  SecOCVerifyMAC Mock forced to return kSecOcVerificationFailure
///
/// ==========================================================================================
/// ==========================================================================================
///
/// @endverbatim
/// @}

// for PRS_SECOC_00309, PRS_SECOC_00306
TEST_F(SecOCVerify_UT, SecOCVerifyMessage_VerificationCounter_Reaches_MaxValue)
{
    uint8_t pSecuredMsg[20];
    uint32_t securedMsgLength = 20;

    SecOcStatusResult retVal;
    SecOcStatusResult expectedResult = SecOcStatusResult::kSecOcVerificationFailure;

    // success of FVM call is precondition for failure due to wrongly configured keys
    FVContainer fvc{64U, {0x18U, 0x2DU, 0xD0U, 0x66U, 0xB4U, 0xFBU, 0x04U, 0xBDU}};
    auto FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);

    ON_CALL(*mFvmImplMock, GetRxFreshness).WillByDefault(Return(FVMretvalue));

    ON_CALL(*mSecOCMac, SecOCVerifyMAC)
        .WillByDefault(Return(SecOcStatusResult::kSecOcVerificationFailure));

    std::uint16_t LocalTestData_AuthenticationBuildAttempts = 10;
    std::uint16_t LocalTestData_VerifyAttempts = 8;
    VerifyCfg verifyCfg = {{0x0025, 64, 0, 64, 8},
                           LocalTestData_AuthenticationBuildAttempts,
                           LocalTestData_VerifyAttempts};

    EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_))
        .Times(1)
        .WillRepeatedly(Return(FVMretvalue)); // todo : this is not important here

    EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC(testing::_, testing::_))
        .Times(1)
        .WillRepeatedly(testing::Return(SecOcStatusResult::kSecOcVerificationFailure));

    mSecOCVerify = std::make_shared<SecOCVerify>(verifyCfg, csmMac);
    retVal = mSecOCVerify->SecOCVerifyMessage(pSecuredMsg, securedMsgLength);
    EXPECT_EQ(retVal, expectedResult);
}

} // namespace SecOCVerify_UT
} // namespace testing

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
