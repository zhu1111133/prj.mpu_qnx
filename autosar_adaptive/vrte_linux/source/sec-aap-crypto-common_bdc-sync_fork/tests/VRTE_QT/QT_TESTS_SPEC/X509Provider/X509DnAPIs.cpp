//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       tests/VRTE_QT/QT_TESTS_SPEC/X509Provider/X509DnAPIs.cpp
/// @brief      X509DnAPIs TCs as per QT Spec
/// @copyright  Robert Bosch GmbH 2023
/// @author
/// @version
/// @remarks

#include "ara/crypto/common/entry_point.h"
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

static const core::String kC1_GoodDnString{"/C=US/O=Test Certificates 2011/CN=Good CA"};
static const core::String kC2_DnStringIncorrectFormat{"xxxxxxxxxxxxxxxxx"};
static const core::String kC3_DnStringToLong{"/C=US/O=Test Certificates 2011/CN=xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"};

TEST(X509DnAPIs, DISABLED_QT_1)
{
    // [TS1]
    auto x509Provider = ara::crypto::LoadX509Provider();
    ASSERT_NE(x509Provider, nullptr);
    
    //[TS2]
    auto dnResult = x509Provider->BuildDn(kC1_GoodDnString);
    ASSERT_TRUE(dnResult.HasValue());

    //[TS3]
    dnResult = x509Provider->BuildDn(kC2_DnStringIncorrectFormat);
    ASSERT_FALSE(dnResult.HasValue());
    ASSERT_EQ(dnResult.Error(), CryptoErrc::kInvalidArgument);

    //[TS4]
    dnResult = x509Provider->BuildDn(kC3_DnStringToLong);
    ASSERT_FALSE(dnResult.HasValue());
    ASSERT_EQ(dnResult.Error(), CryptoErrc::kInvalidInputSize);

    //[TS5]
    auto emptyDnResult = x509Provider->CreateEmptyDn();
    ASSERT_TRUE(emptyDnResult.HasValue());
}

} // namespace x509
} // namespace qt
} // namespace crypto
} // namespace ara
