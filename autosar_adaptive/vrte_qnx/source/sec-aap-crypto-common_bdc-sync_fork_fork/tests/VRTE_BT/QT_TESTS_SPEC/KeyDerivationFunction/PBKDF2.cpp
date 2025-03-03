/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "gtest/gtest.h"

using namespace ara::crypto::cryp;
using namespace ara::crypto;
using namespace api::utils;

namespace ara
{
namespace crypto
{
namespace qt
{
namespace
{
// **<Configuration>**

const auto kC1{kWolfsslInstanceSpecifier};

const char* kC2{"PBKDF2,SHA-1"};

const auto kC3{api::utils::bytes::fromHex(
    "73616c7453414c5473616c7453414c5473616c7453414c5473616c7453414c5473616c74")};

const auto kC5 = "import_data/txt/secret_seed_InvalidSize.txt";

const auto kC6 = "import_data/txt/secret_seed_kdf.txt";

const auto kC7 = "import_data/txt/aes_gcm128_kAllowDataEncryption.txt";

const auto kC8 = "import_data/txt/secret_salt.txt";

const auto kC9 = "AES-192";

const auto kC10 = "ECB/AES-192/PKCS7";

const auto kC11 = kAllowDerivedDataEncryption;

const auto kC12 = kAllowDataEncryption;

const auto kC14 = kAllowKdfMaterialAnyUsage;

const auto kC15 = kAllowKdfMaterial;

const auto kC16 = "GCM/AES-128";

const auto kC17 = uint32_t{4096};

const auto kC18 = "import_data/txt/aes_256_pbkdf.txt";

const auto kC19 = "import_data/txt/kdfMat_Enc_DerivDataEnc.txt";

const auto kC20 = api::utils::bytes::fromHex("79656c6c6f77207375626d6172696e65");

const auto kC21 = api::utils::bytes::fromHex("9740760e911e400e61669d3c30e79e2c");

const auto kC22 = api::utils::bytes::fromHex("c56f0eb455ec53c0bef7078b6dcbb894");

const auto kC23 = api::utils::bytes::fromHex("c02f029dc1e8b5244cb598c0b85a2803");

auto kC24 = kDummyCPInstanceSpecifier;

} // namespace

TEST(KeyDerivationFunctionPBKDF2, QT_1)
{
    auto provider = LoadCryptoProvider(kC1);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2);
    ASSERT_NE(algId, kAlgIdUndefined);

    // TS1
    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    const auto& keyDerivationCtx = ctx.Value();

    // TS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey28 = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC7);
    ASSERT_TRUE(symmKey28);
    ASSERT_TRUE(symmKey28.HasValue());

    // TS3
    auto result = keyDerivationCtx->SetSourceKeyMaterial(*symmKey28.Value());
    ASSERT_FALSE(result.HasValue()) << "Value : "
                                    << "";
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation))
        << "Error : " << result.Error().Message();

    // TS4
    auto symmKey44 = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC18);
    ASSERT_TRUE(symmKey44);
    ASSERT_TRUE(symmKey44.HasValue());

    // TS5
    result = keyDerivationCtx->SetSourceKeyMaterial(*symmKey44.Value());
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
}

TEST(KeyDerivationFunctionPBKDF2, QT_2)
{
    auto provider = LoadCryptoProvider(kC1);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto algIdAes = provider->ConvertToAlgId(kC9);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    const auto& keyDerivationCtx = ctx.Value();

    // TS1
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey45 = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC19);
    ASSERT_TRUE(symmKey45.HasValue()) << "Error : " << symmKey45.Error().Message();

    const auto& symkeyRes = symmKey45.Value();
    ASSERT_TRUE(symkeyRes);

    // TS2
    auto result = keyDerivationCtx->SetSourceKeyMaterial(*symkeyRes);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS3
    auto res = keyDerivationCtx->Init({}, algIdAes, kC15);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUsageViolation)) << "Error : " << res.Error().Message();

    // TS4
    res = keyDerivationCtx->Init({}, algIdAes, kC12);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST(KeyDerivationFunctionPBKDF2, QT_3)
{
    auto provider = LoadCryptoProvider(kC1);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    const auto& keyDerivationCtx = ctx.Value();

    // TS1
    auto result = keyDerivationCtx->AddSalt({});
    ASSERT_FALSE(result.HasValue()) << "Value : "
                                    << "";
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize))
        << "Error : " << result.Error().Message();

    // TS2
    result = keyDerivationCtx->AddSalt(kC3);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
}

TEST(KeyDerivationFunctionPBKDF2, QT_4)
{
    auto provider = LoadCryptoProvider(kC1);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    const auto& keyDerivationCtx = ctx.Value();

    // TS1
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto secretSeed41 = util::ImportSecuredObjFromFile<cryp::SecretSeed>(*provider, *ksp, kC5);
    ASSERT_TRUE(secretSeed41.HasValue()) << "Error : " << secretSeed41.Error().Message();

    // TS2
    auto result = keyDerivationCtx->AddSecretSalt(*secretSeed41.Value());
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize))
        << "Error : " << result.Error().Message();

    // TS3
    auto secretSeed42 = util::ImportSecuredObjFromFile<cryp::SecretSeed>(*provider, *ksp, kC6);
    ASSERT_TRUE(secretSeed42.HasValue()) << "Error : " << secretSeed42.Error().Message();
    const auto& secretSeedRes42 = secretSeed42.Value();

    // TS4
    result = keyDerivationCtx->AddSecretSalt(*secretSeedRes42);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
}

TEST(KeyDerivationFunctionPBKDF2, QT_5)
{
    auto provider = LoadCryptoProvider(kC1);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto algIdAes = provider->ConvertToAlgId(kC9);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    const auto& keyDerivationCtx = ctx.Value();

    // TS1
    auto result = keyDerivationCtx->Reset();
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS2
    auto allowedUsage = keyDerivationCtx->GetTargetAllowedUsage();
    ASSERT_TRUE(allowedUsage == kC14);

    // TS3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto secretSeed43 = util::ImportSecuredObjFromFile<cryp::SecretSeed>(*provider, *ksp, kC8);
    ASSERT_TRUE(secretSeed43.HasValue()) << "Error : " << secretSeed43.Error().Message();

    const auto& secretSeedRes43 = secretSeed43.Value();

    // TS4
    result = keyDerivationCtx->SetSourceKeyMaterial(*secretSeedRes43);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS5
    allowedUsage = keyDerivationCtx->GetTargetAllowedUsage();
    std::cout << "allowedUsage:" << allowedUsage;
    ASSERT_TRUE(allowedUsage == (kC15 | kC12 | kC11));

    // TS6
    auto init = keyDerivationCtx->Init({}, algIdAes, kC12);
    ASSERT_TRUE(init.HasValue()) << "Error : " << init.Error().Message();

    // TS7
    allowedUsage = keyDerivationCtx->GetTargetAllowedUsage();
    ASSERT_TRUE(allowedUsage == kC12);
}

TEST(KeyDerivationFunctionPBKDF2, QT_6)
{
    auto provider = LoadCryptoProvider(kC1);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto algIdAes = provider->ConvertToAlgId(kC9);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    auto algIdEcb = provider->ConvertToAlgId(kC10);
    ASSERT_NE(algIdEcb, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());

    // TS1
    auto ctx2 = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx2.HasValue());
    const auto& keyDerivationCtx2 = ctx2.Value();

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // TS2
    auto symmKey45 = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC19);
    ASSERT_TRUE(symmKey45.HasValue()) << "Error : " << symmKey45.Error().Message();
    const auto& symkeyRes = symmKey45.Value();

    // TS3
    auto result = keyDerivationCtx2->SetSourceKeyMaterial(*symkeyRes);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS4
    result = keyDerivationCtx2->Init({}, algIdAes, kC12);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS5
    result = keyDerivationCtx2->AddSalt(kC3);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS6
    auto config = keyDerivationCtx2->ConfigIterations(kC17);
    ASSERT_TRUE(config == kC17);

    // TS7
    auto derivedKey = keyDerivationCtx2->DeriveKey(false, true);
    ASSERT_TRUE(derivedKey.HasValue()) << "Error : " << derivedKey.Error().Message();

    const auto& derivedKeyRes = derivedKey.Value();
    ASSERT_TRUE(derivedKeyRes);

    // TS8
    auto ecbCtx = provider->CreateSymmetricBlockCipherCtx(algIdEcb);
    ASSERT_TRUE(ecbCtx.HasValue()) << "Error : " << ecbCtx.Error().Message();
    const auto& ecbCtxRes = ecbCtx.Value();

    // TS9
    auto setKey = ecbCtxRes->SetKey(*derivedKeyRes, CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKey.HasValue()) << "Error : " << setKey.Error().Message();

    // TS10
    auto cipherText = ecbCtxRes->ProcessBlocks(kC20);
    ASSERT_TRUE(cipherText.HasValue()) << "Error : " << cipherText.Error().Message();
    ASSERT_NE(cipherText->size(), 0);

    // TS11
    bool status = api::utils::bytes::eq(*cipherText, kC21);
    ASSERT_TRUE(status) << "expected=" << api::utils::bytes::toHex(kC21) << "\n"
                        << "actual  =" << api::utils::bytes::toHex(*cipherText);

    // TS12
    auto extensionService = keyDerivationCtx2->GetExtensionService();
    ASSERT_TRUE(extensionService);

    // TS13
    auto keyIdSize = keyDerivationCtx2->GetKeyIdSize();
    ASSERT_EQ(keyIdSize, 0);

    // TS14
    auto targetAlgId = keyDerivationCtx2->GetTargetAlgId();
    ASSERT_EQ(targetAlgId, algIdAes);
}

TEST(KeyDerivationFunctionPBKDF2, QT_7)
{
    auto provider = LoadCryptoProvider(kC1);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto algIdAes = provider->ConvertToAlgId(kC9);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    auto algIdAuth = provider->ConvertToAlgId(kC16);
    ASSERT_NE(algIdAuth, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());

    // TS1
    auto ctx2 = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx2.HasValue());
    const auto& keyDerivationCtx2 = ctx2.Value();

    // TS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey45 = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC19);
    ASSERT_TRUE(symmKey45.HasValue()) << "Error : " << symmKey45.Error().Message();
    const auto& symkeyRes = symmKey45.Value();

    // TS3
    auto secretSeed43 = util::ImportSecuredObjFromFile<cryp::SecretSeed>(*provider, *ksp, kC8);
    ASSERT_TRUE(secretSeed43.HasValue()) << "Error : " << secretSeed43.Error().Message();
    const auto& secretSeedRes = secretSeed43.Value();

    // TS4
    auto result = keyDerivationCtx2->SetSourceKeyMaterial(*symkeyRes);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS5
    result = keyDerivationCtx2->Init({}, algIdAes, kC12);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS6
    result = keyDerivationCtx2->AddSecretSalt(*secretSeedRes);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS7
    auto config = keyDerivationCtx2->ConfigIterations(kC17);
    ASSERT_TRUE(config == kC17);

    // TS8
    auto const derivedSeed = keyDerivationCtx2->DeriveSeed(false, true);
    ASSERT_TRUE(derivedSeed.HasValue()) << "Error : " << derivedSeed.Error().Message();

    const auto& derivedSeedRes = derivedSeed.Value();
    ASSERT_TRUE(derivedSeedRes);

    // TS9
    auto authCtx = provider->CreateAuthCipherCtx(algIdAuth);
    ASSERT_TRUE(authCtx.HasValue()) << "Error : " << authCtx.Error().Message();
    const auto& authCtxRes = authCtx.Value();

    // TS10
    auto symKey28 = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC7);
    ASSERT_TRUE(symKey28.HasValue()) << "Error : " << symKey28.Error().Message();
    const auto& symKey28Res = symKey28.Value();

    // TS11
    auto setKey = authCtxRes->SetKey(*symKey28Res, CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKey.HasValue()) << "Error : " << setKey.Error().Message();

    // TS12
    auto startWithSeed = authCtxRes->Start(*derivedSeedRes);
    ASSERT_TRUE(startWithSeed.HasValue()) << "Error : " << startWithSeed.Error().Message();

    // TS13
    auto cipherText = authCtxRes->ProcessConfidentialData(kC20, ara::core::nullopt);
    ASSERT_TRUE(cipherText.HasValue()) << "Error : " << cipherText.Error().Message();

    // TS14
    bool status = api::utils::bytes::eq(*cipherText, kC22);
    ASSERT_TRUE(status) << "expected=" << api::utils::bytes::toHex(kC22) << "\n"
                        << "actual  =" << api::utils::bytes::toHex(*cipherText);

    // TS15
    auto tag = authCtxRes->GetDigest();
    ASSERT_TRUE(tag.HasValue()) << "Error : " << tag.Error().Message();

    // TS16
    bool sta = api::utils::bytes::eq(*tag, kC23);
    ASSERT_TRUE(sta) << "expected=" << api::utils::bytes::toHex(kC23) << "\n"
                     << "actual  =" << api::utils::bytes::toHex(*tag);
}

TEST(KeyDerivationFunctionPBKDF2, QT_8)
{
    // [TS1]
    auto provider = LoadCryptoProvider(kC1);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto aesAlgId = provider->ConvertToAlgId(kC9);
    ASSERT_NE(aesAlgId, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    const auto& keyDerivationCtx = ctx.Value();

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // [TS2]
    auto dummyProvider = LoadCryptoProvider(kC24);
    ASSERT_TRUE(dummyProvider);

    // [TS3]
    auto dummySymmKey = dummyProvider->GenerateSymmetricKey(aesAlgId, kC14);
    ASSERT_TRUE(dummySymmKey.HasValue());

    // [TS4]
    const auto& dummyKeyValue = dummySymmKey.Value();
    auto resSetDummyKey = keyDerivationCtx->SetSourceKeyMaterial(*dummyKeyValue);
    ASSERT_FALSE(resSetDummyKey.HasValue());
    ASSERT_TRUE(resSetDummyKey.CheckError(CryptoErrc::kIncompatibleObject))
        << "Error : " << resSetDummyKey.Error().Message();
}

} // namespace qt
} // namespace crypto
} // namespace ara
