#include "AlgId.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/crypto_provider.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

/*
| **<Configuration>**
|	C1) instanceSpecifier = "wolfssl";
|   C2) instanceSpecifier = "newProviderTDB";
|   C3) String = "Crypto**
|   C4) CryptoErrc = kUsageViolation
*/

// C1
const ara::core::InstanceSpecifier kWolfsslInstanceSpecifier{"wolfssl"};
// C2
const ara::core::InstanceSpecifier kDummyCpInstanceSpecifier{"dummyCP"};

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

    // [TS 3]
    auto algId = KeyAlgId::kAes128;
    auto symKeyProvider = provider->GenerateSymmetricKey(algId, kAllowDataEncryption);
    ASSERT_TRUE(symKeyProvider.HasValue()) << symKeyProvider.Error().Message();

    // [TS 4]
    auto symKeyProviderDummy = providerDummy->GenerateSymmetricKey(algId, kAllowDataEncryption);
    ASSERT_TRUE(symKeyProviderDummy.HasValue()) << symKeyProviderDummy.Error().Message();

    // [TS 5]
    auto algIdAes = provider->ConvertToAlgId("ECB/AES-128/PKCS7");
    auto blockCipher = provider->CreateSymmetricBlockCipherCtx(algIdAes);
    ASSERT_TRUE(blockCipher.HasValue()) << "Error : " << blockCipher.Error().Message();
    auto& blockCipherCtx = blockCipher.Value();

    // [TS 6]
    auto blockCipherDummy = providerDummy->CreateSymmetricBlockCipherCtx(algIdAes);
    ASSERT_TRUE(blockCipherDummy.HasValue()) << "Error : " << blockCipherDummy.Error().Message();
    auto& blockCipherCtxDummy = blockCipherDummy.Value();

    // [TS 7]
    auto resSetKey = blockCipherCtxDummy->SetKey(*symKeyProvider.Value());
    ASSERT_FALSE(resSetKey);

    // Uncomment the bellow test step when error check has been added for BlockCipher

    // // [TS 8]
    // resSetKey = blockCipherCtx->SetKey(*symKeyProviderDummy.Value());
    // ASSERT_FALSE(resSetKey);

    // [TS 9]
    resSetKey = blockCipherCtx->SetKey(*symKeyProvider.Value());
    ASSERT_TRUE(resSetKey.HasValue());

    // [TS 10]
    resSetKey = blockCipherCtxDummy->SetKey(*symKeyProviderDummy.Value());
    ASSERT_TRUE(resSetKey.HasValue());
}
} // namespace qt
} // namespace crypto
} // namespace ara