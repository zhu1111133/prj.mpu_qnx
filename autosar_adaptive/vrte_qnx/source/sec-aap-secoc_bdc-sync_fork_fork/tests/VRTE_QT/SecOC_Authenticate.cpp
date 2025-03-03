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

#include <cassert>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <secoc/SecOC.hpp>
#include <secoc/SecOCAuthenticate.hpp>
#include <secoc/SecOCMAC.hpp>
#include <secoc/SecOCVerify.hpp>

#include "test_util.hpp"
#include "gtest/gtest.h"

using namespace bosch::vrte::sec::secoc;
using namespace std;

AuthCfg mAuthCfg_1{{1, 40, 10, 64, 24}, 3};
AuthCfg mAuthCfg_10{{10, 80, 18, 64, 32}, 3};
AuthCfg mAuthCfg_25{{0x25, 64, 0x0012, 64, 8}, 3};
AuthCfg mAuthCfg_26{{0x26, 64, 0x0011, 64, 8}, 3};
AuthCfg mAuthCfg_27{{0x27, 64, 0x0013, 64, 8}, 3};
AuthCfg mAuthCfg_AB16{{0xAB16, 80, 10, 64, 0}, 3};
AuthCfg mAuthCfg_AB17{{0xAB17, 0, 10, 64, 0}, 3};
AuthCfg mAuthCfg_AB18{{0xAB18, 48, 10, 0, 0}, 3};
AuthCfg mAuthCfg_AB19{{0xAB19, 0, 10, 64, 40}, 3};
AuthCfg mAuthCfg_130{{130, 0, 10, 0, 0}, 3};

SecOCCryptoCfg mCsmMac{"CMAC/AES-128", "", kSeOCKey};
uint8_t Msg_pdu_440[256] = {};
uint32_t securedMsgLength;

/* TC to check for condition where both authentication and freshness value is truncated */
TEST(SecOC_Authenticate, SecOCTruncationON)
{
    SecOCAuthenticate secocAuth{mAuthCfg_25, mCsmMac};
    // copy authentic_pdu_440 contents to msg_pdu_440
    copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);
    GTEST_LOG_(INFO) << "\n ****************TC Start - kSecOcTruncationON****************\n";
    SecOcStatusResult ret = SecOcStatusResult::kSecOcVerificationSuccess;

    ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440));

    /* whether Authentic message call is successful */
    ASSERT_EQ(ret, SecOcStatusResult::kSecOcVerificationSuccess);

    /* Check whether the length of secured message is as expected = authentic msg + trunc freshness
     * len + trunc mac length
     */
    ASSERT_TRUE(sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440) ==
                (sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen()));

    /* Check generated secured message is as expected */
    ASSERT_TRUE(equal(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440,
                      secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440 +
                          sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440),
                      Msg_pdu_440));

    GTEST_LOG_(INFO) << "Generated Secured message is as expected\n";

    securedMsgLength =
        (uint32_t)(sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen());

    for (uint16_t i = 0u; i < securedMsgLength; i++)
        printf("%02X ", Msg_pdu_440[i]);

    GTEST_LOG_(INFO) << "\n ****************TC End - kSecOcTruncationON****************\n";
}

/* TC to check for condition where both authentication and freshness value is truncated */
TEST(SecOC_Authenticate, SecOCTruncationON_ImplicitCryptoProvider)
{
    ara::core::String algorithm{mCsmMac.authAlgo};
    SecOCAuthenticate secocAuth{mAuthCfg_25, algorithm, kSecOCMachineKeySlotISpec};
    // copy authentic_pdu_440 contents to msg_pdu_440
    copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);
    GTEST_LOG_(INFO) << "\n ****************TC Start - "
                        "kSecOcTruncationON_ImplicitCryptoProvider****************\n";
    SecOcStatusResult ret = SecOcStatusResult::kSecOcVerificationSuccess;

    ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440));

    /* whether Authentic message call is successful */
    ASSERT_EQ(ret, SecOcStatusResult::kSecOcVerificationSuccess);

    /* Check whether the length of secured message is as expected = authentic msg + trunc freshness
     * len + trunc mac length
     */
    ASSERT_TRUE(sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440) ==
                (sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen()));

    /* Check generated secured message is as expected */
    ASSERT_TRUE(equal(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440,
                      secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440 +
                          sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440),
                      Msg_pdu_440));

    GTEST_LOG_(INFO) << "Generated Secured message is as expected\n";

    securedMsgLength =
        (uint32_t)(sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen());

    for (uint16_t i = 0u; i < securedMsgLength; i++)
        printf("%02X ", Msg_pdu_440[i]);

    GTEST_LOG_(INFO) << "\n ****************TC End - "
                        "kSecOcTruncationON_ImplicitCryptoProvider****************\n";
}

//
///*TC to check for condition where FVM returns non-recoverable error*/
TEST(SecOC_Authenticate, FreshnessFailure)
{
    SecOCAuthenticate secocAuth{mAuthCfg_26, mCsmMac};
    // copy authentic_pdu_440 contents to msg_pdu_440
    copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

    GTEST_LOG_(INFO) << "\n ****************TC Start - SecOcFreshnessFailure****************\n";

    SecOcStatusResult ret = SecOcStatusResult::kSecOcVerificationSuccess;

    ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440));

    /* whether Authentic message call is not successful */
    ASSERT_EQ(ret, SecOcStatusResult::kSecOcVerificationFailure);

    GTEST_LOG_(INFO) << "\n ****************TC End - SecOcFreshnessFailure****************\n";
}

///*TC to check if authenticator is truncated ,freshness value is provided
//    and freshness Value is not truncated*/
TEST(SecOC_Authenticate, AuthTruncation)
{
    SecOCAuthenticate secocAuth{mAuthCfg_AB16, mCsmMac};
    // copy authentic_pdu_440 contents to msg_pdu_440
    copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

    GTEST_LOG_(INFO) << "\n***********kSecOcAuthTruncation**************\n";

    SecOcStatusResult ret = SecOcStatusResult::kSecOcVerificationSuccess;

    uint16_t freshnesslen = (mAuthCfg_AB16.authenticatorCfg.freshnessValueTxLength == 0) ?
                                mAuthCfg_AB16.authenticatorCfg.freshnessValueLength :
                                mAuthCfg_AB16.authenticatorCfg.freshnessValueTxLength;
    freshnesslen = freshnesslen / 8U;
    uint16_t authLen = (mAuthCfg_AB16.authenticatorCfg.authInfoTxLength == 0) ?
                           k_macLength :
                           mAuthCfg_AB16.authenticatorCfg.authInfoTxLength;
    authLen = authLen / 8U;

    ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440));

    /* Check whether Authentic message call is successful */
    ASSERT_EQ(ret, SecOcStatusResult::kSecOcVerificationSuccess);

    /* Check whether the length of secured message is as expected = authentic msg + trunc freshness
     * len + trunc mac length
     */
    securedMsgLength =
        (uint32_t)(sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen());
    ASSERT_EQ(securedMsgLength, (sizeof(authentic_pdu_440) + freshnesslen + authLen));

    GTEST_LOG_(INFO) << "Generated Secured message is as expected\n";

    for (uint16_t i = 0u; i < securedMsgLength; i++)
        printf("%02X ", Msg_pdu_440[i]);

    GTEST_LOG_(INFO) << "\n****************TC End - kSecOcAuthTruncation****************\n";
}

///*Tc to check if no truncation(authenticator and freshnessvalue) is present*/
TEST(SecOC_Authenticate, TruncationOFF)
{
    SecOCAuthenticate secocAuth{mAuthCfg_AB17, mCsmMac};
    // copy authentic_pdu_440 contents to msg_pdu_440
    copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

    GTEST_LOG_(INFO) << "\n*********TC Start - kSecOcTruncationOFF********\n";

    SecOcStatusResult ret = SecOcStatusResult::kSecOcVerificationSuccess;
    uint16_t freshnesslen = (mAuthCfg_AB17.authenticatorCfg.freshnessValueTxLength == 0) ?
                                mAuthCfg_AB17.authenticatorCfg.freshnessValueLength :
                                mAuthCfg_AB17.authenticatorCfg.freshnessValueTxLength;
    freshnesslen = freshnesslen / 8;
    uint16_t authLen = (mAuthCfg_AB17.authenticatorCfg.authInfoTxLength == 0) ?
                           k_macLength :
                           mAuthCfg_AB17.authenticatorCfg.authInfoTxLength;
    authLen = authLen / 8;
    ASSERT_TRUE(secocAuth && "secocAuth is valid");

    ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440));

    /* whether Authentic message call is successful */
    ASSERT_EQ(ret, SecOcStatusResult::kSecOcVerificationSuccess);

    securedMsgLength =
        (uint32_t)(sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen());

    /* Check whether the authentication size as returned by API is as expected */
    ASSERT_TRUE(secocAuth.SecOCGetAuthenticationLen() == (freshnesslen + authLen));

    GTEST_LOG_(INFO) << "Generated Secured message is as expected\n";

    for (auto i = 0u; i < securedMsgLength; i++)
        printf("%02X ", Msg_pdu_440[i]);

    GTEST_LOG_(INFO) << "\n*********TC End - kSecOcTruncationOFF********\n";
}

///* TC to check where FVM keeps returning non-recoverable error and attempt counter is exceeded*/
TEST(SecOC_Authenticate, AttemptCounterExceed)
{
    SecOCAuthenticate secocAuth{mAuthCfg_27, mCsmMac};
    // copy authentic_pdu_440 contents to msg_pdu_440
    copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

    GTEST_LOG_(INFO) << "\n ****************TC Start - SecOcAttemptCounterExceed****************\n";
    SecOcStatusResult ret = SecOcStatusResult::kSecOcVerificationSuccess;

    ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440));

    /* whether Authentic message call is not successful */
    ASSERT_EQ(ret, SecOcStatusResult::kSecOcVerificationFailure);

    GTEST_LOG_(INFO) << "\n ****************TC End - SecOcAttemptCounterExceed****************\n";
}

///* TC to check if authenticator is not truncated and no freshness value is provided*/
TEST(SecOC_Authenticate, NoFreshness)
{
    SecOCAuthenticate secocAuth{mAuthCfg_130, mCsmMac};
    // copy authentic_pdu_440 contents to msg_pdu_440
    copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

    GTEST_LOG_(INFO) << "\n ****************TC Start - kSecOcNoFreshnessAuth****************\n";
    SecOcStatusResult ret = SecOcStatusResult::kSecOcVerificationSuccess;

    uint16_t freshnesslen = (mAuthCfg_130.authenticatorCfg.freshnessValueTxLength == 0) ?
                                mAuthCfg_130.authenticatorCfg.freshnessValueLength :
                                mAuthCfg_130.authenticatorCfg.freshnessValueTxLength;
    freshnesslen = freshnesslen / 8;
    uint16_t authLen = (mAuthCfg_130.authenticatorCfg.authInfoTxLength == 0) ?
                           k_macLength :
                           mAuthCfg_130.authenticatorCfg.authInfoTxLength;
    authLen = authLen / 8;

    ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440));

    /* whether Authentic message call is successful */
    ASSERT_EQ(ret, SecOcStatusResult::kSecOcVerificationSuccess);

    /* Check whether the length of secured message is as expected = authentic msg + trunc
    freshness
     * len + trunc mac length
     */
    securedMsgLength = (uint32_t)(sizeof(authentic_pdu_440) + freshnesslen + authLen);
    ASSERT_EQ(securedMsgLength,
              (sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen()));

    /* Check whether the authentication length returned by API is as expected */
    ASSERT_TRUE(secocAuth.SecOCGetAuthenticationLen() == (freshnesslen + authLen));

    GTEST_LOG_(INFO) << "Generated Secured message is as expected\n" << std::endl;

    for (auto i = 0u; i < securedMsgLength; i++)
        printf("%02X ", Msg_pdu_440[i]);

    GTEST_LOG_(INFO) << "\n ****************TC End - kSecOcNoFreshnessAuth****************\n";
}

///*TC to check if authenticator is truncated and no freshness value is provided*/
TEST(SecOC_Authenticate, NoFreshnessAuthTrunc)
{
    SecOCAuthenticate secocAuth{mAuthCfg_AB18, mCsmMac};
    // copy authentic_pdu_440 contents to msg_pdu_440
    copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

    GTEST_LOG_(INFO)
        << "\n ****************TC Start - kSecOcNoFreshnessAuthTrunc****************\n";
    SecOcStatusResult ret = SecOcStatusResult::kSecOcVerificationSuccess;

    ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440));

    /* whether Authentic message call is successful */
    ASSERT_EQ(ret, SecOcStatusResult::kSecOcVerificationSuccess);

    uint16_t freshnesslen = (mAuthCfg_AB18.authenticatorCfg.freshnessValueTxLength == 0) ?
                                mAuthCfg_AB18.authenticatorCfg.freshnessValueLength :
                                mAuthCfg_AB18.authenticatorCfg.freshnessValueTxLength;
    freshnesslen = freshnesslen / 8;
    uint16_t authLen = (mAuthCfg_AB18.authenticatorCfg.authInfoTxLength == 0) ?
                           k_macLength :
                           mAuthCfg_AB18.authenticatorCfg.authInfoTxLength;
    authLen = authLen / 8;

    /* Check whether the length of secured message is as expected = authentic msg + trunc
    freshness
     * len + trunc mac length
     */
    securedMsgLength =
        (uint32_t)(sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen());
    ASSERT_EQ(securedMsgLength, (sizeof(authentic_pdu_440) + freshnesslen + authLen));

    GTEST_LOG_(INFO) << "Generated Secured message is as expected\n";

    for (auto i = 0u; i < securedMsgLength; i++)
        printf("%02X ", Msg_pdu_440[i]);

    GTEST_LOG_(INFO) << "\n ****************TC End -kSecOcNoFreshnessAuthTrunc****************\n";
}

///* TC to check if authenticator is not truncated ,freshness value is provided
// and freshness Value is truncated */
TEST(SecOC_Authenticate, FreshnessTruncation)
{
    SecOCAuthenticate secocAuth{mAuthCfg_AB19, mCsmMac};
    // copy authentic_pdu_440 contents to msg_pdu_440
    copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

    GTEST_LOG_(INFO) << "\n ****************TC Start - kSecOcFreshnessTruncation****************\n";
    SecOcStatusResult ret = SecOcStatusResult::kSecOcVerificationSuccess;

    uint16_t freshnesslen = (mAuthCfg_AB19.authenticatorCfg.freshnessValueTxLength == 0) ?
                                mAuthCfg_AB19.authenticatorCfg.freshnessValueLength :
                                mAuthCfg_AB19.authenticatorCfg.freshnessValueTxLength;
    freshnesslen = freshnesslen / 8;
    uint16_t authLen = (mAuthCfg_AB19.authenticatorCfg.authInfoTxLength == 0) ?
                           k_macLength :
                           mAuthCfg_AB19.authenticatorCfg.authInfoTxLength;
    authLen = authLen / 8;

    ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440));

    /* whether Authentic message call is successful */
    ASSERT_EQ(ret, SecOcStatusResult::kSecOcVerificationSuccess);

    /* Check whether the length of secured message is as expected = authentic msg + trunc
    freshness
     * len + trunc mac length
     */
    securedMsgLength =
        (uint32_t)(sizeof(authentic_pdu_440) + secocAuth.SecOCGetAuthenticationLen());
    ASSERT_TRUE(securedMsgLength == (sizeof(authentic_pdu_440) + freshnesslen + authLen));

    GTEST_LOG_(INFO) << "Generated Secured message is as expected\n";

    for (uint16_t i = 0u; i < securedMsgLength; i++)
        printf("%02X ", Msg_pdu_440[i]);

    GTEST_LOG_(INFO) << "\n ****************TC End - kSecOcFreshnessTruncation****************\n";
}

///* Test case for checking Invalid Instance of SecOCAuthenticate */
TEST(SecOC_Authenticate, InvalidInstance)
{
    /*Invalid Instance of secocAuth is created*/
    AuthCfg mAuthCfg{{0xAB16, 32, 10, 16, 12}, 1};

    SecOCCryptoCfg mCsmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", kSeOCKey};

    GTEST_LOG_(INFO)
        << "\n*********Test case for checking Invalid Instance of SecOCAuthenticate********\n";
    SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};

    if (!secocAuth)
        ASSERT_TRUE(true);
    else
        ASSERT_TRUE(false);
    GTEST_LOG_(INFO) << "\n********Success - Invalid Instance of SecOCAuthenticate***********\n";
}

TEST(SecOC_Authenticate, InvalidKeySlot)
{
    AuthCfg mAuthCfg{{1, 5, 10, 8, 3}, 1};
    GTEST_LOG_(INFO)
        << "\n ****************TC Start - Invalid Keyslot configuration****************\n";
    /* Create a CsmMac object with invalid keyslot */
    SecOCCryptoCfg mCsmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "/wrong_key_slot"};

    SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
    ASSERT_TRUE(!secocAuth);

    GTEST_LOG_(INFO) << "Invalid Keyslot - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Authenticate, InvalidAlgorithm)
{
    AuthCfg mAuthCfg{{1, 5, 10, 8, 3}, 1};

    GTEST_LOG_(INFO) << "\n ****************TC Start - Wrong algorithm ****************\n";
    GTEST_LOG_(INFO) << "wrong algo" << endl;

    SecOCCryptoCfg mCsmMac{"algor", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", kSeOCKey};

    SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
    ASSERT_TRUE(!secocAuth);

    GTEST_LOG_(INFO) << "wrong algo - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Authenticate, InvalidProvider)
{
    AuthCfg mAuthCfg{{1, 5, 10, 8, 3}, 1};

    // wrong provider
    GTEST_LOG_(INFO) << "\n ****************TC Start - Wrong Provider ****************\n";

    SecOCCryptoCfg mCsmMac{"CMAC/AES-128", "HSM", kSeOCKey};

    SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
    ASSERT_TRUE(!secocAuth);

    GTEST_LOG_(INFO) << "Wrong provider - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

//// test cases for authenticate build counter
//// SWS_CM_11275
TEST(SecOC_Authenticate, AuthenticateBuildCounter)
{
    std::uint16_t build_attempts = 3;
    AuthCfg mAuthCfg{{1, 5, 10, 8, 3}, build_attempts};

    SecOCAuthenticate secocAuth{mAuthCfg, mCsmMac};
    // copy authentic_pdu_440 contents to msg_pdu_440
    copy(authentic_pdu_440, authentic_pdu_440 + sizeof(authentic_pdu_440), Msg_pdu_440);

    GTEST_LOG_(INFO) << "\n ****************TC Start - SecOc build Attempt Counter  "
                        "Exceed****************\n";

    SecOcStatusResult ret = SecOcStatusResult::kSecOcVerificationSuccess;

    ret = secocAuth.SecOCAuthenticateMessage(Msg_pdu_440, sizeof(authentic_pdu_440));
    ASSERT_EQ(ret, SecOcStatusResult::kSecOcVerificationSuccess);

    GTEST_LOG_(INFO) << "\n ****************TC End - SecOcAttemptCounterExceed****************\n";
}
