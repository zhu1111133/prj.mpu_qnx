//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       tests/VRTE_QT/QT_TESTS_SPEC/X509Provider/X509Verify.cpp
/// @brief      X509Verify TCs as per QT Spec
/// @copyright  Robert Bosch GmbH 2022
/// @author
/// @version
/// @remarks

/* Current Limitations:
    - This QT currently only uses VerifyCert and VerifyCertChain APIs of the X509Provider, but no
   other APIs
    - This QT currently only uses RSA-2048 with SHA-256 certificates
    - Expected status flags, for test cases, where the root is invalid are not yet finalized and may
   need to be revisited.
*/

#include "ara/crypto/common/entry_point.h"

#include "x509/X509DNImpl.hpp"
#include "X509Verify_TestData.hpp"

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

class X509Verify : public ::testing::Test
{
protected:
    X509Provider::Uptr x509Provider;

public:
    void SetUp()
    {
        x509Provider = ara::crypto::LoadX509Provider();
    }

    ara::core::Result<Certificate::Uptr> parseCert(const core::Vector<std::uint8_t>& certData,
                                                   Serializable::FormatId format)
    {
        EXPECT_NE(nullptr, x509Provider)
            << "Dev Error: x509Provider was not loaded before parsing a certificate";
        ReadOnlyMemRegion cert{certData.data(), certData.size()};
        return x509Provider->ParseCert(cert, format);
    }

    ara::core::Result<Certificate::Uptr> loadCert(core::InstanceSpecifier specifier)
    {
        EXPECT_NE(nullptr, x509Provider)
            << "Dev Error: x509Provider was not loaded before loading a certificate";
        return x509Provider->LoadCertificate(specifier);
    }

    void AssertExpectedResultFromVerifyCert(ara::core::Result<Certificate::Uptr> leafCert,
                                            ara::core::Result<Certificate::Uptr> rootCert,
                                            Certificate::Status expectedResult)
    {
        ASSERT_NE(nullptr, x509Provider) << "Dev Error: x509Provider was not loaded";
        ASSERT_TRUE(leafCert.HasValue());
        ASSERT_TRUE(rootCert.HasValue());

        auto status = x509Provider->VerifyCert(**leafCert, std::move(rootCert).Value());
        ASSERT_EQ(expectedResult, status);
    }

    void AssertExpectedResultFromMachineRootVerifyCert(ara::core::Result<Certificate::Uptr> leafCert,
                                                        Certificate::Status expectedResult)
    {
        ASSERT_NE(nullptr, x509Provider) << "Dev Error: x509Provider was not loaded";
        ASSERT_TRUE(leafCert.HasValue());
        auto status = x509Provider->VerifyCert(**leafCert);
        ASSERT_EQ(expectedResult, status);
    }

    void
    AssertExpectedResultFromVerifyCertChain(ara::core::Result<Certificate::Uptr> leafCert,
                                            ara::core::Result<Certificate::Uptr> intermediateCert,
                                            ara::core::Result<Certificate::Uptr> rootCert,
                                            Certificate::Status expectedResult)
    {
        ASSERT_NE(nullptr, x509Provider) << "Dev Error: x509Provider was not loaded";
        ASSERT_TRUE(leafCert.HasValue());
        ASSERT_TRUE(intermediateCert.HasValue());
        ASSERT_TRUE(rootCert.HasValue());

        const Certificate::Uptr array[] = {std::move(intermediateCert).Value(),
                                           std::move(leafCert).Value()};
        auto status = x509Provider->VerifyCertChain(ara::core::Span<const Certificate::Uptr>{array},
                                                    std::move(rootCert).Value());
        ASSERT_EQ(expectedResult, status);
    }

    void
    AssertExpectedResultFromMachineRootVerifyCertChain(ara::core::Result<Certificate::Uptr> leafCert,
                                            ara::core::Result<Certificate::Uptr> intermediateCert,
                                            Certificate::Status expectedResult)
    {
        ASSERT_NE(nullptr, x509Provider) << "Dev Error: x509Provider was not loaded";
        ASSERT_TRUE(leafCert.HasValue());
        ASSERT_TRUE(intermediateCert.HasValue());

        const Certificate::Uptr array[] = {std::move(intermediateCert).Value(),
                                           std::move(leafCert).Value()};
        auto status = x509Provider->VerifyCertChain(ara::core::Span<const Certificate::Uptr>{array});
        ASSERT_EQ(expectedResult, status);
    }
};

// [Chapter A]
TEST_F(X509Verify, VerifyCert_Success)
{
    // [Chapter A - TS-01]
    auto certLeaf = parseCert(testdata::kC3_GoodCaCert, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC2_MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCert(std::move(certLeaf),
                                       std::move(certRoot),
                                       Certificate::Status::kValid);
}

TEST_F(X509Verify, VerifyCertrsa4096_Success)
{
    // [Chapter A - TS-01]
    auto certLeaf = parseCert(testdata::kC24_Rsa4096CA, testdata::kC1_CertificateParseFormat);
     auto certRoot = loadCert(testdata::kC23_rsa4096MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCert(std::move(certLeaf),
                                       std::move(certRoot),
                                       Certificate::Status::kValid);

}

TEST_F(X509Verify, VerifyCertsecp256r1_Success)
{
    // [Chapter A - TS-01]
    auto certLeaf = parseCert(testdata::kC27_Secp256r1CA, testdata::kC1_CertificateParseFormat);
     auto certRoot = loadCert(testdata::kC26_secp256r1MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCert(std::move(certLeaf),
                                       std::move(certRoot),
                                       Certificate::Status::kValid);

}

TEST_F(X509Verify, DISABLED_VerifyCert_NotValid_LeafInvalidSignature)
{
    // [Chapter A - TS-02]
    auto certLeaf = parseCert(testdata::kC5_BadSignedCaCert, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC2_MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCert(std::move(certLeaf),
                                       std::move(certRoot),
                                       Certificate::Status::kInvalid);
}

// TODO: Reports kValid instead of kInvalid in case of a self signed root cert with wrong
// signature
TEST_F(X509Verify, DISABLED_VerifyCert_NotValid_InvalidRootSign)
{
    // [Chapter A - TS-03]
    auto certLeaf = parseCert(testdata::kC18_IntermediateForInvalidSignedRoot,
                              testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC13_RootForInValidSignedRoot);

    // Returned status not defined by AR. Need to adjust implementation plus test code
    AssertExpectedResultFromVerifyCert(std::move(certLeaf),
                                       std::move(certRoot),
                                       Certificate::Status::kInvalid);
}

TEST_F(X509Verify,VerifyCert_NotValid_ExpiredRoot)
{
    // [Chapter A - TS-04]
    auto certLeaf =
        parseCert(testdata::kC21_IntermediateForExpiredRoot, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC15_RootForExpiredRoot);

    // Returned status not defined by AR. Need to adjust implementation plus test code
    AssertExpectedResultFromVerifyCert(std::move(certLeaf),
                                       std::move(certRoot),
                                       Certificate::Status::kNoTrust);
}

TEST_F(X509Verify, VerifyCert_NotValid_LeafExpired)
{
    // [Chapter A - TS-05]
    auto certLeaf =
        parseCert(testdata::kC8_CaCertBadNotAfterDate, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC2_MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCert(std::move(certLeaf),
                                       std::move(certRoot),
                                       Certificate::Status::kExpired);
}

TEST_F(X509Verify, VerifyCert_NotValid_LeafInFuture)
{
    // [Chapter A - TS-06]
    auto certLeaf =
        parseCert(testdata::kC9_CaCertBadNotBeforeDate, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC2_MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCert(std::move(certLeaf),
                                       std::move(certRoot),
                                       Certificate::Status::kFuture);
}

TEST_F(X509Verify, DISABLED_VerifyCert_NotValid_RootNotYetValid)
{
    // [Chapter A - TS-07]
    auto certLeaf = parseCert(testdata::kC19_IntermediateForNotYetValidRoot,
                              testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC14_RootForNotYetValidRoot);

    // Returned status not defined by AR. Need to adjust implementation plus test code
    AssertExpectedResultFromVerifyCert(std::move(certLeaf),
                                       std::move(certRoot),
                                       Certificate::Status::kNoTrust);
}

TEST_F(X509Verify, DISABLED_VerifyCert_NotValid_IssuerOfLeafDoesNotMatchRoot)
{
    // [Chapter A - TS-08]
    auto certLeaf = parseCert(testdata::kC16_IntermediateForIntermediateIssuerNotMatchingRoot,
                              testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC12_RootForIntermediateIssuerNotMatchingRoot);

    // Returned status not defined by AR. Need to adjust implementation plus test code
    AssertExpectedResultFromVerifyCert(std::move(certLeaf),
                                       std::move(certRoot),
                                       Certificate::Status::kNoTrust);
}

TEST_F(X509Verify, VerifyCert_Success_MachineRoot)
{
    // [Chapter A - TS-09]
    auto certEntity = parseCert(testdata::kC29_ICA_2048, testdata::kC1_CertificateParseFormat);
    ASSERT_TRUE(certEntity.HasValue());

    auto status = x509Provider->VerifyCert(**certEntity, nullptr);
    ASSERT_EQ(Certificate::Status::kValid, status);
}

TEST_F(X509Verify, VerifyCert_Failure_MachineRoot)
{
    // [Chapter A - TS-10]
    auto certEntity = parseCert(testdata::kC30_EE_2048, testdata::kC1_CertificateParseFormat);
    
    AssertExpectedResultFromMachineRootVerifyCert(std::move(certEntity),
                                                    Certificate::Status::kUnknown);
}

TEST_F(X509Verify, VerifyCertrsa4096_Failure)
{
    // [Chapter A - TS-11]
    auto certLeaf = parseCert(testdata::kC25_Rsa4096EE, testdata::kC1_CertificateParseFormat);
     auto certRoot = loadCert(testdata::kC23_rsa4096MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCert(std::move(certLeaf),
                                       std::move(certRoot),
                                       Certificate::Status::kUnknown);

}

TEST_F(X509Verify, VerifyCertsecp256r1_Failure)
{
    // [Chapter A - TS-12]
    auto certLeaf = parseCert(testdata::kC28_Secp256r1EE, testdata::kC1_CertificateParseFormat);
     auto certRoot = loadCert(testdata::kC26_secp256r1MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCert(std::move(certLeaf),
                                       std::move(certRoot),
                                       Certificate::Status::kUnknown);

}

// [Chapter B]
TEST_F(X509Verify, VerifyCertChain_Success)
{
    // [Chapter B - TS-01]
    auto certEntity = parseCert(testdata::kC4_GoodEntityCert, testdata::kC1_CertificateParseFormat);
    auto certInter = parseCert(testdata::kC3_GoodCaCert, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC2_MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCertChain(std::move(certEntity),
                                            std::move(certInter),
                                            std::move(certRoot),
                                            Certificate::Status::kValid);
}

TEST_F(X509Verify, VerifyCertChainrsa4096_Success)
{
    // [Chapter B - TS-01]
    auto certEntity = parseCert(testdata::kC25_Rsa4096EE, testdata::kC1_CertificateParseFormat);
    auto certInter = parseCert(testdata::kC24_Rsa4096CA, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC23_rsa4096MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCertChain(std::move(certEntity),
                                            std::move(certInter),
                                            std::move(certRoot),
                                            Certificate::Status::kValid);
}

TEST_F(X509Verify, VerifyCertChainsecp256r1_Success)
{
    // [Chapter B - TS-01]
    auto certEntity = parseCert(testdata::kC28_Secp256r1EE, testdata::kC1_CertificateParseFormat);
    auto certInter = parseCert(testdata::kC27_Secp256r1CA, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC26_secp256r1MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCertChain(std::move(certEntity),
                                            std::move(certInter),
                                            std::move(certRoot),
                                            Certificate::Status::kValid);
}

TEST_F(X509Verify, DISABLED_VerifyCertChain_NotValid_IntermediateSignatureNotValid)
{
    // [Chapter B - TS-02]
    auto certEntity = parseCert(testdata::kC4_GoodEntityCert, testdata::kC1_CertificateParseFormat);
    auto certInter = parseCert(testdata::kC5_BadSignedCaCert, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC2_MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCertChain(std::move(certEntity),
                                            std::move(certInter),
                                            std::move(certRoot),
                                            Certificate::Status::kInvalid);
}

TEST_F(X509Verify, VerifyCertChain_NotValid_EntitySignatureNotValid)
{
    // [Chapter B - TS-03]
    auto certEntity =
        parseCert(testdata::kC6_InvalidEntityCert, testdata::kC1_CertificateParseFormat);
    auto certInter = parseCert(testdata::kC3_GoodCaCert, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC2_MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCertChain(std::move(certEntity),
                                            std::move(certInter),
                                            std::move(certRoot),
                                            Certificate::Status::kInvalid);
}


TEST_F(X509Verify, DISABLED_VerifyCertChain_NotValid_EntitysIssuerDoesNotMatchIntermediate)
{
    // [Chapter B - TS-04]
    auto certEntity = parseCert(testdata::kC7_EntityCertForInvalidEntityIssuer,
                                testdata::kC1_CertificateParseFormat);
    auto certInter = parseCert(testdata::kC3_GoodCaCert, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC2_MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCertChain(std::move(certEntity),
                                            std::move(certInter),
                                            std::move(certRoot),
                                            Certificate::Status::kNoTrust);
}

TEST_F(X509Verify, DISABLED_VerifyCertChain_NotValid_IntermediateIssuerDoesNotMatchRoot)
{
    // [Chapter B - TS-05]
    auto certEntity = parseCert(testdata::kC17_EntityForIntermediateIssuerNotMatchingRoot,
                                testdata::kC1_CertificateParseFormat);
    auto certInter = parseCert(testdata::kC16_IntermediateForIntermediateIssuerNotMatchingRoot,
                               testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC12_RootForIntermediateIssuerNotMatchingRoot);

    AssertExpectedResultFromVerifyCertChain(std::move(certEntity),
                                            std::move(certInter),
                                            std::move(certRoot),
                                            Certificate::Status::kNoTrust);
}

TEST_F(X509Verify, VerifyCertChain_NotValid_EntityExpired)
{
    // [Chapter B - TS-06]
    auto certEntity =
        parseCert(testdata::kC10_EntityCertBadNotAfterDate, testdata::kC1_CertificateParseFormat);
    auto certInter = parseCert(testdata::kC3_GoodCaCert, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC2_MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCertChain(std::move(certEntity),
                                            std::move(certInter),
                                            std::move(certRoot),
                                            Certificate::Status::kExpired);
}

TEST_F(X509Verify, DISABLED_VerifyCertChain_NotValid_IntermediateExpired)
{
    // [Chapter B - TS-07]
    auto certEntity = parseCert(testdata::kC4_GoodEntityCert, testdata::kC1_CertificateParseFormat);
    auto certInter =
        parseCert(testdata::kC8_CaCertBadNotAfterDate, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC2_MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCertChain(std::move(certEntity),
                                            std::move(certInter),
                                            std::move(certRoot),
                                            Certificate::Status::kExpired);
}

TEST_F(X509Verify, VerifyCertChain_NotValid_RootExpired)
{
    // [Chapter B - TS-08]
    auto certEntity =
        parseCert(testdata::kC22_EntityForExpiredRoot, testdata::kC1_CertificateParseFormat);
    auto certInter =
        parseCert(testdata::kC21_IntermediateForExpiredRoot, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC15_RootForExpiredRoot);

    AssertExpectedResultFromVerifyCertChain(std::move(certEntity),
                                            std::move(certInter),
                                            std::move(certRoot),
                                            Certificate::Status::kNoTrust);
}

TEST_F(X509Verify,VerifyCertChain_NotValid_EntityInFuture)
{
    // [Chapter B - TS-09]
    auto certEntity =
        parseCert(testdata::kC11_EntityCertBadNotBeforeDate, testdata::kC1_CertificateParseFormat);
    auto certInter = parseCert(testdata::kC3_GoodCaCert, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC2_MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCertChain(std::move(certEntity),
                                            std::move(certInter),
                                            std::move(certRoot),
                                            Certificate::Status::kFuture);
}

TEST_F(X509Verify, DISABLED_VerifyCertChain_NotValid_IntermediateInFuture)
{
    // [Chapter B - TS-10]
    auto certEntity = parseCert(testdata::kC4_GoodEntityCert, testdata::kC1_CertificateParseFormat);
    auto certInter =
        parseCert(testdata::kC9_CaCertBadNotBeforeDate, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC2_MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCertChain(std::move(certEntity),
                                            std::move(certInter),
                                            std::move(certRoot),
                                            Certificate::Status::kFuture);
}

TEST_F(X509Verify, VerifyCertChain_Success_MachineRoot)
{
    // [Chapter B - TS-11]
    auto certEntity = parseCert(testdata::kC30_EE_2048, testdata::kC1_CertificateParseFormat);
    auto certInter = parseCert(testdata::kC29_ICA_2048, testdata::kC1_CertificateParseFormat);

    ASSERT_TRUE(certEntity.HasValue());
    ASSERT_TRUE(certInter.HasValue());

    const Certificate::Uptr array[] = {std::move(certInter).Value(), std::move(certEntity).Value()};
    auto status =
        x509Provider->VerifyCertChain(ara::core::Span<const Certificate::Uptr>{array}, nullptr);
    ASSERT_EQ(Certificate::Status::kValid, status);
}

TEST_F(X509Verify, VerifyCertChain_Failure_MachineRoot)
{
    // [Chapter B - TS-12]
    auto certEntity = parseCert(testdata::kC6_InvalidEntityCert, testdata::kC1_CertificateParseFormat);
    auto certInter = parseCert(testdata::kC29_ICA_2048, testdata::kC1_CertificateParseFormat);
    
    AssertExpectedResultFromMachineRootVerifyCertChain(std::move(certEntity),
                                                        std::move(certInter),
                                                        Certificate::Status::kUnknown);
}

TEST_F(X509Verify, VerifyCertChainrsa4096_Failure)
{
    // [Chapter B - TS-13]
    auto certEntity = parseCert(testdata::kC6_InvalidEntityCert, testdata::kC1_CertificateParseFormat);
    auto certInter = parseCert(testdata::kC24_Rsa4096CA, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC23_rsa4096MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCertChain(std::move(certEntity),
                                            std::move(certInter),
                                            std::move(certRoot),
                                            Certificate::Status::kUnknown);
}

TEST_F(X509Verify, VerifyCertChainsecp256r1_Failure)
{
    // [Chapter B - TS-14]
    auto certEntity = parseCert(testdata::kC25_Rsa4096EE, testdata::kC1_CertificateParseFormat);
    auto certInter = parseCert(testdata::kC27_Secp256r1CA, testdata::kC1_CertificateParseFormat);
    auto certRoot = loadCert(testdata::kC26_secp256r1MachineRootOfTrustInstancespecifier);

    AssertExpectedResultFromVerifyCertChain(std::move(certEntity),
                                            std::move(certInter),
                                            std::move(certRoot),
                                            Certificate::Status::kUnknown);
}

} // namespace x509
} // namespace qt
} // namespace crypto
} // namespace ara
