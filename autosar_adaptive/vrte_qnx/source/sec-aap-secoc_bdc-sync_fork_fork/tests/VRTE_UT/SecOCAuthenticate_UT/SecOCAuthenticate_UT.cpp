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
#include "secoc/SecOCAuthenticate.hpp"
#undef private
#include "FVMImplMock.hpp"

#include "SecOCMACStub.cpp"

#include <gmock/gmock.h> //This is a standard header file required to utilize gtest features.
#include <gtest/gtest.h> //This is a standard header file required to utilize gmock features.

using namespace bosch::vrte::sec::secoc;
using namespace ara::com::secoc;
using ::testing::Return;
using ::testing::SetArgReferee;
using namespace std;

/// @brief Unit Test of class SecOCAuthenticate
///
/// @defgroup SecOCAuthenticate_Unit_Test SecOCAuthenticate Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: SecOCAuthenticate Unit Test
///      :id: TS_UNIT_SECOCAUTHENTICATE
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_SECOCAUTHENTICATE
///
///      **Test Scope**
///
///      | Verify the behaviour of SecOCAuthenticate. This tests all elements and methods of the
///      class.
///
///      **Test Design**
///
///      Google test with interfaces for class SecOCAuthenticate.
///
///      **Test Result Overview**
///
///      | Zero failed tests.
///
/// @endverbatim
class SecOCAuthenticateFixture : public ::testing::Test
{
public:
    std::shared_ptr<SecOCAuthenticate> pSecOCAuthenticate;
    std::shared_ptr<FVMImplMock> pFvmImplMock;
    std::shared_ptr<SecOCMacMock> pSecOCMacMock;
    SecOCCryptoCfg secocCryptoCfg;

    std::uint16_t TestData_AuthenticationBuildAttempts = 3;

    AuthCfg mAuthCfg_25{{0x0025, 64, 0, 64, 8}, TestData_AuthenticationBuildAttempts};
    AuthCfg mAuthCfg_26{{0x0026, 64, 0, 64, 8}, TestData_AuthenticationBuildAttempts};
    AuthCfg mAuthCfg_27{{0x0027, 64, 0, 64, 8}, TestData_AuthenticationBuildAttempts};

    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

protected:
    SecOCAuthenticateFixture()
    {
        // Initialize all basic and common inputs for test class. Or DoNothing.
        // This constructor is optional.
        pSecOCAuthenticate = std::make_unique<SecOCAuthenticate>(mAuthCfg_25, csmMac);
        pFvmImplMock = std::make_shared<FVMImplMock>();
        pSecOCMacMock = std::make_shared<SecOCMacMock>();
    }

    void SetUp()
    {
        // It is called before each test method begins.
    }

    void TearDown()
    {
        // It is called after each test method completes.
    }

    virtual ~SecOCAuthenticateFixture()
    {
        // all pointers are smart
    }
};

namespace testing
{
namespace SecOCAuthenticate_ut
{
TEST_F(SecOCAuthenticateFixture, Constructor_Success_ExplicitCryptoProvider)
{
    SecOCAuthenticate SecOCAuth{mAuthCfg_25, csmMac};

    ASSERT_TRUE(SecOCAuth);
}

TEST_F(SecOCAuthenticateFixture, Constructor_Success_ImplicitCryptoProvider)
{
    ara::core::InstanceSpecifier keySlot{"aes128/symKey"};
    ara::core::String algorithm{"CMAC/AES-128"};

    SecOCAuthenticate SecOCAuth{mAuthCfg_25, algorithm, keySlot};

    ASSERT_TRUE(SecOCAuth);
}

TEST_F(SecOCAuthenticateFixture, Constructor_AuthBuildAttemptsZero)
{
    AuthCfg mAuthCfg_0{{0x0026, 64, 0, 64, 8}, 0U};
    SecOCAuthenticate SecOCAuth{mAuthCfg_0, csmMac};
}

TEST_F(SecOCAuthenticateFixture, SecOCGenerateMAC_FailsIfSecOCMacIsNotCorretlySetup)
{
    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    pSecOCMacMock->SetMockedBoolOperator(false);
    pSecOCAuthenticate = std::make_unique<SecOCAuthenticate>(mAuthCfg_26, csmMac);
    retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength);

    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCAuthenticateFixture, SecOCGetAuthenticationLen_Succcess)
{
    uint16_t retVal = 0x0026;
    uint16_t expectedValue = 9;

    pSecOCAuthenticate = std::make_unique<SecOCAuthenticate>(mAuthCfg_26, csmMac);
    retVal = pSecOCAuthenticate->SecOCGetAuthenticationLen();

    EXPECT_EQ(retVal, expectedValue);
}

TEST_F(SecOCAuthenticateFixture, SecOCAuthenticateMessage_InvalidBufferPassed)
{
    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationSuccess;
    uint16_t authenticMsgLength = 10;

    pSecOCAuthenticate = std::make_unique<SecOCAuthenticate>(mAuthCfg_26, csmMac);
    retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(nullptr, authenticMsgLength);

    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCAuthenticateFixture,
       SecOCAuthenticateMessage_NonRecoverable_Error_VectorOfFreshnessValueToSmall)
{
    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationSuccess;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    FVContainer fvc{64U, {0x01, 0x02}};
    auto retvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);

    EXPECT_CALL(*pFvmImplMock, GetTxFreshness(testing::_)).Times(1).WillOnce(Return(retvalue));

    pSecOCAuthenticate = std::make_unique<SecOCAuthenticate>(mAuthCfg_26, csmMac);
    retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength);

    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCAuthenticateFixture, SecOCAuthenticateMessage_NonRecoverable_Error)
{
    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationSuccess;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    auto retvalue =
        ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVInitializeFailed);

    EXPECT_CALL(*pFvmImplMock, GetTxFreshness(testing::_)).Times(1).WillOnce(Return(retvalue));

    pSecOCAuthenticate = std::make_unique<SecOCAuthenticate>(mAuthCfg_26, csmMac);
    retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength);

    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCAuthenticateFixture, SecOCAuthenticateMessage_Recoverable_Error)
{
    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationSuccess;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    auto retvalue =
        ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVNotAvailable);

    EXPECT_CALL(*pFvmImplMock, GetTxFreshness(testing::_))
        .Times(3)
        .WillRepeatedly(Return(retvalue));

    pSecOCAuthenticate = std::make_unique<SecOCAuthenticate>(mAuthCfg_26, csmMac);
    retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength);

    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCAuthenticateFixture, SecOCAuthenticateMessage_GenerateMac_Fails)
{
    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    FVContainer fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
    auto retvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
    SecOcStatusResult retcmac = SecOcStatusResult::kSecOcVerificationFailure ;

    EXPECT_CALL(*pFvmImplMock, GetTxFreshness(testing::_)).Times(1).WillOnce(Return(retvalue));
    EXPECT_CALL(*pSecOCMacMock, SecOCGenerateMAC(testing::_, testing::_))
        .Times(1)
        .WillOnce(testing::Return(retcmac));

    pSecOCAuthenticate = std::make_unique<SecOCAuthenticate>(mAuthCfg_26, csmMac);
    retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength);

    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCAuthenticateFixture, SecOCAuthenticateMessage_GenerateMac_Success)
{
    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    FVContainer fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
    auto retvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
    SecOcStatusResult retcmac = SecOcStatusResult::kSecOcVerificationSuccess;

    EXPECT_CALL(*pFvmImplMock, GetTxFreshness(testing::_)).Times(1).WillOnce(Return(retvalue));
    EXPECT_CALL(*pSecOCMacMock, SecOCGenerateMAC(testing::_, testing::_))
        .Times(1)
        .WillOnce(testing::Return(retcmac));

    pSecOCAuthenticate = std::make_unique<SecOCAuthenticate>(mAuthCfg_26, csmMac);
    retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength);

    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationSuccess);
}

TEST_F(SecOCAuthenticateFixture, SecOCAuthenticateMessage_CreateSecuredMsgFailed)
{
    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    FVContainer fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
    auto retvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
    SecOcStatusResult retcmac = SecOcStatusResult::kSecOcVerificationSuccess;

    EXPECT_CALL(*pFvmImplMock, GetTxFreshness(testing::_)).Times(1).WillOnce(Return(retvalue));
    EXPECT_CALL(*pSecOCMacMock, SecOCGenerateMAC(testing::_, testing::_))
        .Times(1)
        .WillOnce(testing::Return(retcmac));

        AuthCfg mAuthCfg_txLengthZero{{0x0026, 0, 0, 64, 8}, TestData_AuthenticationBuildAttempts};

    pSecOCAuthenticate = std::make_unique<SecOCAuthenticate>(mAuthCfg_txLengthZero, csmMac);
    retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength);

    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationSuccess);
}

TEST_F(SecOCAuthenticateFixture, BooleanOperator)
{
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    FVContainer fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
    auto retvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
    SecOcStatusResult retcmac = SecOcStatusResult::kSecOcVerificationSuccess;
    // to satisfy uniteresting mocks
    EXPECT_CALL(*pFvmImplMock, GetTxFreshness(testing::_)).Times(1).WillOnce(Return(retvalue));
    EXPECT_CALL(*pSecOCMacMock, SecOCGenerateMAC(testing::_, testing::_))
        .Times(1)
        .WillOnce(testing::Return(retcmac));

    pSecOCAuthenticate = std::make_unique<SecOCAuthenticate>(mAuthCfg_26, csmMac);
    static_cast<void>(
        pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength));

    EXPECT_TRUE(*pSecOCAuthenticate);
}

//============== Tests for Authentication build counter =============================

TEST_F(SecOCAuthenticateFixture, AuthenticationBuildCounter_RecoverableErrorFromGenerateMac)
{
    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    FVContainer fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
    auto retvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
    SecOcStatusResult retcmac = SecOcStatusResult::kSecOcAuthenticationBuildFailure;
    ON_CALL(*pSecOCMacMock, SecOCGenerateMAC).WillByDefault(Return(retcmac));
    EXPECT_CALL(*pFvmImplMock, GetTxFreshness(testing::_)).Times(1).WillOnce(Return(retvalue));
    EXPECT_CALL(*pSecOCMacMock, SecOCGenerateMAC(testing::_, testing::_))
        .Times(TestData_AuthenticationBuildAttempts)
        .WillRepeatedly(testing::Return(retcmac));

    pSecOCAuthenticate = std::make_unique<SecOCAuthenticate>(mAuthCfg_26, csmMac);
    retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength);

    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}
//===================================================================================

} // namespace SecOCAuthenticate_ut
} // namespace testing
int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
