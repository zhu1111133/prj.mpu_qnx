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
// **<Configuration>**

// C1
const ara::core::InstanceSpecifier kC1InstanceSpecifier{"wolfssl"};
// C2
const char* kC2AlgId{"PBKDF2,SHA-1"};
// C3
const std::vector<std::uint8_t> kC3SaltToAdd{api::utils::bytes::fromHex(
    "73616c7453414c5473616c7453414c5473616c7453414c5473616c7453414c5473616c74")};
// C4
ReadOnlyMemRegion kC4romr{};
// C5
const std::string kC5KeyDataFile41 = "import_data/txt/secret_seed_InvalidSize.txt";
// C6
const std::string kC6KeyDataFile42 = "import_data/txt/secret_seed_kdf.txt";
// C7
const std::string kC7KeyDataFile28 = "import_data/txt/aes_gcm128_kAllowDataEncryption.txt";
// C8
const std::string kC8KeyDataFile43 = "import_data/txt/secret_salt.txt";
// C9
const char* kC9AlgId{"AES-192"};
// C10
const char* kC10AlgId{"ECB/AES-192/PKCS7"};
// C11
const AllowedUsageFlags kC11AllowUsage = kAllowDerivedDataEncryption;
// C12
const AllowedUsageFlags kC12AllowUsage = kAllowDataEncryption;
// C13
const AllowedUsageFlags kC14AllowUsage = kAllowKdfMaterialAnyUsage;
// C14
const AllowedUsageFlags kC15AllowUsage = kAllowKdfMaterial;
// C15
const char* kC16AlgId{"GCM/AES-128"};
// C16
const uint32_t kC17Iterations = 4096;
// C17
const std::string kC18KeyDataFile44 = "import_data/txt/aes_256_pbkdf.txt";
// C18
const std::string kC19KeyDataFile45 = "import_data/txt/kdfMat_Enc_DerivDataEnc.txt";
// C19
const std::vector<std::uint8_t> kC20Msg{
    api::utils::bytes::fromHex("79656c6c6f77207375626d6172696e65")};
// C20
const std::vector<std::uint8_t> kC21Expected{
    api::utils::bytes::fromHex("9740760e911e400e61669d3c30e79e2c")};
// C21
const std::vector<std::uint8_t> kC22ExpectedCipherText{
    api::utils::bytes::fromHex("c56f0eb455ec53c0bef7078b6dcbb894")};
// C22
const std::vector<std::uint8_t> kC23ExpectedTag{
    api::utils::bytes::fromHex("c02f029dc1e8b5244cb598c0b85a2803")};
// C23
ara::core::InstanceSpecifier kInstanceSpecifierDummy("dummyCP");

TEST(KeyDerivationFunction, QT_1)
{
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2AlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& keyDerivationCtx = ctx.Value();

    // TS1
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey28 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC7KeyDataFile28);
    ASSERT_TRUE(symmKey28);
    ASSERT_TRUE(symmKey28.HasValue());

    // TS2
    auto result = keyDerivationCtx->SetSourceKeyMaterial(*symmKey28.Value());
    ASSERT_FALSE(result.HasValue()) << "Value : "
                                    << "";
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation))
        << "Error : " << result.Error().Message();

    // TS3
    auto symmKey44 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC18KeyDataFile44);
    ASSERT_TRUE(symmKey44);
    ASSERT_TRUE(symmKey44.HasValue());

    // TS4
    result = keyDerivationCtx->SetSourceKeyMaterial(*symmKey44.Value());
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

}

TEST(KeyDerivationFunction, QT_2)
{
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2AlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto algIdAes = provider->ConvertToAlgId(kC9AlgId);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& keyDerivationCtx = ctx.Value();

    // TS1
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey45 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC19KeyDataFile45);
    ASSERT_TRUE(symmKey45.HasValue()) << "Error : " << symmKey45.Error().Message();

    auto& symkeyRes = symmKey45.Value();
    ASSERT_TRUE(symkeyRes);

    // TS2
    auto result = keyDerivationCtx->SetSourceKeyMaterial(*symkeyRes);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS3
    auto res = keyDerivationCtx->Init(kC4romr, algIdAes, kC15AllowUsage);
    ASSERT_FALSE(res.HasValue()) << "Value : "
                                 << "";
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUsageViolation)) << "Error : " << res.Error().Message();

    // TS4
    res = keyDerivationCtx->Init(kC4romr, algIdAes, kC12AllowUsage);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST(KeyDerivationFunction, QT_3)
{
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2AlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& keyDerivationCtx = ctx.Value();

    // TS1
    auto result = keyDerivationCtx->AddSalt(kC4romr);
    ASSERT_FALSE(result.HasValue()) << "Value : "
                                    << "";
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize))
        << "Error : " << result.Error().Message();

    // TS2
    result = keyDerivationCtx->AddSalt(kC3SaltToAdd);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
}

TEST(KeyDerivationFunction, QT_4)
{
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2AlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& keyDerivationCtx = ctx.Value();

    // TS1
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto secretSeed41 =
        util::ImportSecuredObjFromFile<cryp::SecretSeed>(*provider, *ksp, kC5KeyDataFile41);
    ASSERT_TRUE(secretSeed41.HasValue()) << "Error : " << secretSeed41.Error().Message();

    // TS2
    auto result = keyDerivationCtx->AddSecretSalt(*secretSeed41.Value());
    ASSERT_FALSE(result.HasValue()) << "Value : "
                                    << "";
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize))
        << "Error : " << result.Error().Message();

    // TS3
    auto secretSeed42 =
        util::ImportSecuredObjFromFile<cryp::SecretSeed>(*provider, *ksp, kC6KeyDataFile42);
    ASSERT_TRUE(secretSeed42.HasValue()) << "Error : " << secretSeed42.Error().Message();
    auto& secretSeedRes42 = secretSeed42.Value();

    // TS4
    result = keyDerivationCtx->AddSecretSalt(*secretSeedRes42);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
}

TEST(KeyDerivationFunction, QT_5)
{
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2AlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto algIdAes = provider->ConvertToAlgId(kC9AlgId);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& keyDerivationCtx = ctx.Value();

    // TS1
    auto result = keyDerivationCtx->Reset();
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS2
    auto allowedUsage = keyDerivationCtx->GetTargetAllowedUsage();
    ASSERT_TRUE(allowedUsage == kC14AllowUsage);

    // TS3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto secretSeed43 =
        util::ImportSecuredObjFromFile<cryp::SecretSeed>(*provider, *ksp, kC8KeyDataFile43);
    ASSERT_TRUE(secretSeed43.HasValue()) << "Error : " << secretSeed43.Error().Message();

    auto& secretSeedRes43 = secretSeed43.Value();

    // TS4
    result = keyDerivationCtx->SetSourceKeyMaterial(*secretSeedRes43);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS5
    allowedUsage = keyDerivationCtx->GetTargetAllowedUsage();
    std::cout << "allowedUsage:" << allowedUsage;
    ASSERT_TRUE(allowedUsage == (kC15AllowUsage | kC12AllowUsage | kC11AllowUsage));

    // TS6
    auto init = keyDerivationCtx->Init(kC4romr, algIdAes, kC12AllowUsage);
    ASSERT_TRUE(init.HasValue()) << "Error : " << init.Error().Message();

    // TS7
    allowedUsage = keyDerivationCtx->GetTargetAllowedUsage();
    ASSERT_TRUE(allowedUsage == kC12AllowUsage);
}

TEST(KeyDerivationFunction, QT_6)
{
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2AlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto algIdAes = provider->ConvertToAlgId(kC9AlgId);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    auto algIdEcb = provider->ConvertToAlgId(kC10AlgId);
    ASSERT_NE(algIdEcb, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());

    // TS1
    auto ctx2 = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx2.HasValue());
    auto& keyDerivationCtx2 = ctx2.Value();

    // TS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey45 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC19KeyDataFile45);
    ASSERT_TRUE(symmKey45.HasValue()) << "Error : " << symmKey45.Error().Message();
    auto& symkeyRes = symmKey45.Value();

    // TS3
    auto result = keyDerivationCtx2->SetSourceKeyMaterial(*symkeyRes);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS4
    result = keyDerivationCtx2->Init(kC4romr, algIdAes, kC12AllowUsage);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS5
    result = keyDerivationCtx2->AddSalt(kC3SaltToAdd);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS6
    auto config = keyDerivationCtx2->ConfigIterations(kC17Iterations);
    ASSERT_TRUE(config == kC17Iterations);

    // TS7
    auto derivedKey = keyDerivationCtx2->DeriveKey(false, true);
    ASSERT_TRUE(derivedKey.HasValue()) << "Error : " << result.Error().Message();

    auto& derivedKeyRes = derivedKey.Value();
    ASSERT_TRUE(derivedKeyRes);

    // TS8
    auto ecbCtx = provider->CreateSymmetricBlockCipherCtx(algIdEcb);
    ASSERT_TRUE(ecbCtx.HasValue()) << "Error : " << result.Error().Message();
    auto& ecbCtxRes = ecbCtx.Value();

    // TS9
    auto setKey = ecbCtxRes->SetKey(*derivedKeyRes, CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKey.HasValue()) << "Error : " << result.Error().Message();

    auto cipherText = ecbCtxRes->ProcessBlocks(kC20Msg);
    ASSERT_TRUE(cipherText.HasValue()) << "Error : " << cipherText.Error().Message();
    ASSERT_NE(cipherText->size(), 0);

    // TS11
    bool status = api::utils::bytes::eq(*cipherText, kC21Expected);
    ASSERT_TRUE(status) << "expected=" << api::utils::bytes::toHex(kC21Expected) << "\n"
                        << "actual  =" << api::utils::bytes::toHex(*cipherText);

    auto extensionService = keyDerivationCtx2->GetExtensionService();
    ASSERT_TRUE(extensionService);

    auto keyIdSize = keyDerivationCtx2->GetKeyIdSize();
    ASSERT_EQ(keyIdSize, 0);

    auto targetAlgId = keyDerivationCtx2->GetTargetAlgId();
    ASSERT_EQ(targetAlgId, algIdAes);
}

TEST(KeyDerivationFunction, QT_7)
{
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2AlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto algIdAes = provider->ConvertToAlgId(kC9AlgId);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    auto algIdAuth = provider->ConvertToAlgId(kC16AlgId);
    ASSERT_NE(algIdAuth, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());

    // TS1
    auto ctx2 = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx2.HasValue());
    auto& keyDerivationCtx2 = ctx2.Value();

    // TS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey45 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC19KeyDataFile45);
    ASSERT_TRUE(symmKey45.HasValue()) << "Error : " << symmKey45.Error().Message();
    auto& symkeyRes = symmKey45.Value();

    // TS3
    auto secretSeed43 =
        util::ImportSecuredObjFromFile<cryp::SecretSeed>(*provider, *ksp, kC8KeyDataFile43);
    ASSERT_TRUE(secretSeed43.HasValue()) << "Error : " << secretSeed43.Error().Message();
    auto& secretSeedRes = secretSeed43.Value();

    // TS4
    auto result = keyDerivationCtx2->SetSourceKeyMaterial(*symkeyRes);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS5
    result = keyDerivationCtx2->Init(kC4romr, algIdAes, kC12AllowUsage);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS6
    result = keyDerivationCtx2->AddSecretSalt(*secretSeedRes);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();

    // TS7
    auto config = keyDerivationCtx2->ConfigIterations(kC17Iterations);
    ASSERT_TRUE(config == kC17Iterations);

    // TS8
    auto const derivedSeed = keyDerivationCtx2->DeriveSeed(false, true);
    ASSERT_TRUE(derivedSeed.HasValue()) << "Error : " << derivedSeed.Error().Message();

    auto& derivedSeedRes = derivedSeed.Value();
    ASSERT_TRUE(derivedSeedRes);

    // TS9
    auto authCtx = provider->CreateAuthCipherCtx(algIdAuth);
    ASSERT_TRUE(authCtx.HasValue()) << "Error : " << authCtx.Error().Message();
    auto& authCtxRes = authCtx.Value();

    // TS10
    auto symKey28 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC7KeyDataFile28);
    ASSERT_TRUE(symKey28.HasValue()) << "Error : " << symKey28.Error().Message();
    auto& symKey28Res = symKey28.Value();

    // TS11
    auto setKey = authCtxRes->SetKey(*symKey28Res, CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKey.HasValue()) << "Error : " << setKey.Error().Message();

    // TS12
    auto startWithSeed = authCtxRes->Start(*derivedSeedRes);
    ASSERT_TRUE(startWithSeed.HasValue()) << "Error : " << startWithSeed.Error().Message();

    // TS13
    auto cipherText = authCtxRes->ProcessConfidentialData(kC20Msg, ara::core::nullopt);
    ASSERT_TRUE(cipherText.HasValue()) << "Error : " << cipherText.Error().Message();

    // TS14
    bool status = api::utils::bytes::eq(*cipherText, kC22ExpectedCipherText);
    ASSERT_TRUE(status) << "expected=" << api::utils::bytes::toHex(kC22ExpectedCipherText) << "\n"
                        << "actual  =" << api::utils::bytes::toHex(*cipherText);

    // TS15
    auto tag = authCtxRes->GetDigest();
    ASSERT_TRUE(tag.HasValue()) << "Error : " << tag.Error().Message();

    // TS16
    bool sta = api::utils::bytes::eq(*tag, kC23ExpectedTag); //
    ASSERT_TRUE(sta) << "expected=" << api::utils::bytes::toHex(kC23ExpectedTag) << "\n"
                     << "actual  =" << api::utils::bytes::toHex(*tag);
}

TEST(KeyDerivationFunction, QT_8)
{
    // [TS1]
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algId = provider->ConvertToAlgId(kC2AlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto aesAlgId = provider->ConvertToAlgId(kC9AlgId);
    ASSERT_NE(aesAlgId, kAlgIdUndefined);

    auto ctx = provider->CreateKeyDerivationFunctionCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& keyDerivationCtx = ctx.Value();

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // [TS2]
    auto dummyProvider = LoadCryptoProvider(kInstanceSpecifierDummy);
    ASSERT_TRUE(dummyProvider);

    // [TS3]
    auto dummySymmKey = dummyProvider->GenerateSymmetricKey(aesAlgId, kAllowKdfMaterial);
    ASSERT_TRUE(dummySymmKey.HasValue());

    // [TS4]
    auto& dummyKeyValue = dummySymmKey.Value();
    auto resSetDummyKey = keyDerivationCtx->SetSourceKeyMaterial(*dummyKeyValue);
    ASSERT_FALSE(resSetDummyKey.HasValue());
    ASSERT_TRUE(resSetDummyKey.CheckError(CryptoErrc::kIncompatibleObject)) << "Error : " << resSetDummyKey.Error().Message();

}


} // namespace qt
} // namespace crypto
} // namespace ara
