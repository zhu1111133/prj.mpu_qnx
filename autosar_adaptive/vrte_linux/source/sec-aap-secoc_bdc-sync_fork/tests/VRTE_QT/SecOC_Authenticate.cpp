#include <iostream>
#include <secoc/SecOC.hpp>
#include <secoc/SecOCAuthenticate.hpp>
#include <secoc/SecOCMAC.hpp>
#include <secoc/SecOCVerify.hpp>
#include <secoc/secoc.h>

#include <cassert>
#include <cstddef>
#include <iomanip>

#include "test_util.hpp"
#include "gtest/gtest.h"

using namespace bosch::vrte::sec::secoc;
using namespace std;

AuthCfg mAuthCfg{{{1, {40, 10, 64, 24}},
                                                             {10, {80, 18, 64, 32}},
                                                             {0x25, {64, 0x0012, 64, 8}},
                                                             {0x26, {64, 0x0011, 64, 8}},
                                                             {0x27, {64, 0x0013, 64, 8}},
                                                             {0xAB16, {80, 10, 64, 0}},
                                                             {0xAB17, {0, 10, 64, 0}},
                                                             {0xAB18, {48, 10, 0, 0}},
                                                             {0xAB19, {0, 10, 64, 40}},
                                                             {130, {0, 10, 0, 0}}},3};
SecOCCryptoCfg                                      mCsmMac{"CMAC/AES-128", "wolfssl", kSeOCKey};
uint8_t                                             Msg_pdu_440[256] = {};
uint32_t                                            securedMsgLength;

/* TC to check whether SecOC requests the message when Authentication is requested with an Invalid Data Id (not part of
 * configuration) */
TEST(SecOC_Authenticate, InvalidDataId)
{
  SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
  // copy authentic_pdu_440 contents to msg_pdu_440
  copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);
  ara::com::secoc::VerificationStatusResult ret = ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
  uint16_t                                  dataID = 0x00FB; /* Invalid data ID */

  GTEST_LOG_(INFO) << "\n************Test case for Incorrect Data ID passed for authentication*************\n";

  ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440), dataID);
  ASSERT_EQ(ret, ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure);

  GTEST_LOG_(INFO) << "\n*************Test passed*******************\n";
}

/* TC to check for condition where both authentication and freshness value is truncated */
TEST(SecOC_Authenticate, SecOCTruncationON)
{
  SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
  // copy authentic_pdu_440 contents to msg_pdu_440
  copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);
  GTEST_LOG_(INFO) << "\n ****************TC Start - kSecOcTruncationON****************\n";
  uint16_t                                  dataID = 0x0025;
  ara::com::secoc::VerificationStatusResult ret = ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;

  ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440), dataID);

  /* whether Authentic message call is successful */
  ASSERT_EQ(ret, ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess);

  /* Check whether the length of secured message is as expected = authentic msg + trunc freshness len + trunc mac length
   */
  ASSERT_TRUE(sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440) ==
              (sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen(dataID)));

  /* Check generated secured message is as expected */
  ASSERT_TRUE(
      equal(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440,
            secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440 + sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440),
            Msg_pdu_440));

  GTEST_LOG_(INFO) << "Generated Secured message is as expected\n";

  securedMsgLength = (uint32_t)(sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen(dataID));

  for (uint16_t i = 0u; i < securedMsgLength; i++)
    printf("%02X ", Msg_pdu_440[i]);

  GTEST_LOG_(INFO) << "\n ****************TC End - kSecOcTruncationON****************\n";
}

/*TC to check for condition where FVM returns non-recoverable error*/
TEST(SecOC_Authenticate, FreshnessFailure)
{
  SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
  // copy authentic_pdu_440 contents to msg_pdu_440
  copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

  GTEST_LOG_(INFO) << "\n ****************TC Start - SecOcFreshnessFailure****************\n";
  uint16_t dataID = 0x0026;

  ara::com::secoc::VerificationStatusResult ret = ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;

  ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440), dataID);

  /* whether Authentic message call is not successful */
  ASSERT_EQ(ret, ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure);

  GTEST_LOG_(INFO) << "\n ****************TC End - SecOcFreshnessFailure****************\n";
}

/*TC to check if authenticator is truncated ,freshness value is provided
    and freshness Value is not truncated*/
TEST(SecOC_Authenticate, AuthTruncation)
{
  SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
  // copy authentic_pdu_440 contents to msg_pdu_440
  copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

  GTEST_LOG_(INFO) << "\n***********kSecOcAuthTruncation**************\n";

  ara::com::secoc::VerificationStatusResult ret = ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
  uint16_t                                  dataID = 0xAB16;
  uint16_t freshnesslen = (mAuthCfg.mAuthCfgMap[dataID].freshnessValueTxLength == 0) ? mAuthCfg.mAuthCfgMap[dataID].freshnessValueLength
                                                                         : mAuthCfg.mAuthCfgMap[dataID].freshnessValueTxLength;
  freshnesslen = freshnesslen / 8U;
  uint16_t authLen      = (mAuthCfg.mAuthCfgMap[dataID].authInfoTxLength == 0) ? k_macLength : mAuthCfg.mAuthCfgMap[dataID].authInfoTxLength;
  authLen = authLen / 8U;

  ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440), dataID);

  /* Check whether Authentic message call is successful */
  ASSERT_EQ(ret, ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess);

  /* Check whether the length of secured message is as expected = authentic msg + trunc freshness len + trunc mac length
   */
  securedMsgLength = (uint32_t)(sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen(dataID));
  ASSERT_EQ(securedMsgLength, (sizeof(authentic_pdu_440) + freshnesslen + authLen));

  GTEST_LOG_(INFO) << "Generated Secured message is as expected\n";

  for (uint16_t i = 0u; i < securedMsgLength; i++)
    printf("%02X ", Msg_pdu_440[i]);

  GTEST_LOG_(INFO) << "\n****************TC End - kSecOcAuthTruncation****************\n";
}

/*Tc to check if no truncation(authenticator and freshnessvalue) is present*/
TEST(SecOC_Authenticate, TruncationOFF)
{
  SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
  // copy authentic_pdu_440 contents to msg_pdu_440
  copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

  GTEST_LOG_(INFO) << "\n*********TC Start - kSecOcTruncationOFF********\n";

  ara::com::secoc::VerificationStatusResult ret = ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
  uint16_t                                  dataID = 0xAB17;
  uint16_t freshnesslen = (mAuthCfg.mAuthCfgMap[dataID].freshnessValueTxLength == 0) ? mAuthCfg.mAuthCfgMap[dataID].freshnessValueLength
                                                                         : mAuthCfg.mAuthCfgMap[dataID].freshnessValueTxLength;
  freshnesslen = freshnesslen / 8;
  uint16_t authLen      = (mAuthCfg.mAuthCfgMap[dataID].authInfoTxLength == 0) ? k_macLength : mAuthCfg.mAuthCfgMap[dataID].authInfoTxLength;
  authLen = authLen / 8;
  ASSERT_TRUE(secocAuth && "secocAuth is valid");

  ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440), dataID);

  /* whether Authentic message call is successful */
  ASSERT_EQ(ret, ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess);

  securedMsgLength = (uint32_t)(sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen(dataID));

  /* Check whether the authentication size as returned by API is as expected */
  ASSERT_TRUE(secocAuth.SecOCGetAuthenticationLen(dataID) == (freshnesslen + authLen));

  GTEST_LOG_(INFO) << "Generated Secured message is as expected\n";

  for (auto i = 0u; i < securedMsgLength; i++)
    printf("%02X ", Msg_pdu_440[i]);

  GTEST_LOG_(INFO) << "\n*********TC End - kSecOcTruncationOFF********\n";
}

/* TC to check where FVM keeps returning non-recoverable error and attempt counter is exceeded*/
TEST(SecOC_Authenticate, AttemptCounterExceed)
{
  SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
  // copy authentic_pdu_440 contents to msg_pdu_440
  copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

  GTEST_LOG_(INFO) << "\n ****************TC Start - SecOcAttemptCounterExceed****************\n";
  uint16_t                                  dataID = 0x0027;
  ara::com::secoc::VerificationStatusResult ret = ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;

  ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440), dataID);

  /* whether Authentic message call is not successful */
  ASSERT_EQ(ret, ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure);

  GTEST_LOG_(INFO) << "\n ****************TC End - SecOcAttemptCounterExceed****************\n";
}

/* TC to check if authenticator is not truncated and no freshness value is provided*/
TEST(SecOC_Authenticate, NoFreshness)
{
  SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
  // copy authentic_pdu_440 contents to msg_pdu_440
  copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

  GTEST_LOG_(INFO) << "\n ****************TC Start - kSecOcNoFreshnessAuth****************\n";
  ara::com::secoc::VerificationStatusResult ret = ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
  uint16_t                                  dataID = 130;
  uint16_t freshnesslen = (mAuthCfg.mAuthCfgMap[dataID].freshnessValueTxLength == 0) ? mAuthCfg.mAuthCfgMap[dataID].freshnessValueLength
                                                                         : mAuthCfg.mAuthCfgMap[dataID].freshnessValueTxLength;
  freshnesslen = freshnesslen / 8;
  uint16_t authLen      = (mAuthCfg.mAuthCfgMap[dataID].authInfoTxLength == 0) ? k_macLength : mAuthCfg.mAuthCfgMap[dataID].authInfoTxLength;
  authLen = authLen / 8;

  ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440), dataID);

  /* whether Authentic message call is successful */
  ASSERT_EQ(ret, ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess);

  /* Check whether the length of secured message is as expected = authentic msg + trunc freshness len + trunc mac length
   */
  securedMsgLength = (uint32_t)(sizeof(authentic_pdu_440) + freshnesslen + authLen);
  ASSERT_EQ(securedMsgLength, (sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen(dataID)));

  /* Check whether the authentication length returned by API is as expected */
  ASSERT_TRUE(secocAuth.SecOCGetAuthenticationLen(dataID) == (freshnesslen + authLen));

  GTEST_LOG_(INFO) << "Generated Secured message is as expected\n" << std::endl;

  for (auto i = 0u; i < securedMsgLength; i++)
    printf("%02X ", Msg_pdu_440[i]);

  GTEST_LOG_(INFO) << "\n ****************TC End - kSecOcNoFreshnessAuth****************\n";
}

/*TC to check if authenticator is truncated and no freshness value is provided*/
TEST(SecOC_Authenticate, NoFreshnessAuthTrunc)
{
  SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
  // copy authentic_pdu_440 contents to msg_pdu_440
  copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

  GTEST_LOG_(INFO) << "\n ****************TC Start - kSecOcNoFreshnessAuthTrunc****************\n";
  ara::com::secoc::VerificationStatusResult ret = ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
  uint16_t                                  dataID = 0xAB18;

  ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440), dataID);

  /* whether Authentic message call is successful */
  ASSERT_EQ(ret, ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess);

  uint16_t freshnesslen = (mAuthCfg.mAuthCfgMap[dataID].freshnessValueTxLength == 0) ? mAuthCfg.mAuthCfgMap[dataID].freshnessValueLength
                                                                         : mAuthCfg.mAuthCfgMap[dataID].freshnessValueTxLength;
  freshnesslen = freshnesslen / 8;
  uint16_t authLen      = (mAuthCfg.mAuthCfgMap[dataID].authInfoTxLength == 0) ? k_macLength : mAuthCfg.mAuthCfgMap[dataID].authInfoTxLength;
  authLen = authLen / 8;


  /* Check whether the length of secured message is as expected = authentic msg + trunc freshness len + trunc mac length
   */
  securedMsgLength = (uint32_t)(sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen(dataID));
  ASSERT_EQ(securedMsgLength,
            (sizeof(authentic_pdu_440) + freshnesslen + authLen));

  GTEST_LOG_(INFO) << "Generated Secured message is as expected\n";

  for (auto i = 0u; i < securedMsgLength; i++)
    printf("%02X ", Msg_pdu_440[i]);

  GTEST_LOG_(INFO) << "\n ****************TC End - kSecOcNoFreshnessAuthTrunc****************\n";
}

/* TC to check if authenticator is not truncated ,freshness value is provided
and freshness Value is truncated */
TEST(SecOC_Authenticate, FreshnessTruncation)
{
  SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
  // copy authentic_pdu_440 contents to msg_pdu_440
  copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

  GTEST_LOG_(INFO) << "\n ****************TC Start - kSecOcFreshnessTruncation****************\n";
  ara::com::secoc::VerificationStatusResult ret = ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
  uint16_t                                  dataID = 0xAB19;
  uint16_t freshnesslen = (mAuthCfg.mAuthCfgMap[dataID].freshnessValueTxLength == 0) ? mAuthCfg.mAuthCfgMap[dataID].freshnessValueLength
                                                                         : mAuthCfg.mAuthCfgMap[dataID].freshnessValueTxLength;
  freshnesslen = freshnesslen / 8;
  uint16_t authLen      = (mAuthCfg.mAuthCfgMap[dataID].authInfoTxLength == 0) ? k_macLength : mAuthCfg.mAuthCfgMap[dataID].authInfoTxLength;
  authLen = authLen / 8;

  ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440), dataID);

  /* whether Authentic message call is successful */
  ASSERT_EQ(ret, ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess);

  /* Check whether the length of secured message is as expected = authentic msg + trunc freshness len + trunc mac length
   */
  securedMsgLength = (uint32_t)(sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen(dataID));
  ASSERT_TRUE(securedMsgLength == (sizeof(authentic_pdu_440) + freshnesslen + authLen));

  GTEST_LOG_(INFO) << "Generated Secured message is as expected\n";

  for (uint16_t i = 0u; i < securedMsgLength; i++)
    printf("%02X ", Msg_pdu_440[i]);

  GTEST_LOG_(INFO) << "\n ****************TC End - kSecOcFreshnessTruncation****************\n";
}

/* Test case for checking Invalid Instance of SecOCAuthenticate */
TEST(SecOC_Authenticate, InvalidInstance)
{
  /*Invalid Instance of secocAuth is created*/
  AuthCfg mAuthCfg{{{0xAB16, {32, 10, 16, 0}},
                                                               {10, {10, 18, 8, 4}},
                                                               {130, {0, 10, 16, 0}}},1};

  SecOCCryptoCfg mCsmMac{"CMAC/AES-128", "wolfssl", kSeOCKey};

  GTEST_LOG_(INFO) << "\n*********Test case for checking Invalid Instance of SecOCAuthenticate********\n";
  SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};

  if (!secocAuth)
    ASSERT_TRUE(true);
  else
    ASSERT_TRUE(false);
  GTEST_LOG_(INFO) << "\n********Success - Invalid Instance of SecOCAuthenticate***********\n";
}

TEST(SecOC_Authenticate, InvalidKeySlot)
{
  AuthCfg mAuthCfg{{{1, {5, 10, 8, 3}}, {10, {10, 18, 8, 4}}},1};
  GTEST_LOG_(INFO) << "\n ****************TC Start - Invalid Keyslot configuration****************\n";
  /* Create a CsmMac object with invalid keyslot */
  SecOCCryptoCfg mCsmMac{"CMAC/AES-128", "wolfssl", "/wrong_key_slot"};

  SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
  ASSERT_TRUE(!secocAuth);

  GTEST_LOG_(INFO) << "Invalid Keyslot - Successful" << endl;
  GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Authenticate, InvalidAlgorithm)
{
  AuthCfg mAuthCfg{{{1, {5, 10, 8, 3}}, {10, {10, 18, 8, 4}}},1};

  GTEST_LOG_(INFO) << "\n ****************TC Start - Wrong algorithm ****************\n";
  GTEST_LOG_(INFO) << "wrong algo" << endl;

  SecOCCryptoCfg mCsmMac{"algor", "wolfssl", kSeOCKey};

  SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
  ASSERT_TRUE(!secocAuth);

  GTEST_LOG_(INFO) << "wrong algo - Successful" << endl;
  GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Authenticate, InvalidProvider)
{
  AuthCfg mAuthCfg{{{1, {5, 10, 8, 3}}, {10, {10, 18, 8, 4}}},1};

  // wrong provider
  GTEST_LOG_(INFO) << "\n ****************TC Start - Wrong Provider ****************\n";

  SecOCCryptoCfg mCsmMac{"CMAC/AES-128", "HSM", kSeOCKey};

  SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
  ASSERT_TRUE(!secocAuth);

  GTEST_LOG_(INFO) << "Wrong provider - Successful" << endl;
  GTEST_LOG_(INFO) << "========================" << endl;
}



// test cases for authenticate build counter 
// SWS_CM_11275
TEST(SecOC_Authenticate, AuthenticateBuildCounter)
{
  std::uint16_t build_attempts = 3;
  AuthCfg mAuthCfg{{{1, {5, 10, 8, 3}}, {10, {10, 18, 8, 4}}},build_attempts};


  SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
  // copy authentic_pdu_440 contents to msg_pdu_440
  copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

  GTEST_LOG_(INFO) << "\n ****************TC Start - SecOc build Attempt Counter  Exceed****************\n";
  uint16_t                                  dataID = 0x0027;
  ara::com::secoc::VerificationStatusResult ret = ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;

  ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440), dataID);

  /* whether Authentic message call is not successful */
  ASSERT_EQ(ret, ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure);

  GTEST_LOG_(INFO) << "\n ****************TC End - SecOcAttemptCounterExceed****************\n";
}
