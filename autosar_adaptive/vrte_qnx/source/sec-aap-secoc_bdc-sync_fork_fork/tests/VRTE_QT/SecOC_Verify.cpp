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

#include <iostream>
#include <secoc/SecOC.hpp>
#include <secoc/SecOCAuthenticate.hpp>
#include <secoc/SecOCMAC.hpp>
#include <secoc/SecOCVerify.hpp>

#include <cassert>
#include <cstddef>
#include <iomanip>

#include "test_util.hpp"
#include "gtest/gtest.h"

using namespace bosch::vrte::sec::secoc;
using namespace std;

std::uint16_t TestData_AuthenticationBuildAttempts = 10;
std::uint16_t TestData_VerifyAttempts = 10;

VerifyCfg authCfg_25{{0x0025, 64, 0, 64, 8},
                     TestData_AuthenticationBuildAttempts,
                     TestData_VerifyAttempts};
// , {0x0026, {64, 0, 64, 8}}, {0x0027, {64, 0, 64, 8}}},
SecOCCryptoCfg csmMac{"CMAC/AES-128", "", kSeOCKey};

TEST(SecOC_Verify, WrongFreshnessValue)
{
    SecOCVerify secocVerify{authCfg_25, csmMac};
    // wrong freshness value
    GTEST_LOG_(INFO) << "wrong freshness value" << endl;

    uint8_t* pSecuredMsg = (uint8_t*)secured_pdu_wrong_freshnessValue;
    uint32_t securedMsgLength = sizeof(secured_pdu_wrong_freshnessValue);

    auto retCode = secocVerify.SecOCVerifyMessage(pSecuredMsg, securedMsgLength);

    ASSERT_EQ(SecOcStatusResult::kSecOcFreshnessFailure, retCode);

    GTEST_LOG_(INFO) << "wrong freshness value - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify, VerificationSuccess)
{
    // success
    GTEST_LOG_(INFO) << "success" << endl;
    SecOCVerify secocVerify{authCfg_25, csmMac};

    uint8_t* pSecuredMsg = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
    uint32_t securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);

    auto retCode = secocVerify.SecOCVerifyMessage(pSecuredMsg, securedMsgLength);

    /* Check whether the length of authentication part is as expected */
    ASSERT_EQ(secocVerify.SecOCGetAuthenticationLen(), 9);

    ASSERT_TRUE(SecOcStatusResult::kSecOcVerificationSuccess == retCode &&
                "SecOCVerifyMessage successfull");

    GTEST_LOG_(INFO) << "success - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify, VerificationSuccess_ImplicitCryptoProvider)
{
    // success
    GTEST_LOG_(INFO) << "success" << endl;
    ara::core::String algorithm{csmMac.authAlgo};
    SecOCVerify secocVerify{authCfg_25, algorithm, kSecOCMachineKeySlotISpec};

    uint8_t* pSecuredMsg = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
    uint32_t securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);

    auto retCode = secocVerify.SecOCVerifyMessage(pSecuredMsg, securedMsgLength);

    /* Check whether the length of authentication part is as expected */
    ASSERT_EQ(secocVerify.SecOCGetAuthenticationLen(), 9);

    ASSERT_TRUE(SecOcStatusResult::kSecOcVerificationSuccess == retCode &&
                "SecOCVerifyMessage successfull");

    GTEST_LOG_(INFO) << "success - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify, WrongAuthenticator)
{
    // wrong authenticator
    SecOCVerify secocVerify{authCfg_25, csmMac};

    uint8_t* pSecuredMsg = (uint8_t*)secured_pdu_wrong_authenticator;
    uint32_t securedMsgLength = sizeof(secured_pdu_wrong_authenticator);

    auto retCode = secocVerify.SecOCVerifyMessage(pSecuredMsg, securedMsgLength);

    ASSERT_EQ(SecOcStatusResult::kSecOcVerificationFailure, retCode);

    GTEST_LOG_(INFO) << "wrong authenticator - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify, InvalidKeySlot)
{
    VerifyCfg mAuthCfg{{1, 64, 10, 64, 0}, 2, 2};

    GTEST_LOG_(INFO)
        << "\n ****************TC Start - Invalid Keyslot configuration****************\n";
    /* Create a CsmMac object with invalid keyslot */
    SecOCCryptoCfg mCsmMac{"CMAC/AES-128", "", "/wrong_key_slot"};

    SecOCVerify secocVerify{mAuthCfg, mCsmMac};
    ASSERT_TRUE(!secocVerify);

    GTEST_LOG_(INFO) << "Invalid Keyslot - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify, WrongAlgorithm)
{
    VerifyCfg mAuthCfg{{1, 64, 10, 64, 0}, 2, 2};

    GTEST_LOG_(INFO) << "\n ****************TC Start - Wrong algorithm ****************\n";
    GTEST_LOG_(INFO) << "wrong algo" << endl;

    SecOCCryptoCfg mCsmMac{"algor", "", kSeOCKey};

    SecOCVerify secocVerify{mAuthCfg, mCsmMac};
    ASSERT_TRUE(!secocVerify);

    GTEST_LOG_(INFO) << "wrong algo - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify, WrongProvider)
{
    VerifyCfg mAuthCfg{{1, 64, 10, 64, 0}, 2, 2};

    // wrong provider
    GTEST_LOG_(INFO) << "\n ****************TC Start - Wrong Provider ****************\n";

    SecOCCryptoCfg mCsmMac{"CMAC/AES-128", "HSM", kSeOCKey};

    SecOCVerify secocVerify{mAuthCfg, mCsmMac};
    ASSERT_TRUE(!secocVerify);

    GTEST_LOG_(INFO) << "Wrong provider - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify, WrongConfiguration)
{
    // wrong configuration
    GTEST_LOG_(INFO) << "wrong configuration" << endl;

    VerifyCfg mAuthCfg{{0x0025, 64, 0, 64, 88}, 10, 10};

    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", kSeOCKey};

    SecOCVerify secocVerify{mAuthCfg, csmMac};

    ASSERT_TRUE(!secocVerify && "secocVerify is not valid");
    GTEST_LOG_(INFO) << "wrong configuration - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}
