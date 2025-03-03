/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include <string>

#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

/*
| **<Configuration>**
|   C1) CryptoAlgId = "RNG_LOCAL"
|   C2) CryptoAlgId = "RNG_GLOBAL"
|   C3) std::uint32_t count = 100
|   C4) const std::vector<std::uint8_t> seed{0, 1, 2, 3, 4, 5, 6, 7, 8, 9}
|   C5)const std::vector<std::uint8_t> entropy{0, 1, 2, 3, 4, 5, 6, 7, 8, 9}
|   C6)const std::vector<std::uint8_t> empty_entropy{}
|   C7) CryptoAlgId = "AES_128"
*/

// [C1]
#define RNG_LOCAL_ALGID "RNG/LOCAL"

// [C2]
#define RNG_GLOBAL_ALGID "RNG/GLOBAL"

// [C3]
std::uint32_t count = 100;

// [C4]
const std::vector<std::uint8_t> kSeed{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

// [C5]
const std::vector<std::uint8_t> kEntropy{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

// [C6]
const std::vector<std::uint8_t> kEmptyEntropy{};

// [C7]
#define AES_ALGID "AES-128"

// [C8]
std::uint32_t countOverLimit = 66333;

// [C9]
const int kBytesToGenerate = 16;

namespace ara
{
namespace crypto
{
namespace qt
{
TEST(RandomNumberGenerator, QT1_GenerateGlobalState)
{
    //[TS1]
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto rngGlobalAlgId = cryptoProvider->ConvertToAlgId(RNG_GLOBAL_ALGID);
    auto aesAlgId = cryptoProvider->ConvertToAlgId(AES_ALGID);
    ASSERT_TRUE(rngGlobalAlgId);
    ASSERT_TRUE(aesAlgId);

    auto ctx = cryptoProvider->CreateRandomGeneratorCtx(rngGlobalAlgId);
    ASSERT_TRUE(ctx.HasValue()) << "Error : " << ctx.Error().Message();
    auto& rngCtx = ctx.Value();

    //[TS2]
    auto seedRes = rngCtx->Seed(kSeed);
    ASSERT_FALSE(seedRes);

    //[TS3]
    auto secretSeed = cryptoProvider->GenerateSeed(aesAlgId, kAllowDataEncryption);
    ASSERT_TRUE(secretSeed.HasValue()) << "Error : " << secretSeed.Error().Message();
    ASSERT_NE(secretSeed.Value()->GetPayloadSize(), 0);

    //[TS4]
    seedRes = rngCtx->Seed(*secretSeed.Value());
    ASSERT_FALSE(seedRes);

    //[TS5]
    auto rngSecretSeed = cryptoProvider->GenerateSeed(aesAlgId, kAllowRngInit);
    ASSERT_TRUE(rngSecretSeed.HasValue());
    ASSERT_NE(rngSecretSeed.Value()->GetPayloadSize(), 0);

    //[TS6]
    seedRes = rngCtx->Seed(*rngSecretSeed.Value());
    ASSERT_FALSE(seedRes);

    // TS7
    auto keyAllowDataEnc = cryptoProvider->GenerateSymmetricKey(aesAlgId, kAllowDataEncryption);
    ASSERT_TRUE(keyAllowDataEnc) << keyAllowDataEnc.Error().Message();

    // TS8
    auto setKeyRes = rngCtx->SetKey(*keyAllowDataEnc.Value());
    ASSERT_FALSE(setKeyRes);

    // TS9
    auto keyAllowRngInit = cryptoProvider->GenerateSymmetricKey(aesAlgId, kAllowRngInit);
    ASSERT_TRUE(keyAllowRngInit) << keyAllowRngInit.Error().Message();

    // TS10
    setKeyRes = rngCtx->SetKey(*keyAllowRngInit.Value());
    ASSERT_FALSE(setKeyRes);

    // TS11
    auto entropyRes = rngCtx->AddEntropy(kEmptyEntropy);
    ASSERT_FALSE(entropyRes);

    // TS12
    auto generateRes = rngCtx->Generate(count);
    ASSERT_TRUE(generateRes.HasValue());

    // TS12
    generateRes = rngCtx->Generate(countOverLimit);
    ASSERT_TRUE(generateRes.CheckError(CryptoErrc::kBusyResource));

    // TS13
    auto extensionService = rngCtx->GetExtensionService();
    ASSERT_TRUE(extensionService);
}

TEST(RandomNumberGenerator, QT2_GenerateLocalState)
{
    //[TS1]
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto rngLocalAlgId = cryptoProvider->ConvertToAlgId(RNG_LOCAL_ALGID);
    auto aesAlgId = cryptoProvider->ConvertToAlgId(AES_ALGID);
    ASSERT_TRUE(rngLocalAlgId);
    ASSERT_TRUE(aesAlgId);

    auto ctx = cryptoProvider->CreateRandomGeneratorCtx(rngLocalAlgId, true);
    ASSERT_TRUE(ctx.HasValue()) << "Error : " << ctx.Error().Message();
    auto& rngCtx = ctx.Value();

    // TS2 SWS_CRYPT_00505
    auto seedRes = rngCtx->Seed(kSeed);
    ASSERT_FALSE(seedRes);

    // TS3
    auto generateRes = rngCtx->Generate(count);
    ASSERT_TRUE(generateRes.HasValue()) << "Error : " << generateRes.Error().Message();

    // TS4 SWS_CRYPT_00508
    generateRes = rngCtx->Generate(countOverLimit);
    ASSERT_TRUE(generateRes.CheckError(CryptoErrc::kUninitializedContext));
    ASSERT_FALSE(generateRes.HasValue()) << "Error : " << generateRes.Error().Message();
}

TEST(RandomNumberGenerator, QT3_GenerateRandombytes)
{
    auto randomData = GenerateRandomData(kBytesToGenerate);
    ASSERT_TRUE(randomData) << randomData.Error().Message();

    ASSERT_EQ(randomData->size(), kBytesToGenerate);

    LOG_INFO << "RNG:" << api::utils::bytes::toHex(*randomData);
}

} // namespace qt
} // namespace crypto
} // namespace ara
