/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/crypto_provider.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

// C1
const ara::core::InstanceSpecifier kWolfsslInstanceSpecifier{api::utils::kWolfsslInstanceSpecifier};
// C2
const ara::core::InstanceSpecifier kDummyCpInstanceSpecifier{api::utils::kDummyCPInstanceSpecifier};
// C3
const ara::core::InstanceSpecifier kSampleCPInstanceSpecifier{
    api::utils::kSampleCPInstanceSpecifier};

namespace ara
{
namespace crypto
{
namespace qt
{
TEST(MultiCryptoProvider, QT_1)
{
    // [TS 1]
    auto provider = LoadCryptoProvider(kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // [TS 2]
    auto providerDummy = LoadCryptoProvider(kDummyCpInstanceSpecifier);
    ASSERT_TRUE(providerDummy);

    // TODO: Uncomment the bellow test step [TS3] when dynamic provider ID is supported in SecCfg
    // and Single Instance of KSP is supported See WI-47069

    // [TS 3]
    // auto providerSample =
    // LoadCryptoProvider(kSampleCPInstanceSpecifier); ASSERT_TRUE(providerSample);

    // [TS 4]
    auto algId = KeyAlgId::kAes128;
    auto symKeyProvider = provider->GenerateSymmetricKey(algId, kAllowDataEncryption);
    ASSERT_TRUE(symKeyProvider.HasValue()) << symKeyProvider.Error().Message();

    // [TS 5]
    auto symKeyProviderDummy = providerDummy->GenerateSymmetricKey(algId, kAllowDataEncryption);
    ASSERT_TRUE(symKeyProviderDummy.HasValue()) << symKeyProviderDummy.Error().Message();

    // [TS 6]
    auto algIdAes = provider->ConvertToAlgId("ECB/AES-128/PKCS7");
    auto blockCipher = provider->CreateSymmetricBlockCipherCtx(algIdAes);
    ASSERT_TRUE(blockCipher.HasValue()) << "Error : " << blockCipher.Error().Message();
    auto& blockCipherCtx = blockCipher.Value();

    // [TS 7]
    auto blockCipherDummy = providerDummy->CreateSymmetricBlockCipherCtx(algIdAes);
    ASSERT_TRUE(blockCipherDummy.HasValue()) << "Error : " << blockCipherDummy.Error().Message();
    auto& blockCipherCtxDummy = blockCipherDummy.Value();

    // [TS 8]
    auto resSetKey = blockCipherCtxDummy->SetKey(*symKeyProvider.Value());
    ASSERT_FALSE(resSetKey);

    // Uncomment the bellow test step when error check has been added for BlockCipher

    // [TS 9]
    // resSetKey = blockCipherCtx->SetKey(*symKeyProviderDummy.Value());
    // ASSERT_FALSE(resSetKey);

    // [TS 10]
    resSetKey = blockCipherCtx->SetKey(*symKeyProvider.Value());
    ASSERT_TRUE(resSetKey.HasValue());

    //[TS 11]
    resSetKey = blockCipherCtxDummy->SetKey(*symKeyProviderDummy.Value());
    ASSERT_TRUE(resSetKey.HasValue());

    //[TS 12]
    // Let the CryptoProvider Uptr go out of scope

}

} // namespace qt
} // namespace crypto
} // namespace ara
