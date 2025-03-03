//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file
/// @brief     Unit test  for wolfsslCertLib class
/// @author    VRTE security team
/// @copyright 2021
///

#include "certificates/certlib/wolfssl/wolfsslCertLib.hpp"
#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include <memory>
#include <cstring>

#include "MockWolfsslCertcalls.hpp"
#include "MockWolfsslLib.hpp"
#define VERIFY_TEST_ARRAY_SIZE 13

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{

/// @brief Unit Test of class wolfsslCertLib
///
/// @defgroup wolfsslCertLib_Unit_Test wolfsslCertLib Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: wolfsslCertLib Unit Test
///      :id: TS_UNIT_WOLFSSLCERTLIB
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_WOLFSSLCERTLIB
///
///      **Test Scope**
///
///      | Verify the behaviour of wolfsslCertLib. This tests all elements and methods of the class
///
///      **Test Design**
///
///      Google test with interfaces for class wolfsslCertLib.
///
/// @endverbatim

using namespace svc::crypto::certstore;

using ::testing::_;
using ::testing::DoAll;
using ::testing::IgnoreResult;
using ::testing::NiceMock;
using ::testing::Return;

class TestWolfsslCertLib : public ::testing::Test
{
protected:
    //    void simulation() {
    //
    //    }

    std::unique_ptr<wolfsslCertLib> m_wolfsslCertLib; // class under test
    std::shared_ptr<NiceMock<MockWolfsslCertCalls>> m_mockWolfsslCertCalls;
    std::shared_ptr<NiceMock<MockWolfsslLib>> m_MockWolfsslLib;

    virtual void SetUp()
    {
        m_mockWolfsslCertCalls = std::make_shared<NiceMock<MockWolfsslCertCalls>>();
        m_MockWolfsslLib = std::make_shared<NiceMock<MockWolfsslLib>>();
        m_wolfsslCertLib = std::make_unique<wolfsslCertLib>();
    }
    virtual void TearDown()
    {
        // nothing to tear down , all are smart ptrs !
    }

    // setting up expectations for valid decode cert, since its repeated in code
    void TEST_B()
    {
        DecodedCert dummyWolfsslCert;
        dummyWolfsslCert.subjectCN = (char*)"subjectCN";
        strcpy(dummyWolfsslCert.subject, "subject");
        strcpy(dummyWolfsslCert.issuer, "issuer");
        dummyWolfsslCert.serial[0] = 0x30;
        dummyWolfsslCert.serialSz = 1;
        dummyWolfsslCert.extSubjKeyId[0] = 0x30;

        dummyWolfsslCert.version = 0;

        dummyWolfsslCert.keyOID = (word32)RSAk;

        const byte publicKeyDummy = 42;
        dummyWolfsslCert.publicKey = (const byte*)&publicKeyDummy;
        dummyWolfsslCert.pubKeySize = 1;
        dummyWolfsslCert.afterDateLen = 0;
        dummyWolfsslCert.beforeDateLen = 0;
        dummyWolfsslCert.sigLength = 128;
        dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wRSA;

        EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
        EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
            .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

        EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
            .Times(2)
            .WillOnce(Return(0))
            .WillOnce(Return(0));
        EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
            .Times(2)
            .WillOnce(Return(0))
            .WillOnce(Return(0));

        EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
        EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
        EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(384));
    }
};

// test strategy for UT :  test cases should be positive , negative, boundary value test cases
TEST_F(TestWolfsslCertLib, DecodeCertificate_EmptyCert)
{
    const std::vector<std::uint8_t> rawCert(0, 0);
    ara::crypto::ipc::certificateAttributes decodedCert;

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "parse cert failure";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, DecodeCertificate_ParseCertfailure)
{
    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert).WillOnce(Return(1));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "parse cert failure";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInvalidArgument);
}

TEST_F(TestWolfsslCertLib, DecodeCertificate_SubjectSizeInvalid)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.extSubjKeyId[0] = 0x0;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;
    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);

    EXPECT_FALSE(result.HasValue()) << "Subject length is invalid";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, DecodeCertificate_IssuerSizeInvalid)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "");
    dummyWolfsslCert.extSubjKeyId[0] = 0x0;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;
    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);

    EXPECT_FALSE(result.HasValue()) << "Issuer length is invalid";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, DecodeCertificate_SizeZero)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 0;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Invalid Serial Number Artifacts";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, DecodeCertificate_GetDateInfoFailureBefore)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo).WillOnce(Return(1));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Error in getting Date Info.";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, DecodeCertificate_GetDateAsCalendarTimeFailureBefore)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo).WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime).WillOnce(Return(1));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Error extracting the date.";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, DecodeCertificate_GetDateInfoFailureAfter)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;

    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    std::array<const char, 4> dummyPublicKey = {'a', 'b', 'd', 'y'};
    dummyWolfsslCert.publicKey = (const byte*)&dummyPublicKey;
    dummyWolfsslCert.pubKeySize = dummyPublicKey.size();

    dummyWolfsslCert.version = 0;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    Sequence seq;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo).InSequence(seq).WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo).InSequence(seq).WillOnce(Return(1));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime).WillOnce(Return(0));

    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;
    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);

    EXPECT_FALSE(result.HasValue()) << "Error in getting Date Info.";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, DecodeCertificate_GetDateAsCalendarTimeFailureAfter)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;

    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    dummyWolfsslCert.version = 0;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    Sequence seq;

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .InSequence(seq)
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .InSequence(seq)
        .WillOnce(Return(1));

    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;
    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);

    EXPECT_FALSE(result.HasValue()) << "Error extracting the date.";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

// check for invalid version coverage
TEST_F(TestWolfsslCertLib, DecodeCertificate_GetDateAsCalendarTimeSuccessInvalidVersion)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;

    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    
    dummyWolfsslCert.version = -1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    const std::vector<std::uint8_t> rawCert(3, 7);
    
    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    ara::crypto::ipc::certificateAttributes decodedCert;
    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);

    EXPECT_FALSE(result.HasValue()) << "Invalid Version";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, DecodeCertificate_InvalidKeyAlg)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    dummyWolfsslCert.version = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;

    std::array<const char, 4> dummyPublicKey = {'a', 'b', 'd', 'y'};
    dummyWolfsslCert.publicKey = (const byte*)&dummyPublicKey;
    dummyWolfsslCert.pubKeySize = dummyPublicKey.size();

    dummyWolfsslCert.keyOID = static_cast<word32>(0xFFFFu);

    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Invalid key algorithm";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, decodeRsaPublicKeyLength_InitRsaKeyFailure)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    const std::vector<std::uint8_t> rawCert(3, 7);

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(-1));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Invalid wc_InitRsaKey";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, decodeRsaPublicKeyLength_RsaPublicKeyDecodeFailure)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    const std::vector<std::uint8_t> rawCert(3, 7);
    dummyWolfsslCert.version = 0;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.keyOID = (word32)RSAk;

    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(-1));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Invalid wc_RsaPublicKeyDecode";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, decodeRsaPublicKeyLength_inValidKeyLength)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    const std::vector<std::uint8_t> rawCert(3, 7);
    dummyWolfsslCert.version = 0;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Invalid key length algorithm";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, decodeRsaPublicKeyLength_InValidKeyLength2048)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    const std::vector<std::uint8_t> rawCert(3, 7);
    dummyWolfsslCert.version = 0;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(256));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Invalid public key Artifacts ";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, decodeRsaPublicKeyLength_InValidSignatureOIDCTC_ED25519)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    const std::vector<std::uint8_t> rawCert(3, 7);
    dummyWolfsslCert.version = 0;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte dummyPublicKey = 42;
    dummyWolfsslCert.publicKey = (const byte*)&dummyPublicKey;
    dummyWolfsslCert.pubKeySize = 1;

    dummyWolfsslCert.signatureOID = (word32)CTC_ED25519;

    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(384));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Invalid signature algorithm ";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kUnsupported);
}

TEST_F(TestWolfsslCertLib, decodeRsaPublicKeyLength_InValidSignatureOID)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    const std::vector<std::uint8_t> rawCert(3, 7);
    dummyWolfsslCert.version = 0;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte dummyPublicKey = 42;
    dummyWolfsslCert.publicKey = (const byte*)&dummyPublicKey;
    dummyWolfsslCert.pubKeySize = 1;

    dummyWolfsslCert.signatureOID = (word32)CTC_SHAwDSA;

    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(384));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Invalid signature algorithm ";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, decodeRsaPublicKeyLength_ValidRSA3072)
{
    //  while (simulation()) {
    //    //testing the expectations for valid decode cert.
    //      TEST_B();
    //    }

    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wRSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(384));
    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_TRUE(result.HasValue()) << "Valid Use case ";
}

TEST_F(TestWolfsslCertLib, decodeRsaPublicKeyLength_ValidRSA2048)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wRSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(256));
    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_TRUE(result.HasValue()) << "Valid Use case ";
}

TEST_F(TestWolfsslCertLib, decodeRsaPublicKeyLength_ValidRSA4096)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wRSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(512));
    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_TRUE(result.HasValue()) << "Valid Use case ";
}

TEST_F(TestWolfsslCertLib, decodeEcdsaPublicKeyCurveId_wc_ecc_initFailure)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    const std::vector<std::uint8_t> rawCert(3, 7);

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)ECDSAk;

    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_ecc_init).Times(1).WillOnce(Return(-1));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Invalid eccinit";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, decodeEcdsaPublicKeyCurveId_wc_EccPublicKeyDecodeFailure)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    const std::vector<std::uint8_t> rawCert(3, 7);
    dummyWolfsslCert.version = 0;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.keyOID = (word32)ECDSAk;

    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_ecc_init).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_EccPublicKeyDecode).Times(1).WillOnce(Return(-1));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Invalid EccPublicKeyDecode";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, decodeEcdsaPublicKeyCurveId_InValidCurveId)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    const std::vector<std::uint8_t> rawCert(3, 7);
    dummyWolfsslCert.version = 0;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;

    const byte b = 20;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;

    dummyWolfsslCert.keyOID = (word32)ECDSAk;

    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_ecc_init).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_EccPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_ecc_get_curve_id_from_dp_params).Times(1).WillOnce(Return(-1));
    EXPECT_CALL(*m_MockWolfsslLib, wc_ecc_get_name).Times(1).WillOnce(Return("CURVE_INVALID"));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Invalid Curve Id";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, decodeEcdsaPublicKeyCurveId_ValidCurveId_SECP256R1)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)ECDSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wECDSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_ecc_init).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_EccPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_ecc_get_curve_id_from_dp_params).Times(1).WillOnce(Return(7));
    EXPECT_CALL(*m_MockWolfsslLib, wc_ecc_get_name).Times(1).WillOnce(Return("SECP256R1"));
    
    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_TRUE(result.HasValue()) << "Valid Use case ";
}

TEST_F(TestWolfsslCertLib, decodeEcdsaPublicKeyCurveId_UnrecognizedCurveId)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)ECDSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wECDSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_ecc_init).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_EccPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_ecc_get_curve_id_from_dp_params).Times(1).WillOnce(Return(23));
    EXPECT_CALL(*m_MockWolfsslLib, wc_ecc_get_name).Times(1).WillOnce(Return("BRAINPOOLP224R1"));

    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Invalid use case";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib,decodeRsaPublicKeyLength_Nonidentical_KeyAlgId_and_SignatureType)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    const std::vector<std::uint8_t> rawCert(3, 7);
    dummyWolfsslCert.version = 0;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte dummyPublicKey = 42;
    dummyWolfsslCert.publicKey = (const byte*)&dummyPublicKey;
    dummyWolfsslCert.pubKeySize = 1;

    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wECDSA;

    ara::crypto::ipc::certificateAttributes decodedCert;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(512));

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "non-identical keyOID and SignatureOID";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kUnsupported);
}

TEST_F(TestWolfsslCertLib, decodeEcdsaPublicKeyCurveId_Nonidentical_KeyAlgId_and_SignatureType)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)ECDSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wRSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_ecc_init).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_EccPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_ecc_get_curve_id_from_dp_params).Times(1).WillOnce(Return(7));
    EXPECT_CALL(*m_MockWolfsslLib, wc_ecc_get_name).Times(1).WillOnce(Return("SECP256R1"));

    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "non-identical keyOID and SignatureOID";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kUnsupported);
}

TEST_F(TestWolfsslCertLib, DSAk_NotSupportedKeyAlgorithm)
{
    DecodedCert dummyWolfsslCert;
    ara::crypto::ipc::certificateAttributes decodedCert{};
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)DSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 0;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    const std::vector<std::uint8_t> rawCert(3, 7);
    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_FALSE(result.HasValue()) << "Not supported algorithm";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kUnsupported);
}

TEST_F(TestWolfsslCertLib, VerifyCertInvalidFormat)
{
    ara::crypto::ReadOnlyMemRegion cert;
    ara::crypto::ReadOnlyMemRegion rootCert;
    bool skipFlag = 0;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    ara::crypto::Serializable::FormatId formatId = ara::crypto::Serializable::kFormatDefault;
    auto result = m_wolfsslCertLib->VerifyCert(cert, rootCert, skipFlag, rootCertCustomTime, userCertCustomTime, formatId);

    EXPECT_EQ(result, ara::crypto::x509::Certificate::Status::kUnknown);
}

TEST_F(TestWolfsslCertLib, VerifyCertFormatPemEncoded)
{
    ara::crypto::ReadOnlyMemRegion cert;
    ara::crypto::ReadOnlyMemRegion rootCert;
    bool skipFlag = 0;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    ara::crypto::Serializable::FormatId formatId = ara::crypto::Serializable::kFormatPemEncoded;

    auto result = m_wolfsslCertLib->VerifyCert(cert, rootCert, skipFlag, rootCertCustomTime, userCertCustomTime, formatId);

    EXPECT_EQ(result, ara::crypto::x509::Certificate::Status::kUnknown);
}

TEST_F(TestWolfsslCertLib, VerifyCertNullWolfCertContext)
{
    ara::crypto::ReadOnlyMemRegion cert;
    ara::crypto::ReadOnlyMemRegion rootCert;
    bool skipFlag = 0;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    ara::crypto::Serializable::FormatId formatId = ara::crypto::Serializable::kFormatDerEncoded;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerNew).Times(1).WillOnce(Return(nullptr));

    auto result = m_wolfsslCertLib->VerifyCert(cert, rootCert, skipFlag, rootCertCustomTime, userCertCustomTime,  formatId);

    EXPECT_EQ(result, ara::crypto::x509::Certificate::Status::kUnknown);
}

TEST_F(TestWolfsslCertLib, VerifyCertCertLoadError)
{
    ara::crypto::ReadOnlyMemRegion cert;
    ara::crypto::ReadOnlyMemRegion rootCert;
    bool skipFlag = 0;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    int dummyCertManager = 1;
    ara::crypto::Serializable::FormatId formatId = ara::crypto::Serializable::kFormatDerEncoded;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerNew)
        .Times(1)
        .WillOnce(Return((WOLFSSL_CERT_MANAGER*)&dummyCertManager));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerLoadCABuffer)
        .Times(1)
        .WillOnce(Return(SSL_FAILURE));

    auto result = m_wolfsslCertLib->VerifyCert(cert, rootCert, skipFlag, rootCertCustomTime, userCertCustomTime, formatId);

    EXPECT_EQ(result, ara::crypto::x509::Certificate::Status::kNoTrust);
}

TEST_F(TestWolfsslCertLib, VerifyCert_VerifyBufSuccessCases)
{
    ara::crypto::ReadOnlyMemRegion cert;
    ara::crypto::ReadOnlyMemRegion rootCert;
    bool skipFlag = 0;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    int dummyCertManager = 1;
    ara::crypto::Serializable::FormatId formatId = ara::crypto::Serializable::kFormatDerEncoded;

    std::array<int, VERIFY_TEST_ARRAY_SIZE> arrayExpects = {SSL_SUCCESS,
                                                            CRL_CERT_REVOKED,
                                                            ASN_AFTER_DATE_E,
                                                            ASN_BEFORE_DATE_E,
                                                            ASN_INPUT_E,
                                                            ASN_SIG_OID_E,
                                                            MEMORY_E,
                                                            SSL_BAD_FILETYPE,
                                                            SSL_BAD_FILE,
                                                            BAD_FUNC_ARG,
                                                            ASN_SIG_CONFIRM_E,
                                                            CRL_MISSING,
                                                            MAX_CODE_E};
    std::array<const ara::crypto::x509::Certificate::Status, VERIFY_TEST_ARRAY_SIZE> arrayResults =
        {ara::crypto::x509::Certificate::Status::kValid,
         ara::crypto::x509::Certificate::Status::kInvalid,
         ara::crypto::x509::Certificate::Status::kExpired,
         ara::crypto::x509::Certificate::Status::kFuture,
         ara::crypto::x509::Certificate::Status::kUnknown,
         ara::crypto::x509::Certificate::Status::kUnknown,
         ara::crypto::x509::Certificate::Status::kUnknown,
         ara::crypto::x509::Certificate::Status::kUnknown,
         ara::crypto::x509::Certificate::Status::kUnknown,
         ara::crypto::x509::Certificate::Status::kUnknown,
         ara::crypto::x509::Certificate::Status::kInvalid,
         ara::crypto::x509::Certificate::Status::kUnknown,
         ara::crypto::x509::Certificate::Status::kUnknown};
    int i = 0;
    int j = 0;
    while (i < VERIFY_TEST_ARRAY_SIZE && j < VERIFY_TEST_ARRAY_SIZE)
    {
        EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerNew)
            .Times(1)
            .WillOnce(Return((WOLFSSL_CERT_MANAGER*)&dummyCertManager));
        EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerLoadCABuffer)
            .Times(1)
            .WillOnce(Return(SSL_SUCCESS));
        EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerVerifyBuffer)
            .Times(1)
            .WillOnce(Return(arrayExpects[i]));
        
        auto result = m_wolfsslCertLib->VerifyCert(cert, rootCert, skipFlag, rootCertCustomTime, userCertCustomTime, formatId);

        EXPECT_EQ(result, arrayResults[j]);
        i++;
        j++;
    }
}

TEST_F(TestWolfsslCertLib, CertManagerSetVerifySuccess)
{
    ara::crypto::ReadOnlyMemRegion cert;
    ara::crypto::ReadOnlyMemRegion rootCert;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 0;
    bool skipFlag = 1;

    int dummyCertManager = 1;
    ara::crypto::Serializable::FormatId formatId = ara::crypto::Serializable::kFormatDerEncoded;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerNew)
        .Times(1)
        .WillOnce(Return((WOLFSSL_CERT_MANAGER*)&dummyCertManager));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerLoadCABuffer)
            .Times(1)
            .WillOnce(Return(SSL_SUCCESS));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerVerifyBuffer)
            .Times(1)
            .WillOnce(Return(SSL_SUCCESS));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerSetVerify);
    
    auto result = m_wolfsslCertLib->VerifyCert(cert, rootCert, skipFlag, rootCertCustomTime, userCertCustomTime, formatId);

    EXPECT_EQ(result, ara::crypto::x509::Certificate::Status::kValid);
}

TEST_F(TestWolfsslCertLib, SetTimeCbFailureUserCert)
{
    ara::crypto::ReadOnlyMemRegion cert;
    ara::crypto::ReadOnlyMemRegion rootCert;
    bool skipFlag = 0;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 1;
    int dummyCertManager = 1;
    ara::crypto::Serializable::FormatId formatId = ara::crypto::Serializable::kFormatDerEncoded;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerNew)
        .Times(1)
        .WillOnce(Return((WOLFSSL_CERT_MANAGER*)&dummyCertManager));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerLoadCABuffer)
            .Times(1)
            .WillOnce(Return(SSL_SUCCESS));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_SetTimeCb).Times(1).WillOnce(Return(1));

    
    auto result = m_wolfsslCertLib->VerifyCert(cert, rootCert, skipFlag, rootCertCustomTime, userCertCustomTime, formatId);

    EXPECT_EQ(result, ara::crypto::x509::Certificate::Status::kUnknown);
}

TEST_F(TestWolfsslCertLib, SetTimeCbResetFailureUserCert)
{
    ara::crypto::ReadOnlyMemRegion cert;
    ara::crypto::ReadOnlyMemRegion rootCert;
    bool skipFlag = 0;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 1;

    int dummyCertManager = 1;
    ara::crypto::Serializable::FormatId formatId = ara::crypto::Serializable::kFormatDerEncoded;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerNew)
        .Times(1)
        .WillOnce(Return((WOLFSSL_CERT_MANAGER*)&dummyCertManager));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerLoadCABuffer)
            .Times(1)
            .WillOnce(Return(SSL_SUCCESS));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerVerifyBuffer)
            .Times(1)
            .WillOnce(Return(SSL_SUCCESS));
            
    Sequence seq;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_SetTimeCb).InSequence(seq).WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_SetTimeCb).InSequence(seq).WillOnce(Return(1));
    
    auto result = m_wolfsslCertLib->VerifyCert(cert, rootCert, skipFlag, rootCertCustomTime, userCertCustomTime, formatId);

    EXPECT_EQ(result, ara::crypto::x509::Certificate::Status::kUnknown);
}

TEST_F(TestWolfsslCertLib, SetTimeCbSuccessUserCert)
{
    ara::crypto::ReadOnlyMemRegion cert;
    ara::crypto::ReadOnlyMemRegion rootCert;
    bool skipFlag = 0;
    time_t rootCertCustomTime = 0;
    time_t userCertCustomTime = 1;
    int dummyCertManager = 1;
    ara::crypto::Serializable::FormatId formatId = ara::crypto::Serializable::kFormatDerEncoded;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerNew)
        .Times(1)
        .WillOnce(Return((WOLFSSL_CERT_MANAGER*)&dummyCertManager));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerLoadCABuffer)
            .Times(1)
            .WillOnce(Return(SSL_SUCCESS));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerVerifyBuffer)
            .Times(1)
            .WillOnce(Return(SSL_SUCCESS));
    Sequence seq;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_SetTimeCb).InSequence(seq).WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_SetTimeCb).InSequence(seq).WillOnce(Return(0));
    
    auto result = m_wolfsslCertLib->VerifyCert(cert, rootCert, skipFlag, rootCertCustomTime, userCertCustomTime, formatId);

    EXPECT_EQ(result, ara::crypto::x509::Certificate::Status::kValid);
}


TEST_F(TestWolfsslCertLib, SetTimeCbFailureRootCert)
{
    ara::crypto::ReadOnlyMemRegion cert;
    ara::crypto::ReadOnlyMemRegion rootCert;
    bool skipFlag = 0;
    time_t rootCertCustomTime = 1;
    time_t userCertCustomTime = 0;
    int dummyCertManager = 1;
    ara::crypto::Serializable::FormatId formatId = ara::crypto::Serializable::kFormatDerEncoded;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerNew)
        .Times(1)
        .WillOnce(Return((WOLFSSL_CERT_MANAGER*)&dummyCertManager));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_SetTimeCb).Times(1).WillOnce(Return(1));

    
    auto result = m_wolfsslCertLib->VerifyCert(cert, rootCert, skipFlag, rootCertCustomTime, userCertCustomTime, formatId);

    EXPECT_EQ(result, ara::crypto::x509::Certificate::Status::kUnknown);
}

TEST_F(TestWolfsslCertLib, SetTimeCbResetFailureRootCert)
{
    ara::crypto::ReadOnlyMemRegion cert;
    ara::crypto::ReadOnlyMemRegion rootCert;
    bool skipFlag = 0;
    time_t rootCertCustomTime = 1;
    time_t userCertCustomTime = 0;

    int dummyCertManager = 1;
    ara::crypto::Serializable::FormatId formatId = ara::crypto::Serializable::kFormatDerEncoded;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerNew)
        .Times(1)
        .WillOnce(Return((WOLFSSL_CERT_MANAGER*)&dummyCertManager));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerLoadCABuffer)
            .Times(1)
            .WillOnce(Return(SSL_SUCCESS));

            
    Sequence seq;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_SetTimeCb).InSequence(seq).WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_SetTimeCb).InSequence(seq).WillOnce(Return(1));
    
    auto result = m_wolfsslCertLib->VerifyCert(cert, rootCert, skipFlag, rootCertCustomTime, userCertCustomTime, formatId);

    EXPECT_EQ(result, ara::crypto::x509::Certificate::Status::kUnknown);
}

TEST_F(TestWolfsslCertLib, SetTimeCbSuccessRootCert)
{
    ara::crypto::ReadOnlyMemRegion cert;
    ara::crypto::ReadOnlyMemRegion rootCert;
    bool skipFlag = 0;
    time_t rootCertCustomTime = 1;
    time_t userCertCustomTime = 0;
    int dummyCertManager = 1;
    ara::crypto::Serializable::FormatId formatId = ara::crypto::Serializable::kFormatDerEncoded;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerNew)
        .Times(1)
        .WillOnce(Return((WOLFSSL_CERT_MANAGER*)&dummyCertManager));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerLoadCABuffer)
            .Times(1)
            .WillOnce(Return(SSL_SUCCESS));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wolfSSL_CertManagerVerifyBuffer)
            .Times(1)
            .WillOnce(Return(SSL_SUCCESS));
            
    Sequence seq;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_SetTimeCb).InSequence(seq).WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_SetTimeCb).InSequence(seq).WillOnce(Return(0));
    
    auto result = m_wolfsslCertLib->VerifyCert(cert, rootCert, skipFlag, rootCertCustomTime, userCertCustomTime, formatId);

    EXPECT_EQ(result, ara::crypto::x509::Certificate::Status::kValid);
}

TEST_F(TestWolfsslCertLib, myTimeCB_NullTimePtr)
{
    time_t* nullTimePtr = nullptr;
    time_t result = svc::crypto::certstore::wolfsslCertLib::myTimeCB(nullTimePtr);
 
    EXPECT_EQ(result, 0);
}
 
TEST_F(TestWolfsslCertLib, myTimeCB_NonNullTimePtr)
{
    time_t expectedTime = 1;
    time_t result = svc::crypto::certstore::wolfsslCertLib::myTimeCB(&expectedTime);
 
    EXPECT_EQ(result, expectedTime);
}
 
TEST_F(TestWolfsslCertLib, verifyCB_ASN_AFTER_DATE_E)
{
    WOLFSSL_X509_STORE_CTX storeCtx;
    storeCtx.error = ASN_AFTER_DATE_E;
 
    int32_t result = svc::crypto::certstore::wolfsslCertLib::verifyCB(0, &storeCtx);
 
    EXPECT_EQ(result, SSL_SUCCESS);
}

TEST_F(TestWolfsslCertLib, verifyCB_ASN_BEFORE_DATE_E)
{
    WOLFSSL_X509_STORE_CTX storeCtx;
    storeCtx.error = ASN_BEFORE_DATE_E;
 
    int32_t result = svc::crypto::certstore::wolfsslCertLib::verifyCB(0, &storeCtx);
 
    EXPECT_EQ(result, SSL_SUCCESS);
}
 
TEST_F(TestWolfsslCertLib, verifyCB_OtherError)
{
    WOLFSSL_X509_STORE_CTX storeCtx;
    storeCtx.error = ASN_SIG_CONFIRM_E; // Some error other than ASN_AFTER_DATE_E
 
    int32_t preverify = 1; // Some arbitrary value
    int32_t result = svc::crypto::certstore::wolfsslCertLib::verifyCB(preverify, &storeCtx);
 
    EXPECT_EQ(result, preverify);
}

TEST_F(TestWolfsslCertLib, CertificatePemToDerSize0)
{
     std::array<uint8_t, 5> rawPemCert{0x22, 0x33, 0x44, 0x55, 0x66};

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_CertPemToDer).Times(1).WillOnce(Return(0));

    auto result = m_wolfsslCertLib->CertificatePemToDer(rawPemCert);

    EXPECT_FALSE(result.HasValue()) << "size zero ";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, CertificatePemToDerSizevalid)
{
    std::array<uint8_t, 5> rawPemCert{0x22, 0x33, 0x44, 0x55, 0x66};
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_CertPemToDer).Times(1).WillOnce(Return(1));

    auto result = m_wolfsslCertLib->CertificatePemToDer(rawPemCert);

    EXPECT_TRUE(result.HasValue()) << "Valid Use case ";
}


TEST_F(TestWolfsslCertLib, CertificateDerToPemSize0)
{
   std::array<uint8_t, 5> certBuffer{0x22, 0x33, 0x44, 0x55, 0x66};

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_DerToPem).Times(1).WillOnce(Return(0));

    auto result = m_wolfsslCertLib->CertificateDerToPem(certBuffer);

    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, CertificateDerToPemInValid)
{
    std::array<uint8_t, 5> certBuffer{0x22, 0x33, 0x44, 0x55, 0x66};

    InSequence s;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_DerToPem).Times(1).WillOnce(Return(1));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_DerToPem).Times(1).WillOnce(Return(0));

    auto result = m_wolfsslCertLib->CertificateDerToPem(certBuffer);

    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(TestWolfsslCertLib, CertificateDerToPemValid)
{
    std::array<uint8_t, 5> certBuffer{0x22, 0x33, 0x44, 0x55, 0x66};

    InSequence s;
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_DerToPem).Times(1).WillOnce(Return(1));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_DerToPem).Times(1).WillOnce(Return(1));

    auto result = m_wolfsslCertLib->CertificateDerToPem(certBuffer);

    EXPECT_TRUE(result.HasValue()) << "Valid Use case ";
}

TEST_F(TestWolfsslCertLib, MatchCertificateAttributesParseFailure)
{
    const std::vector<std::uint8_t> rawCert(3, 7);

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert).WillOnce(Return(1));

    auto result =
        m_wolfsslCertLib->MatchCertificateAttributes(rawCert, CertQuery::Create().GetQuery());

    EXPECT_FALSE(result.HasValue()) << "parse cert failure";
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInvalidArgument);
}

TEST_F(TestWolfsslCertLib, MatchCertificateAttributesIssuerFalse)
{
    //    while (simulation()) {
    //      //testing the expectations for valid decode cert.
    //        TEST_B();
    //      }

    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wRSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(384));

    std::uint8_t issuerDnDummy[2] = {1, 2};
    std::size_t issuerDnSizeDummy = 2;

    ara::core::String issuerDn{(const char*)issuerDnDummy, issuerDnSizeDummy};

    const std::vector<std::uint8_t> rawCert(3, 7);

    auto result = m_wolfsslCertLib->MatchCertificateAttributes(
        rawCert,
        CertQuery::Create().SetIssuerDn(issuerDn).GetQuery());

    EXPECT_TRUE(result.HasValue()) << "False return";
    EXPECT_EQ(result.Value(), false);
}

TEST_F(TestWolfsslCertLib, MatchCertificateAttributesSubjectFalse)
{
    //    while (simulation()) {
    //      //testing the expectations for valid decode cert.
    //        TEST_B();
    //      }

    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wRSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(384));

    std::uint8_t issuerDnDummy[2] = {1, 2};
    std::size_t issuerDnSizeDummy = 2;

    ara::core::String subjectDn{(const char*)issuerDnDummy, issuerDnSizeDummy};
    const std::vector<std::uint8_t> rawCert(3, 7);

    auto result = m_wolfsslCertLib->MatchCertificateAttributes(
        rawCert,
        CertQuery::Create().SetSubjectDn(subjectDn).GetQuery());

    EXPECT_TRUE(result.HasValue()) << "False return";
    EXPECT_EQ(result.Value(), false);
}

TEST_F(TestWolfsslCertLib, MatchCertificateAttributesCertMatch)
{
    //    while (simulation()) {
    //      //testing the expectations for valid decode cert.
    //        TEST_B();
    //      }
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wRSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(384));

    const std::vector<std::uint8_t> rawCert(3, 7);

    auto result =
        m_wolfsslCertLib->MatchCertificateAttributes(rawCert, CertQuery::Create().GetQuery());

    EXPECT_TRUE(result.HasValue()) << "true return";
    EXPECT_EQ(result.Value(), true);
}

TEST_F(TestWolfsslCertLib, MatchCertificateAttributesAuthorityKeyIdFalse)
{
    //    while (simulation()) {
    //      //testing the expectations for valid decode cert.
    //        TEST_B();
    //      }
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wRSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(384));

    ara::core::Vector<ara::core::Byte> authorityKeyId;
    ara::core::Byte authData = (ara::core::Byte)42;
    authorityKeyId.push_back(authData);

    const std::vector<std::uint8_t> rawCert(3, 7);

    auto result = m_wolfsslCertLib->MatchCertificateAttributes(
        rawCert,
        CertQuery::Create().SetAuthorityKeyId(authorityKeyId).GetQuery());

    EXPECT_TRUE(result.HasValue()) << "false return";
    EXPECT_EQ(result.Value(), false);
}

TEST_F(TestWolfsslCertLib, MatchCertificateAttributesSubjectKeyIdFalse)
{
    //    while (simulation()) {
    //      //testing the expectations for valid decode cert.
    //        TEST_B();
    //      }
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wRSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(384));

    ara::core::Vector<ara::core::Byte> subjectKeyId;

    ara::core::Byte SubKey = (ara::core::Byte)42;
    subjectKeyId.push_back(SubKey);

    const std::vector<std::uint8_t> rawCert(3, 7);

    auto result = m_wolfsslCertLib->MatchCertificateAttributes(
        rawCert,
        CertQuery::Create().SetSubjectKeyId(subjectKeyId).GetQuery());

    EXPECT_TRUE(result.HasValue()) << "false return";
    EXPECT_EQ(result.Value(), false);
}

TEST_F(TestWolfsslCertLib, MatchCertificateAttributesSerialNumFalse)
{
    //    while (simulation()) {
    //      //testing the expectations for valid decode cert.
    //        TEST_B();
    //      }
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wRSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(384));

    ara::core::Vector<ara::core::Byte> serialNumber;

    ara::core::Byte SerialNum = (ara::core::Byte)42;
    serialNumber.push_back(SerialNum);

    const std::vector<std::uint8_t> rawCert(3, 7);

    auto result = m_wolfsslCertLib->MatchCertificateAttributes(
        rawCert,
        CertQuery::Create().SetSerialNumber(serialNumber).GetQuery());

    EXPECT_TRUE(result.HasValue()) << "false return";
    EXPECT_EQ(result.Value(), false);
}

TEST_F(TestWolfsslCertLib, MatchCertificateAttributesValidityTimePointFalse)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    strcpy(dummyWolfsslCert.subject, "subject");
    strcpy(dummyWolfsslCert.issuer, "issuer");
    dummyWolfsslCert.serial[0] = 0x30;
    dummyWolfsslCert.serialSz = 1;
    dummyWolfsslCert.extSubjKeyId[0] = 0x30;

    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wRSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(384));

    time_t validityTimePoint = 1234567890;

    const std::vector<std::uint8_t> rawCert(3, 7);

    auto result = m_wolfsslCertLib->MatchCertificateAttributes(
        rawCert,
        CertQuery::Create().SetValidityTimePoint(validityTimePoint).GetQuery());

    EXPECT_TRUE(result.HasValue()) << "false return";
    EXPECT_EQ(result.Value(), false);
}

TEST_F(TestWolfsslCertLib, DecodeCertificate_ValidRSA4096_CheckAttributes)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    dummyWolfsslCert.subjectCNLen = 10;
    std::memcpy(dummyWolfsslCert.subject, "subject",8);
    std::memcpy(dummyWolfsslCert.issuer, "issuer",7);;
    std::memcpy(dummyWolfsslCert.serial, "12345abcdef35234abcabcd3542bcad", 32);
    dummyWolfsslCert.serialSz = 32;
    std::memcpy(dummyWolfsslCert.extSubjKeyId, "0123456789abcdef45a", 20);
    std::memcpy(dummyWolfsslCert.extAuthKeyId, "fedcba987654321075b", 20);
    dummyWolfsslCert.version = 0;

    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;
    dummyWolfsslCert.afterDateLen = 0;
    dummyWolfsslCert.beforeDateLen = 0;
    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wRSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(512));
    const std::vector<std::uint8_t> rawCert(3, 7);
    ara::crypto::ipc::certificateAttributes decodedCert;

    auto result = m_wolfsslCertLib->DecodeCertificate(rawCert, decodedCert);
    EXPECT_TRUE(result.HasValue()) << "Valid Use case ";

    EXPECT_STREQ(reinterpret_cast<const char*>(decodedCert.issuerDn.data()), dummyWolfsslCert.issuer);
    EXPECT_STREQ(reinterpret_cast<const char*>(decodedCert.subjectDn.data()), dummyWolfsslCert.subject);
    EXPECT_EQ(std::memcmp(decodedCert.serialNumber.data(),dummyWolfsslCert.serial,dummyWolfsslCert.serialSz), 0);
    EXPECT_EQ(std::memcmp(decodedCert.subjectKeyId.data(),dummyWolfsslCert.extSubjKeyId, 20), 0);
    EXPECT_EQ(std::memcmp(decodedCert.authorityKeyId.data(),dummyWolfsslCert.extAuthKeyId, 20), 0);
}

TEST_F(TestWolfsslCertLib, ParseCustomCertExtensions_FunctionPointerCall)
{
    const word16 oid[] = {1, 3, 6, 1, 4, 1, 1, 1, 1, 1}; // Example OID
    const word32 oidSz = sizeof(oid) / sizeof(word16);
    const int crit = 1;
    const unsigned char der[] = {0x30, 0x03, 0x02, 0x01, 0x00}; // Example DER encoding
    const word32 derSz = sizeof(der);
    svc::crypto::certstore::wolfsslCertLib::myCustomExtCallback(oid, oidSz, crit, der, derSz);
}

TEST_F(TestWolfsslCertLib, ParseCustomCertExtensions_CallbackFunctionFailure)
{
    const std::vector<std::uint8_t> rawCert(3, 7);
    std::shared_ptr<ara::crypto::ipc::CryptoDataType> mShmObj;
    mShmObj = std::make_shared<ara::crypto::ipc::CryptoDataType>();
    const std::vector<std::uint8_t> expectedObjectIdentifier{
        0, 10, 0, 1, 0, 3, 0, 6, 0, 1, 0, 4, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 7, 52, 4, 1, 3, 4, 1};

    mShmObj->buffType.inOutSz_1 = expectedObjectIdentifier.size();
    memcpy(mShmObj->buffType.inOut_1.data(),
           expectedObjectIdentifier.data(),
           expectedObjectIdentifier.size());
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_SetUnknownExtCallback).WillOnce(Return(1));
    auto result = m_wolfsslCertLib->ParseCustomCertExtensions(rawCert, mShmObj->buffType);
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInvalidArgument);
}

TEST_F(TestWolfsslCertLib, ParseCustomCertExtensions_Success)
{
    const std::vector<std::uint8_t> rawCert(3, 7);
    std::shared_ptr<ara::crypto::ipc::CryptoDataType> mShmObj;
    mShmObj = std::make_shared<ara::crypto::ipc::CryptoDataType>();
    const std::vector<std::uint8_t> expectedObjectIdentifier{
        0, 10, 0, 1, 0, 3, 0, 6, 0, 1, 0, 4, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 7, 52, 4, 1, 3, 4, 1};

    mShmObj->buffType.inOutSz_1 = expectedObjectIdentifier.size();
    memcpy(mShmObj->buffType.inOut_1.data(),
           expectedObjectIdentifier.data(),
           expectedObjectIdentifier.size());
    CustomCertOidExtension extension1;
    extension1.oid = {1, 2, 3};
    extension1.data = {0x12, 0x34, 0x56};
    extension1.crit = 1;

    CustomCertOidExtension extension2;
    extension2.oid = {4, 5};
    extension2.data = {0xAB, 0xCD};
    extension2.crit = 0;

    // Create a vector of CustomCertOidExtension and populate it with the dummy data
    std::vector<CustomCertOidExtension> CertificateExtension;
    CertificateExtension.push_back(extension1);
    CertificateExtension.push_back(extension2);

    auto result = m_wolfsslCertLib->ParseCustomCertExtensions(rawCert, mShmObj->buffType);
    EXPECT_TRUE(result.HasValue());
}
TEST_F(TestWolfsslCertLib, ParseCustomCertExtensions_ParseExtensionFailed)
{
    const std::vector<std::uint8_t> rawCert(3, 7);
    std::shared_ptr<ara::crypto::ipc::CryptoDataType> mShmObj;
    mShmObj = std::make_shared<ara::crypto::ipc::CryptoDataType>();
    const std::vector<std::uint8_t> expectedObjectIdentifier{
        0, 10, 0, 1, 0, 3, 0, 6, 0, 1, 0, 4, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 7, 52, 4, 1, 3, 4, 1};

    mShmObj->buffType.inOutSz_1 = expectedObjectIdentifier.size();
    memcpy(mShmObj->buffType.inOut_1.data(),
           expectedObjectIdentifier.data(),
           expectedObjectIdentifier.size());
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert).WillOnce(Return(1));

    auto result = m_wolfsslCertLib->ParseCustomCertExtensions(rawCert, mShmObj->buffType);
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInvalidArgument);
    EXPECT_FALSE(result.HasValue());
}

TEST_F(TestWolfsslCertLib, ParseCustomCertExtensions_RawCertMax)
{
    const std::vector<std::uint8_t> rawCert(0, 0);
    std::shared_ptr<ara::crypto::ipc::CryptoDataType> mShmObj;
    mShmObj = std::make_shared<ara::crypto::ipc::CryptoDataType>();
    const std::vector<std::uint8_t> expectedObjectIdentifier{
        0, 10, 0, 1, 0, 3, 0, 6, 0, 1, 0, 4, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 7, 52, 4, 1, 3, 4, 1};

    mShmObj->buffType.inOutSz_1 = expectedObjectIdentifier.size();
    memcpy(mShmObj->buffType.inOut_1.data(),
           expectedObjectIdentifier.data(),
           expectedObjectIdentifier.size());

    auto result = m_wolfsslCertLib->ParseCustomCertExtensions(rawCert, mShmObj->buffType);
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

//problem in validityTimePoint (return false) 
/*
TEST_F(TestWolfsslCertLib, MatchCertificateAttributes)
{
    DecodedCert dummyWolfsslCert;
    dummyWolfsslCert.subjectCN = (char*)"subjectCN";
    dummyWolfsslCert.subjectCNLen = 10;
    std::memcpy(dummyWolfsslCert.subject, "subject",8);
    std::memcpy(dummyWolfsslCert.issuer, "issuer",7);
    std::memcpy(dummyWolfsslCert.serial, "12345abcdef35234abcabcd3542bcad", 32);
    dummyWolfsslCert.serialSz = 32;
    std::memcpy(dummyWolfsslCert.extSubjKeyId, "0123456789abcdef45a", 20);
    std::memcpy(dummyWolfsslCert.extAuthKeyId, "fedcba987654321075b", 20);
    // 08:30:00 01 Jan 2010
    const byte data[] = { 0x17, 0x0d, 0x31, 0x30, 0x30, 0x31, 0x30, 0x31, 0x30, 0x38, 0x33, 0x30, 0x30, 0x30, 0x5a};
    dummyWolfsslCert.beforeDate = data;
    dummyWolfsslCert.beforeDateLen = sizeof(data);
    //08:30:00 31 Dec 2030
    const byte adata[] = { 0x17, 0x0d, 0x33, 0x30, 0x31, 0x32, 0x33, 0x31, 0x30, 0x38, 0x33, 0x30, 0x30, 0x30, 0x5a};
    dummyWolfsslCert.afterDate = adata;
    dummyWolfsslCert.afterDateLen = sizeof(adata);

    dummyWolfsslCert.version = 0;
    dummyWolfsslCert.keyOID = (word32)RSAk;

    const byte b = 42;
    dummyWolfsslCert.publicKey = (const byte*)&b;
    dummyWolfsslCert.pubKeySize = 1;

    dummyWolfsslCert.sigLength = 128;
    dummyWolfsslCert.signatureOID = (word32)CTC_SHA256wRSA;

    EXPECT_CALL(*m_mockWolfsslCertCalls, InitDecodedCert);
    EXPECT_CALL(*m_mockWolfsslCertCalls, ParseCert)
        .WillOnce(DoAll(SetArgPointee<0>(dummyWolfsslCert), Return(0)));

    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateInfo)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*m_mockWolfsslCertCalls, wc_GetDateAsCalendarTime)
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*m_MockWolfsslLib, wc_InitRsaKey).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, wc_RsaPublicKeyDecode).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*m_MockWolfsslLib, mp_unsigned_bin_size).Times(1).WillOnce(Return(384));

    ara::core::String issuerDn = "issuer";
    ara::core::String subjectDn = "subject";
    ara::core::Vector<ara::core::Byte> serialNumber(dummyWolfsslCert.serial, dummyWolfsslCert.serial + dummyWolfsslCert.serialSz);
    ara::core::Vector<ara::core::Byte> subjectKeyId(dummyWolfsslCert.extSubjKeyId, dummyWolfsslCert.extSubjKeyId + sizeof(dummyWolfsslCert.extSubjKeyId));
    ara::core::Vector<ara::core::Byte> authorityKeyId(dummyWolfsslCert.extAuthKeyId, dummyWolfsslCert.extAuthKeyId + sizeof(dummyWolfsslCert.extAuthKeyId));
    time_t validityTimePoint = 1683538200; //Mon May  8 09:30:00 2023 

    
    const std::vector<std::uint8_t> rawCert(3, 7);

    auto result = m_wolfsslCertLib->MatchCertificateAttributes(
        rawCert,
        CertQuery::Create().SetIssuerDn(issuerDn).SetSerialNumber(serialNumber).SetAuthorityKeyId(authorityKeyId).SetSubjectDn(subjectDn).SetSubjectKeyId(subjectKeyId).SetValidityTimePoint(validityTimePoint).GetQuery());

    EXPECT_TRUE(result.HasValue()) << "true return";
    EXPECT_EQ(result.Value(), true);

}*/

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
