//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility model or design.
//
//*********************************************************************************************************************
/// @file      SecOCAuthenticate_UT.cpp
/// @brief     Unit test for SecOCAuthenticate class
/// @author    VRTE security team
/// @copyright 2021
///

#include <memory>
#include <stdlib.h>
#include <string>
#include <unordered_map>
#define private public
#include "secoc/SecOCAuthenticate.hpp"
#undef private
#include "FVMImplMock.hpp"

#include "SecOCMACStub.cpp"
#include "SecOCUtilsMock.hpp"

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
///      | Verify the behaviour of SecOCAuthenticate. This tests all elements and methods of the class.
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
  std::shared_ptr<SecocUtilsMock>    pSecocUtilsMock;
  std::shared_ptr<FVMImplMock>       pFvmImplMock;
  std::shared_ptr<SecOCMacMock>      pSecOCMacMock;
  SecOCCryptoCfg                     secocCryptoCfg;

  std::uint16_t TestData_AuthenticationBuildAttempts = 3;

  std::unordered_map<uint16_t, SecOCAuthenticatorCfg> mapAuthCfg{{0x0025, {64, 0, 64, 8}},
                                                               {0x0026, {64, 0, 64, 8}},
                                                               {0x0027, {64, 0, 64, 8}}};
  AuthCfg mAuthCfg{mapAuthCfg, TestData_AuthenticationBuildAttempts};

  SecOCCryptoCfg                                      csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

protected:
  SecOCAuthenticateFixture()
  {
    // Initialize all basic and common inputs for test class. Or DoNothing.
    // This constructor is optional.
    pSecocUtilsMock          = std::make_shared<SecocUtilsMock>();
    pSecOCAuthenticate       = std::make_unique<SecOCAuthenticate>(mAuthCfg, csmMac, pSecocUtilsMock);
    pFvmImplMock             = std::make_shared<FVMImplMock>();
    pSecOCMacMock            = std::make_shared<SecOCMacMock>();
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

TEST_F(SecOCAuthenticateFixture, Constructor_Success)
{

  SecOCAuthenticate SecOCAuth{mAuthCfg, csmMac, pSecocUtilsMock};
}

TEST_F(SecOCAuthenticateFixture, SecOCGenerateMAC_FailsIfSecOCMacIsNotCorretlySetup)
{
  ara::com::secoc::VerificationStatusResult retVal             = VerificationStatusResult::kSecOcVerificationFailure;
  uint16_t                                  authenticMsgLength = 10;
  uint16_t                                  dataID             = 0x0026;
  uint8_t                                   pAuthenticMsg[128]  = {10, 20, 30};
  pSecOCMacMock->SetMockedBoolOperator(false);
  retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength, dataID);

  EXPECT_EQ(retVal, VerificationStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCAuthenticateFixture, SecOCGetAuthenticationLen_Succcess)
{
  uint16_t dataID        = 12;
  uint16_t retVal        = 0x0026;
  uint16_t expectedValue = 9;
  uint16_t value         = 9;

  EXPECT_CALL(*pSecocUtilsMock, authenticationLengthInMsg(testing::_, testing::_))
      .Times(1)
      .WillOnce(testing::DoAll(testing::SetArgReferee<0>(mapAuthCfg), testing::Return(value)));

  retVal = pSecOCAuthenticate->SecOCGetAuthenticationLen(dataID);

  EXPECT_EQ(retVal, expectedValue);
}

TEST_F(SecOCAuthenticateFixture, SecOCAuthenticateMessage_InvalidBufferPassed)
{
  ara::com::secoc::VerificationStatusResult retVal             = VerificationStatusResult::kSecOcVerificationSuccess;
  uint16_t                                  authenticMsgLength = 10;
  uint16_t                                  dataID             = 0x0026;

  retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(nullptr, authenticMsgLength, dataID);

  EXPECT_EQ(retVal, VerificationStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCAuthenticateFixture, SecOCAuthenticateMessage_NonRecoverable_Error_VectorOfFreshnessValueToSmall)
{
  ara::com::secoc::VerificationStatusResult retVal             = VerificationStatusResult::kSecOcVerificationSuccess;
  uint16_t                                  authenticMsgLength = 10;
  uint16_t                                  dataID             = 0x0026;
  uint8_t                                   pAuthenticMsg[128]  = {10, 20, 30};
  FVContainer                               fvc{64U, {0x01, 0x02}};
  auto                                      retvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
  ara::com::secoc::VerificationStatusResult value = VerificationStatusResult::kSecOcVerificationSuccess;

  EXPECT_CALL(*pSecocUtilsMock, CheckMsgDataId(testing::_, testing::_))
      .Times(1)
      .WillOnce(testing::DoAll(testing::SetArgReferee<0>(mapAuthCfg), testing::Return(value)));
  EXPECT_CALL(*pFvmImplMock, GetTxFreshness(testing::_)).Times(1).WillOnce(Return(retvalue));

  retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength, dataID);

  EXPECT_EQ(retVal, VerificationStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCAuthenticateFixture, SecOCAuthenticateMessage_NonRecoverable_Error)
{
  ara::com::secoc::VerificationStatusResult retVal             = VerificationStatusResult::kSecOcVerificationSuccess;
  uint16_t                                  authenticMsgLength = 10;
  uint16_t                                  dataID             = 0x0026;
  uint8_t                                   pAuthenticMsg[128]  = {10, 20, 30};
  auto retvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVInitializeFailed);
  ara::com::secoc::VerificationStatusResult value = VerificationStatusResult::kSecOcVerificationSuccess;

  EXPECT_CALL(*pSecocUtilsMock, CheckMsgDataId(testing::_, testing::_))
      .Times(1)
      .WillOnce(testing::DoAll(testing::SetArgReferee<0>(mapAuthCfg), testing::Return(value)));
  EXPECT_CALL(*pFvmImplMock, GetTxFreshness(testing::_)).Times(1).WillOnce(Return(retvalue));

  retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength, dataID);

  EXPECT_EQ(retVal, VerificationStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCAuthenticateFixture, SecOCAuthenticateMessage_DataID_Error)
{
  ara::com::secoc::VerificationStatusResult retVal             = VerificationStatusResult::kSecOcVerificationSuccess;
  uint16_t                                  authenticMsgLength = 10;
  uint16_t                                  dataID             = 0x0026;
  uint8_t                                   pAuthenticMsg[128]  = {10, 20, 30};
  auto retvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVInitializeFailed);
  ara::com::secoc::VerificationStatusResult value = VerificationStatusResult::kSecOcVerificationFailure;

  EXPECT_CALL(*pSecocUtilsMock, CheckMsgDataId(testing::_, testing::_))
      .Times(1)
      .WillOnce(testing::DoAll(testing::SetArgReferee<0>(mapAuthCfg), testing::Return(value)));

  retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength, dataID);

  EXPECT_EQ(retVal, VerificationStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCAuthenticateFixture, SecOCAuthenticateMessage_Recoverable_Error)
{
  ara::com::secoc::VerificationStatusResult retVal             = VerificationStatusResult::kSecOcVerificationSuccess;
  uint16_t                                  authenticMsgLength = 10;
  uint16_t                                  dataID             = 0x0026;
  uint8_t                                   pAuthenticMsg[128]  = {10, 20, 30};
  auto retvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVNotAvailable);
  ara::com::secoc::VerificationStatusResult value = VerificationStatusResult::kSecOcVerificationSuccess;

  EXPECT_CALL(*pSecocUtilsMock, CheckMsgDataId(testing::_, testing::_))
      .Times(1)
      .WillOnce(testing::DoAll(testing::SetArgReferee<0>(mapAuthCfg), testing::Return(value)));
  EXPECT_CALL(*pFvmImplMock, GetTxFreshness(testing::_)).Times(3).WillRepeatedly(Return(retvalue));

  retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength, dataID);

  EXPECT_EQ(retVal, VerificationStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCAuthenticateFixture, SecOCAuthenticateMessage_GenerateMac_Success)
{
  ara::com::secoc::VerificationStatusResult retVal             = VerificationStatusResult::kSecOcVerificationFailure;
  uint16_t                                  authenticMsgLength = 10;
  uint16_t                                  dataID             = 0x0026;
  uint8_t                                   pAuthenticMsg[128]  = {10, 20, 30};
  FVContainer                               fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
  auto                                      retvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
  ara::com::secoc::VerificationStatusResult retcmac  = VerificationStatusResult::kSecOcVerificationSuccess;
  ara::com::secoc::VerificationStatusResult value    = VerificationStatusResult::kSecOcVerificationSuccess;

  EXPECT_CALL(*pSecocUtilsMock, CheckMsgDataId(testing::_, testing::_))
      .Times(1)
      .WillOnce(testing::DoAll(testing::SetArgReferee<0>(mapAuthCfg), testing::Return(value)));
  EXPECT_CALL(*pFvmImplMock, GetTxFreshness(testing::_)).Times(1).WillOnce(Return(retvalue));
  EXPECT_CALL(*pSecOCMacMock, SecOCGenerateMAC(testing::_, testing::_)).Times(1).WillOnce(testing::Return(retcmac));

  retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength, dataID);

  EXPECT_EQ(retVal, VerificationStatusResult::kSecOcVerificationSuccess);
}

TEST_F(SecOCAuthenticateFixture, BooleanOperator)
{
  uint16_t                                  authenticMsgLength = 10;
  uint16_t                                  dataID             = 0x0026;
  uint8_t                                   pAuthenticMsg[128]  = {10, 20, 30};
  FVContainer                               fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
  auto                                      retvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
  ara::com::secoc::VerificationStatusResult retcmac  = VerificationStatusResult::kSecOcVerificationSuccess;
  ara::com::secoc::VerificationStatusResult value    = VerificationStatusResult::kSecOcVerificationSuccess;
  // to satisfy uniteresting mocks
  EXPECT_CALL(*pSecocUtilsMock, CheckMsgDataId(testing::_, testing::_))
      .Times(1)
      .WillOnce(testing::DoAll(testing::SetArgReferee<0>(mapAuthCfg), testing::Return(value)));
  EXPECT_CALL(*pFvmImplMock, GetTxFreshness(testing::_)).Times(1).WillOnce(Return(retvalue));
  EXPECT_CALL(*pSecOCMacMock, SecOCGenerateMAC(testing::_, testing::_)).Times(1).WillOnce(testing::Return(retcmac));

  static_cast<void>(pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength, dataID));

  EXPECT_TRUE(*pSecOCAuthenticate);
}

//============== Tests for Authentication build counter =============================


TEST_F(SecOCAuthenticateFixture, AuthenticationBuildCounter_RecoverableErrorFromGenerateMac)
{
  ara::com::secoc::VerificationStatusResult retVal             = VerificationStatusResult::kSecOcVerificationFailure;
  uint16_t                                  authenticMsgLength = 10;
  uint16_t                                  dataID             = 0x0026;
  uint8_t                                   pAuthenticMsg[128]  = {10, 20, 30};
  FVContainer                               fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
  auto                                      retvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
  ara::com::secoc::VerificationStatusResult retcmac  = VerificationStatusResult::kSecOcAuthenticationBuildFailure;
  ara::com::secoc::VerificationStatusResult value    = VerificationStatusResult::kSecOcVerificationSuccess;
  ON_CALL(*pSecOCMacMock, SecOCGenerateMAC)
      .WillByDefault(
          Return(retcmac));
  EXPECT_CALL(*pSecocUtilsMock, CheckMsgDataId(testing::_, testing::_))
      .Times(1)
      .WillOnce(testing::DoAll(testing::SetArgReferee<0>(mapAuthCfg), testing::Return(value)));
  EXPECT_CALL(*pFvmImplMock, GetTxFreshness(testing::_)).Times(1).WillOnce(Return(retvalue));
  EXPECT_CALL(*pSecOCMacMock, SecOCGenerateMAC(testing::_, testing::_))
      .Times(TestData_AuthenticationBuildAttempts)
      .WillRepeatedly(testing::Return(retcmac));

  retVal = pSecOCAuthenticate->SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength, dataID);

  EXPECT_EQ(retVal, VerificationStatusResult::kSecOcVerificationFailure);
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
