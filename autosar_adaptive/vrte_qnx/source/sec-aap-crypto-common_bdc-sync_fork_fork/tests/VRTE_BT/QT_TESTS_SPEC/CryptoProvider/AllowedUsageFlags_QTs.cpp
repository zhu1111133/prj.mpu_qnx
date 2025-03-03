/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/crypto_provider.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"


// C1
#define RSA_ALGID "AES-128"

namespace ara
{
namespace crypto
{
namespace qt
{

TEST(AllowedUsageFlags, QT_1)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // Step 2
    auto algId = provider->ConvertToAlgId(RSA_ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);

    // Step 3
    auto symmKey = provider->GenerateSymmetricKey(algId, kAllowPrototypedOnly);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep3 = symmKey.Value();

    ASSERT_EQ(keyStep3->GetAllowedUsage(), kAllowPrototypedOnly);

    // Step 4
    symmKey = provider->GenerateSymmetricKey(algId, kAllowDataEncryption);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep4 = symmKey.Value();

    ASSERT_EQ(keyStep4->GetAllowedUsage(), kAllowDataEncryption);

    // Step 5
    symmKey = provider->GenerateSymmetricKey(algId, kAllowDataDecryption);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep5 = symmKey.Value();

    ASSERT_EQ(keyStep5->GetAllowedUsage(), kAllowDataDecryption);

    // Step 6
    symmKey = provider->GenerateSymmetricKey(algId, kAllowSignature);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep6 = symmKey.Value();

    ASSERT_EQ(keyStep6->GetAllowedUsage(), kAllowSignature);

    // Step 7
    symmKey = provider->GenerateSymmetricKey(algId, kAllowVerification);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep7 = symmKey.Value();

    ASSERT_EQ(keyStep7->GetAllowedUsage(), kAllowVerification);

    // Step 8
    symmKey = provider->GenerateSymmetricKey(algId, kAllowKeyAgreement);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep8 = symmKey.Value();

    ASSERT_EQ(keyStep8->GetAllowedUsage(), kAllowKeyAgreement);

    // Step 9
    symmKey = provider->GenerateSymmetricKey(algId, kAllowKeyDiversify);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep9 = symmKey.Value();

    ASSERT_EQ(keyStep9->GetAllowedUsage(), kAllowKeyDiversify);

    // Step 10
    symmKey = provider->GenerateSymmetricKey(algId, kAllowRngInit);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep10 = symmKey.Value();

    ASSERT_EQ(keyStep10->GetAllowedUsage(), kAllowRngInit);

    // Step 11
    symmKey = provider->GenerateSymmetricKey(algId, kAllowKdfMaterial);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep11 = symmKey.Value();

    ASSERT_EQ(keyStep11->GetAllowedUsage(), kAllowKdfMaterial);

    // Step 12
    symmKey = provider->GenerateSymmetricKey(algId, kAllowKeyExporting);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep12 = symmKey.Value();

    ASSERT_EQ(keyStep12->GetAllowedUsage(), kAllowKeyExporting);

    // Step 13
    symmKey = provider->GenerateSymmetricKey(algId, kAllowKeyImporting);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep13 = symmKey.Value();

    ASSERT_EQ(keyStep13->GetAllowedUsage(), kAllowKeyImporting);

    // Step 14
    symmKey = provider->GenerateSymmetricKey(algId, kAllowExport);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep14 = symmKey.Value();

    ASSERT_EQ(keyStep14->GetAllowedUsage(), kAllowExport);

    // Step 15
    symmKey = provider->GenerateSymmetricKey(algId, kAllowExactModeOnly);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep15 = symmKey.Value();

    ASSERT_EQ(keyStep15->GetAllowedUsage(), kAllowExactModeOnly);

    // Step 16
    symmKey = provider->GenerateSymmetricKey(algId, kAllowDerivedDataEncryption);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep16 = symmKey.Value();

    ASSERT_EQ(keyStep16->GetAllowedUsage(), kAllowDerivedDataEncryption);

    // Step 17
    symmKey = provider->GenerateSymmetricKey(algId, kAllowDerivedDataDecryption);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep17 = symmKey.Value();

    ASSERT_EQ(keyStep17->GetAllowedUsage(), kAllowDerivedDataDecryption);

    // Step 18
    symmKey = provider->GenerateSymmetricKey(algId, kAllowDerivedSignature);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep18 = symmKey.Value();

    ASSERT_EQ(keyStep18->GetAllowedUsage(), kAllowDerivedSignature);

    // Step 19
    symmKey = provider->GenerateSymmetricKey(algId, kAllowDerivedVerification);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep19 = symmKey.Value();

    ASSERT_EQ(keyStep19->GetAllowedUsage(), kAllowDerivedVerification);

    // Step 20
    symmKey = provider->GenerateSymmetricKey(algId, kAllowDerivedKeyDiversify);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep20 = symmKey.Value();

    ASSERT_EQ(keyStep20->GetAllowedUsage(), kAllowDerivedKeyDiversify);

    // Step 21
    symmKey = provider->GenerateSymmetricKey(algId, kAllowDerivedRngInit);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep21 = symmKey.Value();

    ASSERT_EQ(keyStep21->GetAllowedUsage(), kAllowDerivedRngInit);

    // Step 22
    symmKey = provider->GenerateSymmetricKey(algId, kAllowDerivedKdfMaterial);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep22=  symmKey.Value();

    ASSERT_EQ(keyStep22->GetAllowedUsage(), kAllowDerivedKdfMaterial);

    // Step 23
    symmKey = provider->GenerateSymmetricKey(algId, kAllowDerivedKeyExporting);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep23 = symmKey.Value();

    ASSERT_EQ(keyStep23->GetAllowedUsage(), kAllowDerivedKeyExporting);

    // Step 24
    symmKey = provider->GenerateSymmetricKey(algId, kAllowDerivedKeyImporting);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep24 = symmKey.Value();

    ASSERT_EQ(keyStep24->GetAllowedUsage(), kAllowDerivedKeyImporting);

    // Step 25
    symmKey = provider->GenerateSymmetricKey(algId, kAllowDerivedExactModeOnly);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep25 = symmKey.Value();

    ASSERT_EQ(keyStep25->GetAllowedUsage(), kAllowDerivedExactModeOnly);

    // Step 26
    symmKey = provider->GenerateSymmetricKey(algId, kAllowKdfMaterialAnyUsage);
    ASSERT_TRUE(symmKey.HasValue()) << "Error : " << symmKey.Error().Message();
    auto& keyStep26 = symmKey.Value();

    ASSERT_EQ(keyStep26->GetAllowedUsage(), kAllowKdfMaterialAnyUsage);
}


}
}
}
