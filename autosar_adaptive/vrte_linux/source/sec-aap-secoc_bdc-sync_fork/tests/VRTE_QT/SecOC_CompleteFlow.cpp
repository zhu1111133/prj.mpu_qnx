#include <secoc/secoc.h>
#include <secoc/SecOCMAC.hpp>
#include <secoc/SecOC.hpp>
#include <secoc/SecOCAuthenticate.hpp>
#include <secoc/SecOCVerify.hpp>
#include <iostream>

#include <cassert>
#include <cstddef>
#include <iomanip>

#include "test_util.hpp"
#include "gtest/gtest.h"

using namespace bosch::vrte::sec::secoc;
using namespace std;

 /* Tests the entire flow of SecOC - from creating a secured message to verifying it */
TEST(SecOC_CompleteFlow,CreateAndVerifyMessageCompleteFV64BitTruncatedTo8Bit)
{
  std::uint16_t TestData_AuthenticationBuildAttempts = 10;
  std::uint16_t TestData_VerifyAttempts              = 10;
  AuthCfg       authCfg{{{0x0025, {64, 0, 64, 8}}},
                  TestData_AuthenticationBuildAttempts};
  VerifyCfg     verifyCfg{{{0x0025, {64, 0, 64, 8}}},
                      TestData_AuthenticationBuildAttempts,
                      TestData_VerifyAttempts};

  SecOCCryptoCfg                            csmMac{"CMAC/AES-128", "wolfssl", kSeOCKey};

  uint8_t                                   Msg_pdu_440[256] = {};
  uint32_t                                  securedMsgLength;
  ara::com::secoc::VerificationStatusResult ret = ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
  GTEST_LOG_(INFO) <<"\n*****************Test SecOC Complete Flow**********************\n";


  /* Create a secured message */
  copy(authentic_pdu_440,authentic_pdu_440+sizeof(authentic_pdu_440),Msg_pdu_440);
  SecOCAuthenticate secocAuth{authCfg, csmMac};
  ASSERT_TRUE(secocAuth && "secocAuth is valid");
  ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440,
                                            sizeof(authentic_pdu_440),
                                            0x0025);

  ASSERT_EQ(ret, ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess);                                         
  GTEST_LOG_(INFO)  << "SecOCAuthenticate Successful\n";
  securedMsgLength = (uint32_t)(sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen(0x0025));
    for (uint32_t i = 0; i < securedMsgLength; i++)
      printf("%02X ", Msg_pdu_440[i]);

    GTEST_LOG_(INFO)  << "\n*************************\n\n";

  for (unsigned int i = 0; i < securedMsgLength; ++i)
  {
    EXPECT_EQ(Msg_pdu_440[i], secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440[i]) << "Generated msg does not match expected one";
  }

  /* Verify the above generated secure message */
  SecOCVerify secocVerify{verifyCfg, csmMac, true};

  ASSERT_TRUE(secocVerify && "secocVerify is valid");
  ret = secocVerify.SecOCVerifyMessage(0x0025, Msg_pdu_440, securedMsgLength);

  ASSERT_EQ(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess, ret);

  GTEST_LOG_(INFO)  << "\n**********Verification successful*********\n";
}

/* Tests the entire flow of SecOC - from creating a secured message to verifying it */
TEST(SecOC_CompleteFlow,CreateAndVerifyMessage_CompleteFV64Bit)
{
  std::uint16_t TestData_AuthenticationBuildAttempts = 10;
  std::uint16_t TestData_VerifyAttempts              = 10;
  std::uint16_t DataId = 0x01;
  AuthCfg       authCfg{{{DataId, {64, 0, 64, 64}}},
                TestData_AuthenticationBuildAttempts};
  VerifyCfg     verifyCfg{{{DataId, {64, 0, 64, 64}}},
                TestData_AuthenticationBuildAttempts,
                TestData_VerifyAttempts};
  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", kSeOCKey};
  
  SecOCAuthenticate secocAuth{authCfg, csmMac};
  ASSERT_TRUE(secocAuth && "secocAuth is valid");

  /* Create a secured message */
  uint8_t authentic_pdu[256] = {};
  copy(authentic_pdu_312,authentic_pdu_312+sizeof(authentic_pdu_312),authentic_pdu);
  auto ret = secocAuth.SecOCAuthenticateMessage(authentic_pdu,
                                            sizeof(authentic_pdu_312),
                                            DataId);
  ASSERT_EQ(ret, ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess);

  uint32_t securedMsgLength = (uint32_t)(sizeof(authentic_pdu_312) + secocAuth.SecOCGetAuthenticationLen(DataId));
  for (uint32_t i = 0; i < securedMsgLength; i++)
    printf("%02X ", authentic_pdu[i]);
  GTEST_LOG_(INFO)  << "\n*************************\n\n";

  for (unsigned int i = 0; i < securedMsgLength; ++i)
  {
    EXPECT_EQ(authentic_pdu[i], secured_pdu_TxProcessing_Tx1H0A64B0F64T64_A312[i]) << "Generated msg does not match expected one";
  }                      

  /* Verify the above generated secure message */
  SecOCVerify secocVerify{verifyCfg, csmMac, true};
  ASSERT_TRUE(secocVerify && "secocVerify is valid");
  ret = secocVerify.SecOCVerifyMessage(DataId, authentic_pdu, securedMsgLength);
  ASSERT_EQ(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess, ret);
  GTEST_LOG_(INFO)  << "\n**********Verification successful*********\n";
}

/* Tests the entire flow of SecOC - from creating a secured message to verifying it */
TEST(SecOC_CompleteFlow,CreateAndVerifyMessage_CompleteFV8Bit)
{
  std::uint16_t TestData_AuthenticationBuildAttempts = 10;
  std::uint16_t TestData_VerifyAttempts              = 10;
  std::uint16_t DataId = 0x01;
  AuthCfg       authCfg{{{DataId, {64, 0, 8, 8}}},
                TestData_AuthenticationBuildAttempts};
  VerifyCfg     verifyCfg{{{DataId, {64, 0, 8, 8}}},
                TestData_AuthenticationBuildAttempts,
                TestData_VerifyAttempts};
  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", kSeOCKey};
  
  SecOCAuthenticate secocAuth{authCfg, csmMac};
  ASSERT_TRUE(secocAuth && "secocAuth is valid");

  /* Create a secured message */
  uint8_t authentic_pdu[256] = {};
  copy(authentic_pdu_368,authentic_pdu_368+sizeof(authentic_pdu_368),authentic_pdu);
  auto ret = secocAuth.SecOCAuthenticateMessage(authentic_pdu,
                                            sizeof(authentic_pdu_368),
                                            DataId);
  ASSERT_EQ(ret, ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess);

  uint32_t securedMsgLength = (uint32_t)(sizeof(authentic_pdu_368) + secocAuth.SecOCGetAuthenticationLen(DataId));
  for (uint32_t i = 0; i < securedMsgLength; i++)
    printf("%02X ", authentic_pdu[i]);
  GTEST_LOG_(INFO)  << "\n*************************\n\n";

  for (unsigned int i = 0; i < securedMsgLength; ++i)
  {
    EXPECT_EQ(authentic_pdu[i], secured_pdu_TxProcessing_Tx1H0A64B0F8T8_A368[i]) << "Generated msg does not match expected one";
  }                       

  /* Verify the above generated secure message */
  SecOCVerify secocVerify{verifyCfg, csmMac, true};
  ASSERT_TRUE(secocVerify && "secocVerify is valid");
  ret = secocVerify.SecOCVerifyMessage(DataId, authentic_pdu, securedMsgLength);
  ASSERT_EQ(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess, ret);
  GTEST_LOG_(INFO)  << "\n**********Verification successful*********\n";
}
