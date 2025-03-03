/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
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
namespace
{
void KeyDiversify(const std::string inAlgId)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto algId = cryptoProvider->ConvertToAlgId(inAlgId.c_str());
    auto targetAlgId = cryptoProvider->ConvertToAlgId("AES-128");

    auto keyDeriv = cryptoProvider->CreateKeyDerivationFunctionCtx(algId).Value();

    std::uint8_t salt[16] = {
        0x00,
        0x00,
        0x00,
        0x00,
        0x00,
        0x00,
        0x00,
        0x00,
        0x00,
        0x00,
        0x00,
        0x00,
        0x00,
        0x00,
        0x00,
        0x00,
    };

    ReadOnlyMemRegion saltIn(salt, sizeof(salt));

    auto sourceKmRes = cryptoProvider->GenerateSeed(targetAlgId,
                                                    kAllowKdfMaterial | kAllowDataEncryption |
                                                        kAllowDerivedDataEncryption);
    ASSERT_TRUE(sourceKmRes) << sourceKmRes.Error().Message();
    auto& sourceKm = sourceKmRes.Value();
    ASSERT_TRUE(sourceKm);

    auto sourceMaterial = keyDeriv->SetSourceKeyMaterial(*sourceKm);
    ASSERT_TRUE(sourceMaterial.HasValue()) << "Error : " << sourceMaterial.Error().Message();

    auto isInit = keyDeriv->Init(ReadOnlyMemRegion{}, targetAlgId, kAllowDataEncryption);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    auto addSaltResult = keyDeriv->AddSalt(saltIn);
    ASSERT_TRUE(addSaltResult.HasValue()) << "Error : " << addSaltResult.Error().Message();

    keyDeriv->ConfigIterations(1);

    auto keyRes = keyDeriv->DeriveKey();
    ASSERT_TRUE(keyRes) << keyRes.Error().Message();
    auto& key = keyRes.Value();
    ASSERT_TRUE(key);
}

} // namespace

TEST(CrypKeyDerivationFunction, KeyDerived)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Data provider for encryption
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    //********************************
    // Create Key derivation context
    auto algId = cryptoProvider->ConvertToAlgId("PBKDF2,SHA-1");

    auto keyDerivFunc = cryptoProvider->CreateKeyDerivationFunctionCtx(algId).Value();

    auto targetAlgId = cryptoProvider->ConvertToAlgId("AES-128");

    auto sourceKm = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_pbkdf2_password");
    ASSERT_TRUE(sourceKm);

    auto res = keyDerivFunc->SetSourceKeyMaterial(*sourceKm.Value());
    ASSERT_TRUE(res.HasValue()) << res.Error().Message();

    res = keyDerivFunc->Init(ReadOnlyMemRegion{}, targetAlgId, kAllowDataEncryption);
    ASSERT_TRUE(res.HasValue()) << res.Error().Message();

    std::uint8_t salt[] = "salt000000000000";
    ReadOnlyMemRegion saltInput(salt, sizeof(salt) - 1);
    res = keyDerivFunc->AddSalt(saltInput);
    ASSERT_TRUE(res.HasValue()) << res.Error().Message();

    keyDerivFunc->ConfigIterations(1);

    auto deriveSymmKeyRes = keyDerivFunc->DeriveKey();
    ASSERT_TRUE(deriveSymmKeyRes) << deriveSymmKeyRes.Error().Message();
    auto& deriveSymmKey = deriveSymmKeyRes.Value();
    ASSERT_TRUE(deriveSymmKey);

    // Derive Key with SecretSeed Salt
    auto seed = cryptoProvider->GenerateSeed(targetAlgId, kAllowKdfMaterial).Value();
    ASSERT_TRUE(seed);

    res = keyDerivFunc->AddSecretSalt(*seed);
    ASSERT_TRUE(res.HasValue()) << res.Error().Message();

    auto deriveSymmKeySeedRes = keyDerivFunc->DeriveKey();
    ASSERT_TRUE(deriveSymmKeySeedRes) << deriveSymmKeySeedRes.Error().Message();
    auto& deriveSymmKeySeed = deriveSymmKeySeedRes.Value();
    ASSERT_TRUE(deriveSymmKeySeed);
}

TEST(CrypKeyDerivationFunction, SeedDerived)
{
    // Data provider for encryption
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    //********************************
    // Create Key derivation context
    auto algId = cryptoProvider->ConvertToAlgId("PBKDF2,SHA-1");

    auto keyDerivFunc = cryptoProvider->CreateKeyDerivationFunctionCtx(algId).Value();

    std::uint64_t targetAlgId = cryptoProvider->ConvertToAlgId("AES-256");

    auto sourceKmRes = cryptoProvider->GenerateSeed(targetAlgId,
                                                    kAllowKdfMaterial | kAllowDataEncryption |
                                                        kAllowDerivedDataEncryption);
    ASSERT_TRUE(sourceKmRes.HasValue()) << sourceKmRes.Error().Message();
    auto& sourceKm = sourceKmRes.Value();
    ASSERT_TRUE(sourceKm);

    auto res = keyDerivFunc->SetSourceKeyMaterial(*sourceKm);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();

    auto isInit = keyDerivFunc->Init(ReadOnlyMemRegion{}, targetAlgId, kAllowDataEncryption);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    std::uint8_t salt[] = "salt000000000000";
    ReadOnlyMemRegion saltInput(salt, sizeof(salt) - 1);

    res = keyDerivFunc->AddSalt(saltInput);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();

    keyDerivFunc->ConfigIterations(1);

    auto deriveSymmKey = keyDerivFunc->DeriveSeed().Value();
    ASSERT_TRUE(deriveSymmKey);

    // Derive Seed with SecretSeed Salt
    auto seed = cryptoProvider->GenerateSeed(targetAlgId, kAllowPrototypedOnly).Value();
    ASSERT_TRUE(seed);

    keyDerivFunc->AddSecretSalt(*seed);

    auto deriveSymmKeySeed = keyDerivFunc->DeriveSeed().Value();
    ASSERT_TRUE(deriveSymmKeySeed);
}

TEST(CrypKeyDerivationFunction, KeyDiversifyAesMp)
{
    KeyDiversify("AES-MP");
}

TEST(CrypKeyDerivationFunction, KeyDiversifyPbkdf2Md5)
{
    KeyDiversify("PBKDF2,MD5");
}

TEST(CrypKeyDerivationFunction, KeyDiversifyWithSeed)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    auto algId = cryptoProvider->ConvertToAlgId("AES-MP");
    std::uint64_t targetAlgId = cryptoProvider->ConvertToAlgId("AES-128");

    auto kdf = cryptoProvider->CreateKeyDerivationFunctionCtx(algId).Value();

    auto seedRes = cryptoProvider->GenerateSeed(targetAlgId,
                                                kAllowKdfMaterial | kAllowDataEncryption |
                                                    kAllowDerivedDataEncryption);
    ASSERT_TRUE(seedRes) << seedRes.Error().Message();
    auto& seed = seedRes.Value();
    ASSERT_TRUE(seed);

    auto sourceKmRes = cryptoProvider->GenerateSeed(targetAlgId,
                                                    kAllowKdfMaterial | kAllowDataEncryption |
                                                        kAllowDerivedDataEncryption);
    ASSERT_TRUE(sourceKmRes) << sourceKmRes.Error().Message();
    auto& sourceKm = sourceKmRes.Value();
    ASSERT_TRUE(sourceKm);

    auto res = kdf->SetSourceKeyMaterial(*sourceKm);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();

    res = kdf->Init(ReadOnlyMemRegion{}, targetAlgId, kAllowDataEncryption);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();

    res = kdf->AddSecretSalt(*seed);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();

    kdf->ConfigIterations(1);

    auto key = kdf->DeriveKey().Value();
    ASSERT_TRUE(key);
}

TEST(CrypKeyDerivationFunction, KeyDiversifyWithTestVectors)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto symKey = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*cryptoProvider,
                                                                     *ksp,
                                                                     "import_data/aes_ecb.bin");
    ASSERT_TRUE(symKey);

    auto targetAlgId = cryptoProvider->ConvertToAlgId("AES-128");
    auto algId = cryptoProvider->ConvertToAlgId("PBKDF2,SHA-256"); //???????

    auto keyDerivSymRes = cryptoProvider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(keyDerivSymRes) << keyDerivSymRes.Error().Message();
    auto& keyDerivSym = keyDerivSymRes.Value();

    auto res = keyDerivSym->SetSourceKeyMaterial(*symKey.Value());
    ASSERT_TRUE(res) << res.Error().Message();

    res = keyDerivSym->Init(ReadOnlyMemRegion{}, targetAlgId, kAllowDataEncryption);
    ASSERT_TRUE(res) << res.Error().Message();

    auto seed = cryptoProvider->GenerateSeed(targetAlgId, kAllowKdfMaterialAnyUsage).Value();

    res = keyDerivSym->AddSecretSalt(*seed);
    ASSERT_TRUE(res) << res.Error().Message();

    keyDerivSym->ConfigIterations(1);

    auto diversifiedKey = keyDerivSym->DeriveKey();
    ASSERT_TRUE(diversifiedKey) << diversifiedKey.Error().Message();

    ASSERT_TRUE(diversifiedKey.Value());
}

} // namespace qt
} // namespace crypto
} // namespace ara
