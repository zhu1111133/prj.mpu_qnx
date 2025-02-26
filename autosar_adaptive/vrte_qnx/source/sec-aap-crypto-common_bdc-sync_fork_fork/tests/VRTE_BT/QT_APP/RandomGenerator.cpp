/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "CryptoLog.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{
TEST(CrypRandomGenerator, Generate)
{
    const int count = 16;

    // load crypto provider for Random Number Generation
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto algId = cryptoProvider->ConvertToAlgId("RNG/GLOBAL");

    // Create random number generator context
    auto rng = cryptoProvider->CreateRandomGeneratorCtx(algId);
    ASSERT_TRUE(rng) << rng.Error().Message();

    // request generation from crypto service through cryptoprovider
    auto out = rng.Value()->Generate(count);
    ASSERT_TRUE(out) << out.Error().Message();

    LOG_INFO << "rng: " << api::utils::bytes::toHex(*out).c_str();

    ASSERT_EQ(out->size(), count);

    // Test Global RNG to return false for  Seed(), SetKey and AddEntropy()
    algId = cryptoProvider->ConvertToAlgId("AES-128");
    auto seed = cryptoProvider->GenerateSeed(algId, kAllowPrototypedOnly).Value();
    ASSERT_FALSE(rng.Value()->Seed(*seed));

    auto key = cryptoProvider->GenerateSymmetricKey(algId, kAllowDataEncryption).Value();
    ASSERT_FALSE(rng.Value()->SetKey(*key));

    ReadOnlyMemRegion buff{};
    ASSERT_FALSE(rng.Value()->AddEntropy(buff));
}

TEST(CrypRandomGenerator, GenerateRandomData)
{
    const int count = 16;
    auto randomData = GenerateRandomData(count);

    LOG_INFO << "rng: " << api::utils::bytes::toHex(*randomData).c_str();

    ASSERT_EQ(randomData->size(), count);
}

} // namespace qt
} // namespace crypto
} // namespace ara
