//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       tests/VRTE_QT/QT_TESTS_SPEC/X509Provider/X509LoadAPIs.cpp
/// @brief      X509LoadAPIs TCs as per QT Spec
/// @copyright  Robert Bosch GmbH 2022
/// @author
/// @version
/// @remarks

/* Current Limitations:
    - This QT currently only uses RSA-2048 with SHA-256 certificates
*/

#include "ara/crypto/common/entry_point.h"

#include "x509/X509DNImpl.hpp"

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

TEST(X509LoadAPIs, QT_1)
{
    // [TS1]
    auto x509Provider = ara::crypto::LoadX509Provider();
    ara::core::InstanceSpecifier specify("NIST/PKITS/GoodCACert");

    //[TS2]
    {
        ara::core::InstanceSpecifier specify("NIST/PKITS/MissingCert");

        auto cert = x509Provider->LoadCertificate(specify);

        ASSERT_FALSE(cert.HasValue());
        EXPECT_EQ(cert.Error(), CryptoErrc::kUnreservedResource);
    }
    // [TS3]
    {
        ara::core::InstanceSpecifier specify("NIST/PKITS/GoodCACert");

        auto cert = x509Provider->LoadCertificate(specify);

        ASSERT_TRUE(cert.HasValue());

        cert.Value()->IssuerDn();
        cert.Value()->SubjectDn();
        cert.Value()->AuthorityKeyId();
        cert.Value()->SubjectKeyId();
        cert.Value()->StartTime();
        cert.Value()->EndTime();
        cert.Value()->SerialNumber();
        cert.Value()->X509Version();
    }
    // [TS4]
    {
        ara::core::InstanceSpecifier specify("Certs/Random/Object");

        auto x509Provider = ara::crypto::LoadX509Provider();
        auto cert = x509Provider->LoadCertificate(specify);

        ASSERT_FALSE(cert.HasValue());
        EXPECT_EQ(cert.Error(), CryptoErrc::kUnsupportedFormat);
    }
}

} // namespace x509
} // namespace qt
} // namespace crypto
} // namespace ara
