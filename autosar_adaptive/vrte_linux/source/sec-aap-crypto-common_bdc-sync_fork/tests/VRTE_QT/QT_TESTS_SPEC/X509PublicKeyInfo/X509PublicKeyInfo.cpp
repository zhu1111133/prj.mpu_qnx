//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       tests/VRTE_QT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo.cpp
/// @brief      X509PublicKeyInfo TCs as per QT Spec
/// @copyright  Robert Bosch GmbH 2022
/// @author
/// @version
/// @remarks

#include "ara/crypto/common/entry_point.h"

#include "X509PublicKeyInfo_TestData.hpp"

#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{
namespace x509
{

using namespace ara::crypto;
using namespace ara::crypto::x509;

class X509PublicKeyInfo : public ::testing::Test
{
protected:
    Certificate::Uptr certC1;
    Certificate::Uptr certC2;
    Certificate::Uptr certC3;
    Certificate::Uptr certC4;

public:
    void SetUp()
    {
        // Load / Parse certificates
        auto cert = parseCert(testdata::kC3_Cert1DerData, testdata::kC2_CertificateParseFormat);
        ASSERT_TRUE(cert.HasValue()) << "Dev Error: Certificate1 could not be parserd";
        certC1 = std::move(cert).Value();

        cert = loadCert(testdata::kC4_Cert2InstanceSpecifier);
        ASSERT_TRUE(cert.HasValue()) << "Dev Error: Certificate2 could not be loaded";
        certC2 = std::move(cert).Value();

        cert = parseCert(testdata::kC4_Cert3DerData, testdata::kC2_CertificateParseFormat);
        ASSERT_TRUE(cert.HasValue()) << "Dev Error: Certificate3 could not be parserd";
        certC3 = std::move(cert).Value();

        cert = loadCert(testdata::kC12_Cert4InstanceSpecifier);
        ASSERT_TRUE(cert.HasValue()) << "Dev Error: Certificate4 could not be loaded";
        certC4 = std::move(cert).Value();
    }

    cryp::CryptoProvider::Uptr loadCryptoProvider()
    {
        auto cryptoProvider =
            ara::crypto::LoadCryptoProvider(testdata::kC1_CryptoProviderInstanceSpecifier);
        EXPECT_NE(nullptr, cryptoProvider) << "Error Loading CryptoProvider";
        return cryptoProvider;
    }

    ara::core::Result<Certificate::Uptr> parseCert(const core::Vector<std::uint8_t>& certData,
                                                   Serializable::FormatId format)
    {
        auto x509Provider = ara::crypto::LoadX509Provider();
        EXPECT_NE(nullptr, x509Provider)
            << "Dev Error: x509Provider was not loaded before parsing a certificate";
        ReadOnlyMemRegion cert{certData.data(), certData.size()};
        return x509Provider->ParseCert(cert, format);
    }

    ara::core::Result<Certificate::Uptr> loadCert(core::InstanceSpecifier specifier)
    {
        auto x509Provider = ara::crypto::LoadX509Provider();
        EXPECT_NE(nullptr, x509Provider)
            << "Dev Error: x509Provider was not loaded before loading a certificate";
        return x509Provider->LoadCertificate(specifier);
    }

    cryp::CryptoProvider::AlgId convertToAlgId(const std::string& algString)
    {
        auto cryptoProvider = loadCryptoProvider();
        auto algId = cryptoProvider->ConvertToAlgId(algString);
        EXPECT_NE(kAlgIdUndefined, algId) << "Dev Error: convertToAlgId returned kAlgIdUndefined";
        return algId;
    }
};

TEST_F(X509PublicKeyInfo, DISABLED_GetPublicKey)
{
    struct TestData
    {
        const std::string testStep;
        Certificate::Uptr& cert;
        const core::Vector<std::uint8_t>& testMsg;
        const core::Vector<std::uint8_t>& testSign;
    };
    ara::core::Vector<TestData> testVectors{
        {"TS01 RSA2048", certC1, testdata::kC9_Message, testdata::kC10_SignatureCert1Cert2},
        {"TS02 RSA2048", certC2, testdata::kC9_Message, testdata::kC10_SignatureCert1Cert2},
        {"TS01 RSA3072", certC3, testdata::kC9_Message, testdata::kC14_SignatureCert3Cert4},
        {"TS02 RSA3072", certC4, testdata::kC9_Message, testdata::kC14_SignatureCert3Cert4},
    };
    for (const auto& testVector: testVectors)
    {
        SCOPED_TRACE(testVector.testStep);

        auto cryptoProvider = loadCryptoProvider();

        const ara::crypto::x509::X509PublicKeyInfo& publicKeyInfo =
            testVector.cert->SubjectPubKey(std::move(cryptoProvider));

        auto publicKey = publicKeyInfo.GetPublicKey();
        ASSERT_TRUE(publicKey.HasValue());

        cryptoProvider = loadCryptoProvider();
        // Create VerifierCtx
        auto algId =
            const_cast<ara::crypto::x509::X509PublicKeyInfo&>(publicKeyInfo).GetAlgorithmId();
        ASSERT_NE(nullptr, algId);
        auto verifierCtx = cryptoProvider->CreateVerifierPublicCtx(algId->GetPrimitiveId()).Value();

        // SetKey will currently fail, because it expects a AlgId of RSASSA/PKCS1-v1_5,SHA-256 and
        // not RSA-2048 This however is an error in the SetKey function
        auto res = verifierCtx->SetKey(*publicKey.Value());
        ASSERT_TRUE(res) << res.Error().Message();

        ReadOnlyMemRegion message(testVector.testMsg.data(), testVector.testMsg.size());
        ReadOnlyMemRegion signature(testVector.testSign.data(), testVector.testSign.size());

        auto result = verifierCtx->Verify(message, signature);
        ASSERT_TRUE(result.HasValue()) << result.Error().Message();
        ASSERT_TRUE(result.Value());
    }
}

TEST_F(X509PublicKeyInfo, GetRequiredHashAlgId)
{
    struct TestData
    {
        const std::string testStep;
        Certificate::Uptr& cert;
        const std::string expectedHashAlgId;
    };
    ara::core::Vector<TestData> testVectors{
        {"TS03 RSA2048", certC1, testdata::kC8_HashAlgString},
        {"TS05 RSA2048", certC2, testdata::kC8_HashAlgString},
        {"TS03 RSA3072", certC3, testdata::kC8_HashAlgString},
        {"TS05 RSA3072", certC4, testdata::kC8_HashAlgString},
        // TODO: TS04 & TS06. Invalid hashAlg
    };
    for (const auto& testVector: testVectors)
    {
        SCOPED_TRACE(testVector.testStep);

        auto cryptoProvider = loadCryptoProvider();

        const ara::crypto::x509::X509PublicKeyInfo& publicKeyInfo =
            testVector.cert->SubjectPubKey(std::move(cryptoProvider));

        auto actualHashAlgId = publicKeyInfo.GetRequiredHashAlgId();
        auto expectedValue = convertToAlgId(testVector.expectedHashAlgId);
        ASSERT_EQ(expectedValue, actualHashAlgId);
    }
}

TEST_F(X509PublicKeyInfo, GetRequiredHashSize)
{
    struct TestData
    {
        const std::string testStep;
        Certificate::Uptr& cert;
        std::size_t expectedHashSize;
    };
    ara::core::Vector<TestData> testVectors{
        {"TS07 RSA2048", certC1, testdata::kC7_HashSize},
        {"TS08 RSA2048", certC2, testdata::kC7_HashSize},
        {"TS07 RSA3072", certC3, testdata::kC7_HashSize},
        {"TS08 RSA3072", certC4, testdata::kC7_HashSize},
    };
    for (const auto& testVector: testVectors)
    {
        SCOPED_TRACE(testVector.testStep);

        auto cryptoProvider = loadCryptoProvider();

        const ara::crypto::x509::X509PublicKeyInfo& publicKeyInfo =
            testVector.cert->SubjectPubKey(std::move(cryptoProvider));

        auto actualHashSize = publicKeyInfo.GetRequiredHashSize();
        ASSERT_EQ(testVector.expectedHashSize, actualHashSize);
    }
}

TEST_F(X509PublicKeyInfo, GetSignatureSize)
{
    struct TestData
    {
        const std::string testStep;
        Certificate::Uptr& cert;
        std::size_t expectedSignatureSize;
    };
    ara::core::Vector<TestData> testVectors{
        {"TS09 RSA2048", certC1, testdata::kC5_SignatureSizeCert1Cert2},
        {"TS10 RSA2048", certC2, testdata::kC5_SignatureSizeCert1Cert2},
        {"TS09 RSA3072", certC3, testdata::kC13_SignatureSizeCert3Cert4},
        {"TS10 RSA3072", certC4, testdata::kC13_SignatureSizeCert3Cert4},
    };
    for (const auto& testVector: testVectors)
    {
        SCOPED_TRACE(testVector.testStep);

        auto cryptoProvider = loadCryptoProvider();

        const ara::crypto::x509::X509PublicKeyInfo& publicKeyInfo =
            testVector.cert->SubjectPubKey(std::move(cryptoProvider));

        auto actualSignatureSize = publicKeyInfo.GetSignatureSize();
        ASSERT_EQ(testVector.expectedSignatureSize, actualSignatureSize);
    }
}

TEST_F(X509PublicKeyInfo, DISABLED_GetAlgorithmId)
{
    struct TestData
    {
        const std::string testStep;
        Certificate::Uptr& cert;
        std::string expectedSingatureAlgString;
    };
    ara::core::Vector<TestData> testVectors{
        {"TS11 RSA2048", certC1, testdata::kC6_SignatureAlgString},
        {"TS12 RSA2048", certC2, testdata::kC6_SignatureAlgString},
        {"TS11 RSA3072", certC3, testdata::kC6_SignatureAlgString},
        {"TS12 RSA3072", certC4, testdata::kC6_SignatureAlgString},
    };
    for (const auto& testVector: testVectors)
    {
        SCOPED_TRACE(testVector.testStep);

        auto cryptoProvider = loadCryptoProvider();

        const ara::crypto::x509::X509PublicKeyInfo& publicKeyInfo =
            testVector.cert->SubjectPubKey(std::move(cryptoProvider));

        auto expectedAlgId = convertToAlgId(testVector.expectedSingatureAlgString);
        auto actualAlgId =
            const_cast<ara::crypto::x509::X509PublicKeyInfo&>(publicKeyInfo).GetAlgorithmId();
        ASSERT_NE(nullptr, actualAlgId);
        ASSERT_EQ(expectedAlgId, actualAlgId->GetPrimitiveId());
    }
}

TEST_F(X509PublicKeyInfo, DISABLED_IsSameKey)
{
    struct TestData
    {
        const std::string testStep;
        Certificate::Uptr& certLhs;
        Certificate::Uptr& certRhs;
        bool expectedEquality;
    };
    ara::core::Vector<TestData> testVectors{
        {"TS13 Cert1 and Cert2", certC1, certC2, true},
        {"TS14 Cert1 and Cert3", certC1, certC3, false},
        {"TS15 Cert2 and Cert1", certC2, certC1, true},
        {"TS16 Cert2 and Cert4", certC2, certC4, false},
    };
    for (const auto& testVector: testVectors)
    {
        SCOPED_TRACE(testVector.testStep);

        auto cryptoProviderA = loadCryptoProvider();
        const ara::crypto::x509::X509PublicKeyInfo& publicKeyInfoA =
            testVector.certLhs->SubjectPubKey(std::move(cryptoProviderA));

        auto cryptoProviderB = loadCryptoProvider();
        const ara::crypto::x509::X509PublicKeyInfo& publicKeyInfoB =
            testVector.certRhs->SubjectPubKey(std::move(cryptoProviderB));

        auto publicKeyB = publicKeyInfoB.GetPublicKey();
        ASSERT_TRUE(publicKeyB.HasValue());

        auto keyEquality = publicKeyInfoA.IsSameKey(*publicKeyB.Value());
        ASSERT_EQ(testVector.expectedEquality, keyEquality);
    }
}

} // namespace x509
} // namespace qt
} // namespace crypto
} // namespace ara
