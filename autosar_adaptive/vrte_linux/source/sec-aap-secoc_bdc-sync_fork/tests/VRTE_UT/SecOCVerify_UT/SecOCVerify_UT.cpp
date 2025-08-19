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
/// @file
/// @brief     Unit test  for dummy: todo
/// @author    VRTE security team
/// @copyright 2021
///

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
///          This unit test case is to verify the functionality of SecOCVerify class and its methods in
///          case of authentication build and verification retry attempt counters feature/ requirements
///          This Doxygen test specification is not applicable for all cases in verify
///          Because of the fact that some test cases in this class had to be linked
///          As part of and in scope of feature 1583 only, other cases within SecOCVerify remain untouched
///
///      **Test Design**
///
///          Entire SecOCVerify.hpp and cpp file is treated as a unit and Unit testing is carried out.
///          These are tested with GTest
///          SecOCUtils considered part of the unit. uses Mocks for SecOCMac and FVMDummy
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
using ::testing::Return;
using ::testing::SetArgReferee;
using ::testing::NiceMock;
using ::testing::Gt;
using ::testing::Lt;
using namespace std;

/*
 * Fixture class of SecOCVerify to mock mapShmToDaemon
 *
 */
class SecOCVerify_UT : public ::testing::Test
{
public:
  std::shared_ptr<SecOCMacMock> mSecOCMac;
  std::shared_ptr<SecOCVerify>  mSecOCVerify;
  std::shared_ptr<SecOCVerify>  mSecOCVerifyOverrideFreshness;
  std::unique_ptr<NiceMock<FVMImplMock>> mFvmImplMock;

  std::uint16_t TestData_AuthenticationBuildAttempts = 1;
  std::uint16_t TestData_VerifyAttempts              = 1;
  VerifyCfg mAuthCfg{{{0x0025, {64, 0, 64, 8}}, {0x0026, {64, 0, 64, 8}}, {0x0027, {64, 0, 64, 8}}, {0x0028, {0, 2, 64, 0}}},
                     TestData_AuthenticationBuildAttempts,
                     TestData_VerifyAttempts};

  SecOCCryptoCfg                                      csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};
  uint16_t                                            buildAttempts = 10;

protected:
  SecOCVerify_UT()
  {
    // Initialize all basic and common inputs for test class. Or DoNothing.
    // This constructor is optional.
    mSecOCVerify = std::make_shared<SecOCVerify>(mAuthCfg, csmMac, true, std::make_shared<SecOCUtils>());
    mSecOCVerifyOverrideFreshness =
        std::make_shared<SecOCVerify>(mAuthCfg, csmMac, false, std::make_shared<SecOCUtils>());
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

TEST_F(SecOCVerify_UT, Constructor_Success)
{
  VerifyCfg authCfg{{{0x0025, {64, 0, 64, 8}}, {0x0026, {64, 1, 64, 8}}, {0x0027, {64, 2, 64, 8}}}, 1, 1};

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  SecOCVerify    secocVerify{authCfg, csmMac, true, std::make_shared<SecOCUtils>()};

  ASSERT_TRUE(secocVerify);
}

TEST_F(SecOCVerify_UT, Constructor_Failure)
{

  VerifyCfg authCfg{{{0x0025, {136, 0, 64, 8}}, {0x0026, {64, 1, 64, 8}}, {0x0027, {64, 2, 64, 8}}}, 1, 1};

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  SecOCVerify    secocVerify{authCfg, csmMac, true, std::make_shared<SecOCUtils>()};

  ASSERT_FALSE(secocVerify);
}

TEST_F(SecOCVerify_UT, SecOCGetAuthenticationLen_Succcess)
{
  uint16_t dataID        = 0x0027;
  uint16_t expectedValue = 9;

  auto retVal = mSecOCVerify->SecOCGetAuthenticationLen(dataID);

  EXPECT_EQ(retVal, expectedValue);
}

TEST_F(SecOCVerify_UT, SecOCUpdateOverrideStatus_NotAllowed)
{
  uint16_t dataID = 0x0025;
  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationFailure;

  mSecOCVerify = std::make_shared<SecOCVerify>(mAuthCfg, csmMac, false, std::make_shared<SecOCUtils>());
  mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverrideCancel, 0);
  retVal = mSecOCVerify->SecOCUpdateOverrideStatus(dataID);

  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCUpdateOverrideStatus_SkipVerification)
{
  uint16_t dataID = 0x0025;
  uint8_t  pSecuredMsg[20];
  uint32_t securedMsgLength = 20;

  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcNoVerification;

  mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverrideSkipUntilNotice, 0);

  retVal = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCUpdateOverrideStatus_SkipUntilLimit_ThenUpdateOverrideStatus)
{
  uint16_t dataID = 0x0025;
  uint8_t  pSecuredMsg[20];
  uint32_t securedMsgLength = 20;

  ara::com::secoc::VerificationStatusResult retVal;

  mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverrideSkipUntilLimit, 1);
  
  retVal = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
  EXPECT_EQ(retVal, VerificationStatusResult::kSecOcNoVerification);

  EXPECT_EQ(VerificationStatusResult::kSecOcVerificationSuccess, mSecOCVerify->SecOCUpdateOverrideStatus(dataID));
}

TEST_F(SecOCVerify_UT, SecOCUpdateOverrideStatus_WrongID)
{
  uint16_t                                  dataID = 12;
  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationFailure;

  mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverrideCancel, 0);
  retVal = mSecOCVerify->SecOCUpdateOverrideStatus(dataID);

  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCUpdateOverrideStatus_OverrideCancel)
{
  uint16_t                                  dataID = 0x0025;
  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationSuccess;

  mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverrideCancel, 0);
  retVal = mSecOCVerify->SecOCUpdateOverrideStatus(dataID);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCUpdateOverrideStatus_OverrideSkipUntilNotice)
{
  uint16_t                                  dataID = 0x0025;
  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcNoVerification;

  mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverrideSkipUntilNotice, 0);
  retVal = mSecOCVerify->SecOCUpdateOverrideStatus(dataID);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCUpdateOverrideStatus_OverrideDropUntilNotice)
{
  uint16_t                                  dataID = 0x0025;
  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcNoVerification;

  mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverrideDropUntilNotice, 0);
  retVal = mSecOCVerify->SecOCUpdateOverrideStatus(dataID);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCUpdateOverrideStatus_OverrideDropUntilLimit)
{
  uint16_t                                  dataID = 0x0025;
  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcNoVerification;

  mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverrideDropUntilLimit, 5);
  retVal = mSecOCVerify->SecOCUpdateOverrideStatus(dataID);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCUpdateOverrideStatus_OverridePassUntilLimit)
{
  uint16_t                                  dataID = 0x0025;
  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult =
      VerificationStatusResult::kSecOcVerificationFailureOverwritten;

  mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverridePassUntilLimit, 0);
  retVal = mSecOCVerify->SecOCUpdateOverrideStatus(dataID);
  EXPECT_EQ(retVal, expectedResult);

  /* Current messages overriden > no of messages to override */
  expectedResult = VerificationStatusResult::kSecOcVerificationSuccess;
  retVal         = mSecOCVerify->SecOCUpdateOverrideStatus(dataID);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCUpdateOverrideStatus_OverridePassUntilNotice)
{
  uint16_t                                  dataID = 0x0025;
  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult =
      VerificationStatusResult::kSecOcVerificationFailureOverwritten;

  mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverridePassUntilNotice, 3);
  retVal = mSecOCVerify->SecOCUpdateOverrideStatus(dataID);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCUpdateOverrideStatus_InvalidStatusResult)
{
  uint16_t                                  dataID = 0x0025;
  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationFailure;

  mSecOCVerify->SecOCVerifyStatusOverride(dataID, (OverrideStatus)33, 0);
  retVal = mSecOCVerify->SecOCUpdateOverrideStatus(dataID);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCUpdateOverrideStatus_FreshnessValueID)
{
  uint16_t                                  freshnessID = 0x0001;
  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationFailure;

  retVal = mSecOCVerifyOverrideFreshness->SecOCUpdateOverrideStatus(freshnessID);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCVerifyStatusOverride_InvalidDataID)
{
  uint16_t                                  dataID = 0x00FF;
  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationFailure;

  retVal = mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverridePassUntilNotice, 0);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCVerifyStatusOverride_FreshnessValueID)
{
  uint16_t                                  freshnessID = 0x0001;
  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationFailure;

  retVal = mSecOCVerifyOverrideFreshness->SecOCVerifyStatusOverride(freshnessID,
                                                                    OverrideStatus::kSecOcOverridePassUntilNotice,
                                                                    0);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCVerifyStatusOverride_Success)
{
  uint16_t                                  dataID = 0x0025;
  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationSuccess;

  retVal = mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverridePassUntilNotice, 0);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCVerifyMessage_InvalidID)
{
  uint16_t dataID = 0x00FF;
  uint8_t  pSecuredMsg[20];
  uint32_t securedMsgLength = 20;

  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationFailure;

  retVal = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
  EXPECT_EQ(retVal, expectedResult);
}


TEST_F(SecOCVerify_UT, SecOCVerifyMessage_FVMError)
{
  uint16_t dataID = 0x0025;
  uint8_t  pSecuredMsg[20];
  uint32_t securedMsgLength = 20;

  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcFreshnessFailure;
  auto                                      FVMretvalue    = ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(
      SecOcFvmErrc::kFVInitializeFailed); // there is differentiation between recoverable and non recoverable

  EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_)).Times(1).WillOnce(Return(FVMretvalue));

  retVal = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCVerifyMessage_MACError)
{
  uint16_t dataID = 0x0025;
  uint8_t  pSecuredMsg[20];
  uint32_t securedMsgLength = 20;

  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationFailure;
  FVContainer                               fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
  auto                                      FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
  ara::com::secoc::VerificationStatusResult retcmac     = VerificationStatusResult::kSecOcVerificationFailure;

  EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_)).Times(1).WillOnce(Return(FVMretvalue));
  EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC(testing::_, testing::_)).Times(1).WillOnce(testing::Return(retcmac));

  retVal = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCVerifyMessage_VerifySuccess)
{
  uint16_t dataID = 0x0025;
  uint8_t  pSecuredMsg[20];
  uint32_t securedMsgLength = 20;

  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationSuccess;
  FVContainer                               fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
  auto                                      FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
  ara::com::secoc::VerificationStatusResult retcmac     = VerificationStatusResult::kSecOcVerificationSuccess;

  EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_)).Times(1).WillOnce(Return(FVMretvalue));
  EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC(testing::_, testing::_)).Times(1).WillOnce(testing::Return(retcmac));

  retVal = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCVerifyMessage_FailureOverwritten)
{
  uint16_t dataID = 0x0025;
  uint8_t  pSecuredMsg[20];
  uint32_t securedMsgLength = 20;

  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult =
      VerificationStatusResult::kSecOcVerificationFailureOverwritten;
  FVContainer                               fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
  auto                                      FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
  ara::com::secoc::VerificationStatusResult retcmac     = VerificationStatusResult::kSecOcVerificationFailure;

  EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_)).Times(1).WillOnce(Return(FVMretvalue));
  EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC(testing::_, testing::_)).Times(1).WillOnce(testing::Return(retcmac));

  mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverridePassUntilNotice, 0);
  retVal = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
  EXPECT_EQ(retVal, expectedResult);
}

TEST_F(SecOCVerify_UT, SecOCVerifyMessage_NoTruncation_Success)
{
  uint16_t dataID = 0x0028;
  uint8_t  pSecuredMsg[30];
  uint32_t securedMsgLength = 30;

  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationSuccess;
  FVContainer                               fvc{64U, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}};
  auto                                      FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
  ara::com::secoc::VerificationStatusResult retcmac     = VerificationStatusResult::kSecOcVerificationSuccess;

  EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_)).Times(1).WillOnce(Return(FVMretvalue));
  EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC(testing::_, testing::_)).Times(1).WillOnce(testing::Return(retcmac));

  retVal = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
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
  uint16_t dataID = 0x0025;
  uint8_t  pSecuredMsg[20];
  uint32_t securedMsgLength = 20;

  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcAuthenticationBuildFailure;
  auto FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVNotAvailable);

  std::uint16_t LocalTestData_AuthenticationBuildAttempts = 10;
  std::uint16_t LocalTestData_VerifyAttempts              = 8;
  VerifyCfg verifyCfg = {
      {{0x0025, {64, 0, 64, 8}}, {0x0026, {64, 0, 64, 8}}, {0x0027, {64, 0, 64, 8}}, {0x0028, {0, 2, 64, 0}}},
      LocalTestData_AuthenticationBuildAttempts,
      LocalTestData_VerifyAttempts};
  ON_CALL(*mFvmImplMock, GetRxFreshness).WillByDefault(Return(FVMretvalue));
  EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_))
      .Times(LocalTestData_AuthenticationBuildAttempts)
      .WillRepeatedly(Return(FVMretvalue));
  // no call to verify , hence expect times 0
  EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC)
      .Times(0); // PRS_SECOC_00303 no attempt shall be made to authentication when If the query of the freshness value
                 // for the received PDU does not return a result

  mSecOCVerify = std::make_shared<SecOCVerify>(verifyCfg, csmMac, true, std::make_shared<SecOCUtils>());
  retVal       = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
  EXPECT_EQ(retVal, expectedResult);
}


/// @addtogroup SecOCVerify_Unit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SecOCVerifyMessage_NonRecoverableErrorFVM**
///      :tests: PRS_SECOC_00312
///
///        Verify handling of non-recoverable erros returned from FVM during call of SecOCVerifyMessage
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
TEST_F(SecOCVerify_UT,SecOCVerifyMessage_NonRecoverableErrorFVM)
{
  uint16_t dataID = 0x0025;
  uint8_t  pSecuredMsg[20];
  uint32_t securedMsgLength = 20;

  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcFreshnessFailure;
  auto FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVInitializeFailed);

  std::uint16_t LocalTestData_AuthenticationBuildAttempts = 10;
  std::uint16_t LocalTestData_VerifyAttempts              = 8;
  VerifyCfg verifyCfg = {
      {{0x0025, {64, 0, 64, 8}}, {0x0026, {64, 0, 64, 8}}, {0x0027, {64, 0, 64, 8}}, {0x0028, {0, 2, 64, 0}}},
      LocalTestData_AuthenticationBuildAttempts,
      LocalTestData_VerifyAttempts};
  ON_CALL(*mFvmImplMock, GetRxFreshness).WillByDefault(Return(FVMretvalue));
  EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, AllOf(Gt(-1),Lt(LocalTestData_VerifyAttempts))))
      .Times(LocalTestData_VerifyAttempts)
      .WillRepeatedly(Return(FVMretvalue)); //
  // no call to verify , hence expect times 0
  EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC)
      .Times(0); // PRS_SECOC_00303 no attempt shall be made to authentication when If the query of the freshness value
                 // for the received PDU does not return a result

  mSecOCVerify = std::make_shared<SecOCVerify>(verifyCfg, csmMac, true, std::make_shared<SecOCUtils>());
  retVal       = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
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
TEST_F(SecOCVerify_UT,SecOCVerifyMessage_NonRecoverableError_VectorOfFreshnessValueToSmall)
{
  uint16_t dataID = 0x0025;
  uint8_t  pSecuredMsg[20];
  uint32_t securedMsgLength = 20;

  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcFreshnessFailure;
  FVContainer fvc{64U, {0x18U, 0x2DU}};
  auto FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);

  std::uint16_t LocalTestData_AuthenticationBuildAttempts = 10;
  std::uint16_t LocalTestData_VerifyAttempts              = 8;
  VerifyCfg verifyCfg = {
      {{0x0025, {64, 0, 64, 8}}, {0x0026, {64, 0, 64, 8}}, {0x0027, {64, 0, 64, 8}}, {0x0028, {0, 2, 64, 0}}},
      LocalTestData_AuthenticationBuildAttempts,
      LocalTestData_VerifyAttempts};

  EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_))
      .WillRepeatedly(Return(FVMretvalue));

  mSecOCVerify = std::make_shared<SecOCVerify>(verifyCfg, csmMac, true, std::make_shared<SecOCUtils>());
  retVal       = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
  EXPECT_EQ(retVal, expectedResult);
}

// for PRS_SECOC_00309
TEST_F(SecOCVerify_UT, SecOCVerifyMessage_NonExistingKey)
{
  uint16_t dataID = 0x0025;
  uint8_t  pSecuredMsg[20];
  uint32_t securedMsgLength = 20;

  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationFailure;

  std::uint16_t LocalTestData_AuthenticationBuildAttempts = 10;
  std::uint16_t LocalTestData_VerifyAttempts              = 10;

  VerifyCfg verifyCfg = {
      {{0x0025, {64, 0, 64, 8}}, {0x0026, {64, 0, 64, 8}}, {0x0027, {64, 0, 64, 8}}, {0x0028, {0, 2, 64, 0}}},
      LocalTestData_AuthenticationBuildAttempts,
      LocalTestData_VerifyAttempts};

  mSecOCVerify = std::make_shared<SecOCVerify>(verifyCfg, csmMac, true, std::make_shared<SecOCUtils>());

  // success of FVM call is precondition for failure due to wrongly configured keys
  FVContainer                  fvc{64U, {0x18U, 0x2DU, 0xD0U, 0x66U, 0xB4U, 0xFBU, 0x04U, 0xBDU}};
  auto FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);

  // equivalent to ON_CALL(*local_SecOCMac, BracketOp).WillByDefault(Return(false));
  mSecOCMac->SetMockedBoolOperator(false);

  EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_))
      .Times(0); // todo : this is not important here , also not necessary to call this when
                 // key configured is wrong

  retVal = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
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
  uint16_t dataID = 0x0025;
  uint8_t  pSecuredMsg[20];
  uint32_t securedMsgLength = 20;

  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationFailure;

  // success of FVM call is precondition for failure due to wrongly configured keys
  FVContainer fvc{64U, {0x18U, 0x2DU, 0xD0U, 0x66U, 0xB4U, 0xFBU, 0x04U, 0xBDU}};
  auto FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);

  ON_CALL(*mFvmImplMock, GetRxFreshness).WillByDefault(Return(FVMretvalue));

  ON_CALL(*mSecOCMac, SecOCVerifyMAC)
      .WillByDefault(
          Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure));
                                                                                                

  std::uint16_t LocalTestData_AuthenticationBuildAttempts = 10;
  std::uint16_t LocalTestData_VerifyAttempts              = 8;
  VerifyCfg     verifyCfg                                 = {
      {{0x0025, {64, 0, 64, 8}}, {0x0026, {64, 0, 64, 8}}, {0x0027, {64, 0, 64, 8}}, {0x0028, {0, 2, 64, 0}}},
      LocalTestData_AuthenticationBuildAttempts,
      LocalTestData_VerifyAttempts};

  EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_))
      .Times(1)
      .WillRepeatedly(Return(FVMretvalue)); // todo : this is not important here

  EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC(testing::_, testing::_))
      .Times(1)
      .WillRepeatedly(testing::Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure));

  mSecOCVerify = std::make_shared<SecOCVerify>(verifyCfg, csmMac, true, std::make_shared<SecOCUtils>());
  retVal       = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
  EXPECT_EQ(retVal, expectedResult);
}


/// @addtogroup SecOCVerify_Unit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SecOCVerifyMessage_FailureOverwritten_ForBuildCounterBiggerThanOne**
///      :tests: PRS_SECOC_00307
///
///        Verify handling of retires based on authentication build in case of
///        overridden verificattion status, when configured max value of counter have value
///        bigger than 1
/// ===========================================================================================
/// ============================== Test Step Description Result ==
/// ===========================================================================================
/// ==============================
///     1  Initialize a VerifyCfg map with valid config and build counter to a value say 10
///     2  Mock of GetRxFreshness() to FVM forced to return kFVNotAvailable
///     3   Override the verification status by calling SecOCVerifyStatusOverride
///         with value kSecOcOverridePassUntilNotice /Limit should also work
///
/// ===========================================================================================
/// ===========================================================================================
///
/// @endverbatim
/// @}

// part of PRS_SECOC_00307

TEST_F(SecOCVerify_UT, SecOCVerifyMessage_FailureOverwritten_ForBuildCounterBiggerThanOne)
{

  uint16_t dataID = 0x0025;
  uint8_t  pSecuredMsg[20];
  uint32_t securedMsgLength = 20;

  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationFailureOverwritten;
  auto FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVNotAvailable);

  std::uint16_t LocalTestData_AuthenticationBuildAttempts = 10;
  std::uint16_t LocalTestData_VerifyAttempts              = 1;
  VerifyCfg verifyCfg = {
      {{0x0025, {64, 0, 64, 8}}, {0x0026, {64, 0, 64, 8}}, {0x0027, {64, 0, 64, 8}}, {0x0028, {0, 2, 64, 0}}},
      LocalTestData_AuthenticationBuildAttempts,
      LocalTestData_VerifyAttempts};
  ON_CALL(*mFvmImplMock, GetRxFreshness).WillByDefault(Return(FVMretvalue));


  EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_))
      .Times(LocalTestData_AuthenticationBuildAttempts)
      .WillRepeatedly(Return(FVMretvalue)); // todo : this is not important here

  EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC(testing::_, testing::_))
      .Times(0); // not important for this case

  mSecOCVerify = std::make_shared<SecOCVerify>(verifyCfg, csmMac, true, std::make_shared<SecOCUtils>());
  mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverridePassUntilNotice,0);

  retVal = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
  EXPECT_EQ(retVal, expectedResult);
}

/// @addtogroup SecOCVerify_Unit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SecOCVerifyMessage_FailureOverwritten_ForVerifyAttemptsBiggerThanOne**
///      :tests:PRS_SECOC_00309
///
///        Verify handling of retires based on verification retry counter in case of
///        overridden verificattion status, when configured max value of counters have value
///        bigger than 1
/// ===========================================================================================
/// ============================== Test Step Description Result ==
/// ===========================================================================================
/// ===========================================================================================
///     1   Initialize a VerifyCfg map with valid config  and verify counter to a value say 10
///     2   Force SecOCVerifyMAC() Mock to return kSecOcVerificationFailureOverwritten
///     3   Override the verification status by calling SecOCVerifyStatusOverride
///         with value kSecOcOverridePassUntilNotice / Limit should also work
///
/// ===========================================================================================
/// ===========================================================================================
///
/// @endverbatim
/// @}

// part of PRS_SECOC_00309
TEST_F(SecOCVerify_UT, SecOCVerifyMessage_FailureOverwritten_ForVerifyAttemptsBiggerThanOne)
{

  uint16_t dataID = 0x0025;
  uint8_t  pSecuredMsg[20];
  uint32_t securedMsgLength = 20;

  ara::com::secoc::VerificationStatusResult retVal;
  ara::com::secoc::VerificationStatusResult expectedResult = VerificationStatusResult::kSecOcVerificationFailureOverwritten;

  // success of FVM call is precondition for failure due to wrongly configured keys
  FVContainer fvc{64U, {0x18U, 0x2DU, 0xD0U, 0x66U, 0xB4U, 0xFBU, 0x04U, 0xBDU}};
  auto FVMretvalue = ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);

  ON_CALL(*mFvmImplMock, GetRxFreshness).WillByDefault(Return(FVMretvalue));

  ON_CALL(*mSecOCMac, SecOCVerifyMAC)
      .WillByDefault(
          Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure)); 
                                                                                               

  std::uint16_t LocalTestData_AuthenticationBuildAttempts = 10;
  std::uint16_t LocalTestData_VerifyAttempts              = 8;
  VerifyCfg     verifyCfg                                 = {
      {{0x0025, {64, 0, 64, 8}}, {0x0026, {64, 0, 64, 8}}, {0x0027, {64, 0, 64, 8}}, {0x0028, {0, 2, 64, 0}}},
      LocalTestData_AuthenticationBuildAttempts,
      LocalTestData_VerifyAttempts};

  EXPECT_CALL(*mFvmImplMock, GetRxFreshness(testing::_, testing::_, testing::_))
      .Times(1)
      .WillRepeatedly(Return(FVMretvalue)); // todo : this is not important here

  EXPECT_CALL(*mSecOCMac, SecOCVerifyMAC(testing::_, testing::_))
      .Times(1)
      .WillRepeatedly(testing::Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure));

  mSecOCVerify = std::make_shared<SecOCVerify>(verifyCfg, csmMac, true, std::make_shared<SecOCUtils>());
  mSecOCVerify->SecOCVerifyStatusOverride(dataID, OverrideStatus::kSecOcOverridePassUntilNotice, 0);

  retVal = mSecOCVerify->SecOCVerifyMessage(dataID, pSecuredMsg, securedMsgLength);
  EXPECT_EQ(retVal, expectedResult);
}
//=============================================================================================
} // namespace SecOCVerify_UT
} // namespace testing

int main(int argc, char** argv)
{
  // The following line must be executed to initialize Google Mock
  // (and Google Test) before running the tests.
  ::testing::InitGoogleMock(&argc, argv);
  return RUN_ALL_TESTS();
}
