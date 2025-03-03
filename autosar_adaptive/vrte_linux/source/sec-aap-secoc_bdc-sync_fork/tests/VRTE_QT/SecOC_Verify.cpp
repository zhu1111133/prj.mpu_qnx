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

std::uint16_t TestData_AuthenticationBuildAttempts = 10;
std::uint16_t TestData_VerifyAttempts              = 10;

VerifyCfg authCfg{{{0x0025, {64, 0, 64, 8}}, {0x0026, {64, 0, 64, 8}}, {0x0027, {64, 0, 64, 8}}},
                  TestData_AuthenticationBuildAttempts,
                  TestData_VerifyAttempts};

SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", kSeOCKey};


TEST(SecOC_Verify, WrongDataId)
{
     SecOCVerify secocVerify{authCfg, csmMac, true};
    // wrong dataid SecOCVerifyStatusOverride
    GTEST_LOG_(INFO) << "wrong dataid SecOCVerifyStatusOverride" << endl;

    auto retCode = secocVerify.SecOCVerifyStatusOverride(0x0028, OverrideStatus::kSecOcOverridePassUntilNotice, 0);

    ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure == retCode &&
           "SecOCVerifyStatusOverride successfull - set drop");

    GTEST_LOG_(INFO) << "wrong dataid SecOCVerifyStatusOverride - Successful" << endl;

    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify, WrongFreshnessValue)
{
    SecOCVerify secocVerify{authCfg, csmMac, true};
    // wrong freshness value
    GTEST_LOG_(INFO) << "wrong freshness value" << endl;

    uint16_t dataId           = 0x0025;
    uint8_t* pSecuredMsg      = (uint8_t*)secured_pdu_wrong_freshnessValue;
    uint32_t securedMsgLength = sizeof(secured_pdu_wrong_freshnessValue);

    auto retCode = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

    ASSERT_EQ(ara::com::secoc::VerificationStatusResult::kSecOcFreshnessFailure, retCode);

    GTEST_LOG_(INFO) << "wrong freshness value - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify, VerificationSuccess)
{
    // success
    GTEST_LOG_(INFO) << "success" << endl;
    SecOCVerify secocVerify{authCfg, csmMac, true};
    uint16_t dataId           = 0x0025;
    uint8_t* pSecuredMsg      = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
    uint32_t securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);

    auto retCode = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

    /* Check whether the length of authentication part is as expected */
    ASSERT_EQ(secocVerify.SecOCGetAuthenticationLen(dataId), 9);

    ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
           "SecOCVerifyMessage successfull");

    GTEST_LOG_(INFO) << "success - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify, WrongAuthenticator)
{
    // wrong authenticator
    SecOCVerify secocVerify{authCfg, csmMac, true};
    uint16_t dataId           = 0x0025;
    uint8_t* pSecuredMsg      = (uint8_t*)secured_pdu_wrong_authenticator;
    uint32_t securedMsgLength = sizeof(secured_pdu_wrong_authenticator);

    auto retCode = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

    ASSERT_EQ(ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure, retCode);

    GTEST_LOG_(INFO) << "wrong authenticator - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify, Success_DropTillNotice)
{
    // success - drop till notice - success
    SecOCVerify secocVerify{authCfg, csmMac, true};
    GTEST_LOG_(INFO) << "success - drop till notice - success" << endl;

    uint16_t dataId           = 0x0025;
    uint8_t* pSecuredMsg      = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
    uint32_t securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);

    auto retCode = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

    ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
           "SecOCVerifyMessage successfull - regular behaviour");

    retCode = secocVerify.SecOCVerifyStatusOverride(dataId, OverrideStatus::kSecOcOverrideDropUntilNotice, 0);

    ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
           "SecOCVerifyStatusOverride successfull - set drop");

    retCode = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

    ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcNoVerification == retCode &&
           "SecOCVerifyMessage successfull - no verification");

    retCode = secocVerify.SecOCVerifyStatusOverride(dataId, OverrideStatus::kSecOcOverrideCancel, 0);

    ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
           "SecOCVerifyStatusOverride successfull - reset behaviour");

    retCode = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

    ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
           "SecOCVerifyMessage successfull");

    GTEST_LOG_(INFO) << "success - drop till notice - success - Successful" << endl;

    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify, Success_PassTillNotice)
{
    // success - pass till notice - success
    SecOCVerify secocVerify{authCfg, csmMac, true};
    uint16_t dataId           = 0x0025;
    uint8_t* pSecuredMsg      = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
    uint32_t securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);

    auto retCode = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

    ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
           "SecOCVerifyMessage successfull - regular behaviour");

    retCode = secocVerify.SecOCVerifyStatusOverride(dataId, OverrideStatus::kSecOcOverridePassUntilNotice, 0);

    ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
           "SecOCVerifyStatusOverride successfull - set drop");

    retCode = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

    ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
           "SecOCVerifyMessage successfull - no error");

    retCode = secocVerify.SecOCVerifyStatusOverride(dataId, OverrideStatus::kSecOcOverrideCancel, 0);

    ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
           "SecOCVerifyStatusOverride successfull - reset behaviour");

    retCode = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

    ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
           "SecOCVerifyMessage successfull");

    GTEST_LOG_(INFO) << "success - pass till notice - success - Successful" << endl;

    GTEST_LOG_(INFO) << "========================" << endl;
}

// for override verification

// these 2 below are already covered
/*
TEST(SecOC_Verify,Success_kSecOcOverrideDropUntilNotice){}
TEST(SecOC_Verify,Success_kSecOcOverridePassUntilNotice){}
*/

TEST(SecOC_Verify, Success_kSecOcOverridePassUntilLimit)
{
  // success - pass till notice - success
  SecOCVerify secocVerify{authCfg, csmMac, true};
  uint16_t    dataId           = 0x0025;
  uint8_t*    pSecuredMsg      = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
  uint32_t    securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);

  auto retCode = secocVerify.SecOCVerifyStatusOverride(dataId, OverrideStatus::kSecOcOverridePassUntilLimit, 10);

  ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
              "SecOCVerifyStatusOverride successfull - set Pass until limit");

  retCode = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

  ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
              "SecOCVerifyMessage successfull - Success_kSecOcOverridePassUntilLimit");
}

TEST(SecOC_Verify, Success_kSecOcOverrideDropUntilLimit)
{

  SecOCVerify secocVerify{authCfg, csmMac, true};
  uint16_t    dataId           = 0x0025;
  uint8_t*    pSecuredMsg      = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
  uint32_t    securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);

  auto retCode = secocVerify.SecOCVerifyStatusOverride(dataId, OverrideStatus::kSecOcOverrideDropUntilLimit, 10);
  retCode      = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

  ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcNoVerification == retCode &&
              "SecOCVerifyMessage successfull - Success_kSecOcOverrideDropUntilLimit");
}

TEST(SecOC_Verify, Success_kSecOcOverrideSkipUntilLimit)
{
  SecOCVerify secocVerify{authCfg, csmMac, true};
  uint16_t    dataId           = 0x0025;
  uint8_t*    pSecuredMsg      = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
  uint32_t    securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);

  auto retCode = secocVerify.SecOCVerifyStatusOverride(dataId, OverrideStatus::kSecOcOverrideSkipUntilLimit, 10);
  retCode      = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

  ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcNoVerification == retCode &&
              "SecOCVerifyMessage successfull :  - Success_kSecOcOverrideSkipUntilLimit ");
}

TEST(SecOC_Verify, Success_kSecOcOverrideSkipUntilNotice)
{
  SecOCVerify secocVerify{authCfg, csmMac, true};
  uint16_t    dataId           = 0x0025;
  uint8_t*    pSecuredMsg      = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
  uint32_t    securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);
  auto        retCode = secocVerify.SecOCVerifyStatusOverride(dataId, OverrideStatus::kSecOcOverrideSkipUntilNotice, 0);

  retCode = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

  ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcNoVerification == retCode &&
              "SecOCVerifyMessage successfull : -Success_kSecOcOverrideSkipUntilNotice ");
}

TEST(SecOC_Verify, Success_kSecOcOverrideCancel)
{
  SecOCVerify secocVerify{authCfg, csmMac, true};
  uint16_t    dataId           = 0x0025;
  uint8_t*    pSecuredMsg      = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
  uint32_t    securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);
  auto        retCode = secocVerify.SecOCVerifyStatusOverride(dataId, OverrideStatus::kSecOcOverrideSkipUntilNotice, 0);
  retCode = secocVerify.SecOCVerifyStatusOverride(dataId, OverrideStatus::kSecOcOverrideCancel, 0);

  ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
           "SecOCVerifyStatusOverride successfull - reset behaviour");

  retCode = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

  ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
              "SecOCVerifyStatusOverride cancel - Success_kSecOcOverrideCancel");
}

//=== failure cases for override status

TEST(SecOC_Verify, Failure_kSecOcOverridePassUntilLimit)
{
  // wrong authenticator
  SecOCVerify secocVerify{authCfg, csmMac, true};
  uint16_t    dataId           = 0x0025;
  uint8_t*    pSecuredMsg      = (uint8_t*)secured_pdu_wrong_authenticator;
  uint32_t    securedMsgLength = sizeof(secured_pdu_wrong_authenticator);
  auto        retCode = secocVerify.SecOCVerifyStatusOverride(dataId, OverrideStatus::kSecOcOverridePassUntilLimit, 10);

  ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess == retCode &&
              "SecOCVerifyStatusOverride successfull - set Pass until limit");

  retCode = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

  ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailureOverwritten == retCode &&
              "SecOCVerifyMessage successfull - Failure_kSecOcOverridePassUntilLimit");
}

TEST(SecOC_Verify, Failure_kSecOcOverrideDropUntilLimit)
{

  // wrong authenticator
  SecOCVerify secocVerify{authCfg, csmMac, true};
  uint16_t    dataId           = 0x0025;
  uint8_t*    pSecuredMsg      = (uint8_t*)secured_pdu_wrong_authenticator;
  uint32_t    securedMsgLength = sizeof(secured_pdu_wrong_authenticator);
  auto        retCode = secocVerify.SecOCVerifyStatusOverride(dataId, OverrideStatus::kSecOcOverrideDropUntilLimit, 10);
  retCode             = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

  ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcNoVerification == retCode &&
              "SecOCVerifyMessage successfull - Failure_kSecOcOverrideDropUntilLimit");
}

TEST(SecOC_Verify, Failure_kSecOcOverrideSkipUntilLimit)
{
  // wrong authenticator
  SecOCVerify secocVerify{authCfg, csmMac, true};
  uint16_t    dataId           = 0x0025;
  uint8_t*    pSecuredMsg      = (uint8_t*)secured_pdu_wrong_authenticator;
  uint32_t    securedMsgLength = sizeof(secured_pdu_wrong_authenticator);
  auto        retCode = secocVerify.SecOCVerifyStatusOverride(dataId, OverrideStatus::kSecOcOverrideSkipUntilLimit, 10);
  retCode             = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

  ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcNoVerification == retCode &&
              "SecOCVerifyMessage successfull :  - Failure_kSecOcOverrideSkipUntilLimit ");
}

TEST(SecOC_Verify, Failure_kSecOcOverrideSkipUntilNotice)
{
  // wrong authenticator
  SecOCVerify secocVerify{authCfg, csmMac, true};
  uint16_t    dataId           = 0x0025;
  uint8_t*    pSecuredMsg      = (uint8_t*)secured_pdu_wrong_authenticator;
  uint32_t    securedMsgLength = sizeof(secured_pdu_wrong_authenticator);
  auto        retCode = secocVerify.SecOCVerifyStatusOverride(dataId, OverrideStatus::kSecOcOverrideSkipUntilNotice, 10);
  retCode             = secocVerify.SecOCVerifyMessage(dataId, pSecuredMsg, securedMsgLength);

  ASSERT_TRUE(ara::com::secoc::VerificationStatusResult::kSecOcNoVerification == retCode &&
              "SecOCVerifyMessage successfull : -Failure_kSecOcOverrideSkipUntilNotice ");
}

TEST(SecOC_Verify,InvalidKeySlot)
{
  VerifyCfg mAuthCfg{{{1, {64, 10, 64, 0}}, {10, {64, 18, 64, 0}}}, 2, 2};

  GTEST_LOG_(INFO) << "\n ****************TC Start - Invalid Keyslot configuration****************\n";
  /* Create a CsmMac object with invalid keyslot */
  SecOCCryptoCfg mCsmMac{"CMAC/AES-128", "wolfssl", "/wrong_key_slot"};

  SecOCVerify secocVerify{mAuthCfg, mCsmMac, true};
  ASSERT_TRUE(!secocVerify);

  GTEST_LOG_(INFO) << "Invalid Keyslot - Successful" << endl;
  GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify,WrongAlgorithm)
{
    VerifyCfg mAuthCfg{{{1, {64, 10, 64, 0}}, {10, {64, 18, 64, 0}}}, 2, 2};

    GTEST_LOG_(INFO) << "\n ****************TC Start - Wrong algorithm ****************\n";
    GTEST_LOG_(INFO) << "wrong algo" << endl;

    SecOCCryptoCfg mCsmMac{"algor", "wolfssl", kSeOCKey};

    SecOCVerify secocVerify{mAuthCfg, mCsmMac, true};
    ASSERT_TRUE(!secocVerify);

    GTEST_LOG_(INFO) << "wrong algo - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify,WrongProvider)
{
    VerifyCfg mAuthCfg{{{1, {64, 10, 64, 0}}, {10, {64, 18, 64, 0}}}, 2, 2};

    // wrong provider
    GTEST_LOG_(INFO) << "\n ****************TC Start - Wrong Provider ****************\n";

    SecOCCryptoCfg mCsmMac{"CMAC/AES-128", "HSM", kSeOCKey};

    SecOCVerify secocVerify{mAuthCfg, mCsmMac, true};
    ASSERT_TRUE(!secocVerify);

    GTEST_LOG_(INFO) << "Wrong provider - Successful" << endl;
    GTEST_LOG_(INFO) << "========================" << endl;
}

TEST(SecOC_Verify, WrongConfiguration)
{
  // wrong configuration
  GTEST_LOG_(INFO) << "wrong configuration" << endl;

  VerifyCfg mAuthCfg{{{0x0025, {64, 0, 64, 88}}, {0x0026, {64, 0, 64, 8}}, {0x0027, {64, 0, 64, 8}}}, 10, 10};

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", kSeOCKey};

  SecOCVerify secocVerify{mAuthCfg, csmMac, true};

  ASSERT_TRUE(!secocVerify && "secocVerify is not valid");
  GTEST_LOG_(INFO) << "wrong configuration - Successful" << endl;
  GTEST_LOG_(INFO) << "========================" << endl;

}
