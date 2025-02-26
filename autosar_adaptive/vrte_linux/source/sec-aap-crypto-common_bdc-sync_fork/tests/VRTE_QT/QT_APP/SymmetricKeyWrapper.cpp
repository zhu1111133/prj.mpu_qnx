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
TEST(CrypSymmetricKeyWrapper, KeyWrapUnwrap)
{
    // Data provider for encryption
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    //********************************
    // Create Key wrap context
    const auto keyAlgId = cryptoProvider->ConvertToAlgId("AES-128");
    const auto ctxAlgId = cryptoProvider->ConvertToAlgId("KEYWRAP/AES-128");
    const auto targetAlgId = ctxAlgId;

    auto symmKeyWrapper = cryptoProvider->CreateSymmetricKeyWrapperCtx(ctxAlgId).Value();

    // Key to be wrapped
    auto keyToWrappRes =
        cryptoProvider->GenerateSymmetricKey(keyAlgId, kAllowDataEncryption | kAllowExport);
    ASSERT_TRUE(keyToWrappRes) << keyToWrappRes.Error().Message();
    auto& keyToWrapp = keyToWrappRes.Value();
    ASSERT_TRUE(keyToWrapp);

    // Key for wrapping
    auto wrappingKeyRes =
        cryptoProvider->GenerateSymmetricKey(keyAlgId, kAllowKeyExporting | kAllowKeyImporting);
    ASSERT_TRUE(wrappingKeyRes) << wrappingKeyRes.Error().Message();
    auto& wrappingKey = wrappingKeyRes.Value();
    ASSERT_TRUE(wrappingKey);

    symmKeyWrapper->SetKey(*wrappingKey, CryptoTransform::kEncrypt);

    symmKeyWrapper->CalculateWrappedKeySize(keyToWrapp->GetPayloadSize() *
                                            api::utils::AES_KEYWRAP_BLOCK_SIZE);

    auto outKey = symmKeyWrapper->WrapKeyMaterial(*keyToWrapp).Value();

    ASSERT_NE(outKey.size(), 0);

    CLOG_INFO("outKey->size() = %zu", outKey.size());

    ReadOnlyMemRegion inWrapKey(reinterpret_cast<const std::uint8_t*>(outKey.data()),
                                outKey.size());

    symmKeyWrapper->SetKey(*wrappingKey, CryptoTransform::kDecrypt);

    auto key = symmKeyWrapper->UnwrapKey(inWrapKey, targetAlgId, kAllowKeyImporting);

    ASSERT_TRUE(key) << key.Error().Message();

    ASSERT_TRUE(*key);
}

TEST(CrypSymmetricKeyWrapper, AsymKeyWrapUnwrap)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Data provider for encryption
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    //********************************
    // Create Key derivation context
    auto keyAlgId = cryptoProvider->ConvertToAlgId("AES-128");
    auto ctxAlgId = cryptoProvider->ConvertToAlgId("KEYWRAP/AES-128");
    std::uint64_t targetAlgId = cryptoProvider->ConvertToAlgId("RSASSA/PSS,RSA-2048");

    auto symmKeyWrapper = cryptoProvider->CreateSymmetricKeyWrapperCtx(ctxAlgId).Value();

    // Key to be wrapped
    auto keyToWrapRes = cryptoProvider->GenerateSymmetricKey(keyAlgId, kAllowExport);
    ASSERT_TRUE(keyToWrapRes) << keyToWrapRes.Error().Message();
    auto& keyToWrap = keyToWrapRes.Value();
    ASSERT_TRUE(keyToWrap);

    // Key for wrapping
    auto masterKey = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
    ASSERT_TRUE(masterKey);

    symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kEncrypt);

    std::size_t keyWrapSize = symmKeyWrapper->CalculateWrappedKeySize(
        keyToWrap->GetPayloadSize() * api::utils::AES_KEYWRAP_BLOCK_SIZE);

    CLOG_INFO("calculated aKeyWrapSize = %zu", keyWrapSize);

    auto outKey = symmKeyWrapper->WrapKeyMaterial(*keyToWrap).Value();

    ASSERT_NE(outKey.size(), 0);

    CLOG_INFO("outKey->size() = %zu", outKey.size());

    ReadOnlyMemRegion inWrapKey(reinterpret_cast<const std::uint8_t*>(outKey.data()),
                                outKey.size());

    symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kDecrypt);

    auto key = symmKeyWrapper->UnwrapKey(inWrapKey, targetAlgId, kAllowKeyImporting);
    ASSERT_TRUE(key) << key.Error().Message();

    ASSERT_TRUE(*key);
}

TEST(CrypSymmetricKeyWrapper, KeyWrapUnwrapWithDefaultKey)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Data provider for encryption
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    //********************************
    // Create Key derivation context
    auto keyAlgId = cryptoProvider->ConvertToAlgId("AES-128");
    auto ctxAlgId = cryptoProvider->ConvertToAlgId("KEYWRAP/AES-128");

    auto symmKeyWrapper = cryptoProvider->CreateSymmetricKeyWrapperCtx(ctxAlgId).Value();

    // Key to be wrapped
    auto keyToWrapRes = cryptoProvider->GenerateSymmetricKey(keyAlgId, kAllowExport);
    ASSERT_TRUE(keyToWrapRes) << keyToWrapRes.Error().Message();
    auto& keyToWrap = keyToWrapRes.Value();
    ASSERT_TRUE(keyToWrap);

    symmKeyWrapper->CalculateWrappedKeySize(keyToWrap->GetPayloadSize() *
                                            api::utils::AES_KEYWRAP_BLOCK_SIZE);

    auto masterKey = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
    ASSERT_TRUE(masterKey);

    symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kEncrypt);

    auto outKey = symmKeyWrapper->WrapKeyMaterial(*keyToWrap).Value();

    ASSERT_NE(outKey.size(), 0);

    CLOG_INFO("outKey->size = %zu", outKey.size());

    ReadOnlyMemRegion inWrapKey(reinterpret_cast<const std::uint8_t*>(outKey.data()),
                                outKey.size());

    symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kDecrypt);

    auto key = symmKeyWrapper->UnwrapKey(inWrapKey, keyAlgId, kAllowKeyImporting).Value();

    ASSERT_TRUE(key);
}

TEST(CrypSymmetricKeyWrapper, KeyWrapUnwrapWithTestVectors)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Data provider for encryption
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto storage = LoadKeyStorageProvider();

    // ====== Load Symmetric Key =====
    std::vector<std::uint8_t> expectedKeyWrapped = {
        0x1F, 0xA6, 0x8B, 0x0A, 0x81, 0x12, 0xB4, 0x47, 0xAE, 0xF3, 0x4B, 0xD8,
        0xFB, 0x5A, 0x7B, 0x82, 0x9D, 0x3E, 0x86, 0x23, 0x71, 0xD2, 0xCF, 0xE5,
    };

    CLOG_INFO("expectedKeyWrapped: %s", api::utils::bytes::toHex(expectedKeyWrapped).c_str());

    auto masterKey = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
    ASSERT_TRUE(masterKey);

    auto keyToWrap =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider,
                                                         *ksp,
                                                         "import_data/keywrap_aes_128.bin");
    ASSERT_TRUE(keyToWrap);

    //*************Wrap Key*******************//
    // Create Symmetric Wrap Context
    auto algId = cryptoProvider->ConvertToAlgId("KEYWRAP/AES-128");

    auto symmKeyWrapper = cryptoProvider->CreateSymmetricKeyWrapperCtx(algId).Value();

    std::size_t keyWrapSize = symmKeyWrapper->CalculateWrappedKeySize(
        keyToWrap.Value()->GetPayloadSize() * api::utils::AES_KEYWRAP_BLOCK_SIZE);
    CLOG_INFO("keyWrapSize = %zu", keyWrapSize);

    symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kEncrypt);

    auto outKey = symmKeyWrapper->WrapKeyMaterial(*keyToWrap.Value()).Value();

    CLOG_INFO("expected Cipher: %s", api::utils::bytes::toHex(expectedKeyWrapped).c_str());
    CLOG_INFO("cipher: %s", api::utils::bytes::toHex(outKey).c_str());

    bool status = api::utils::bytes::eq(outKey, expectedKeyWrapped);
    ASSERT_TRUE(status);

    ReadOnlyMemRegion inWrapKey(reinterpret_cast<const std::uint8_t*>(outKey.data()),
                                outKey.size());

    symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kDecrypt);

    auto key = symmKeyWrapper->UnwrapKey(inWrapKey, algId, kAllowKeyImporting).Value();
    ASSERT_TRUE(key);
}

TEST(CrypSymmetricKeyWrapper, KeyWrapUnwrapSeed)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Data provider for encryption
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto algId = cryptoProvider->ConvertToAlgId("KEYWRAP/AES-128");
    auto seedAlgId = cryptoProvider->ConvertToAlgId("AES-128");

    auto masterKey = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
    ASSERT_TRUE(masterKey);

    auto symmKeyWrapper = cryptoProvider->CreateSymmetricKeyWrapperCtx(algId).Value();

    symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kEncrypt);

    auto seedToWrapRes = cryptoProvider->GenerateSeed(seedAlgId, kAllowExport);
    ASSERT_TRUE(seedToWrapRes) << seedToWrapRes.Error().Message();
    auto& seedToWrap = seedToWrapRes.Value();
    ASSERT_TRUE(seedToWrap);

    //*************Wrap Seed*******************//

    std::size_t seedWrapSize = symmKeyWrapper->CalculateWrappedKeySize(
        seedToWrap->GetPayloadSize() * api::utils::AES_KEYWRAP_BLOCK_SIZE);
    CLOG_INFO("seedSize = %zu", seedWrapSize);

    auto outKey = symmKeyWrapper->WrapKeyMaterial(*seedToWrap).Value();
    ASSERT_NE(outKey.size(), 0);

    CLOG_INFO("cipher: %s", api::utils::bytes::toHex(outKey).c_str());

    ReadOnlyMemRegion inWrapKey(reinterpret_cast<const std::uint8_t*>(outKey.data()),
                                outKey.size());
    symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kDecrypt);

    auto seed = symmKeyWrapper->UnwrapSeed(inWrapKey, algId, kAllowKeyImporting).Value();
    ASSERT_TRUE(seed);
}

TEST(CrypSymmetricKeyWrapper, RSAKeyUnwrap)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    //********************************
    // Create Key derivation context
    auto keyAlgId = cryptoProvider->ConvertToAlgId("RSA-2048");
    auto ctxAlgId = cryptoProvider->ConvertToAlgId("KEYWRAP/AES-128");
    auto targetAlgId = cryptoProvider->ConvertToAlgId("RSASSA/PSS,RSA-2048");

    auto symmKeyWrapper = cryptoProvider->CreateSymmetricKeyWrapperCtx(ctxAlgId).Value();

    // Key to be wrapped
    auto keyToWrapRes = cryptoProvider->GeneratePrivateKey(keyAlgId, kAllowExport);
    ASSERT_TRUE(keyToWrapRes) << keyToWrapRes.Error().Message();
    auto& keyToWrap = keyToWrapRes.Value();

    // Key for wrapping
    auto masterKey = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
    ASSERT_TRUE(masterKey);

    symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kEncrypt);

    std::size_t keyWrapSize = symmKeyWrapper->CalculateWrappedKeySize(
        keyToWrap->GetPayloadSize() * api::utils::AES_KEYWRAP_BLOCK_SIZE);

    CLOG_INFO("calculated keyWrapSize = %zu", keyWrapSize);

    auto outKey = symmKeyWrapper->WrapKeyMaterial(*keyToWrap).Value();
    CLOG_INFO("outKey->size() = %zu", outKey.size());

    ReadOnlyMemRegion inWrapKey(reinterpret_cast<const std::uint8_t*>(outKey.data()),
                                outKey.size());

    symmKeyWrapper->SetKey(*masterKey.Value(), CryptoTransform::kDecrypt);

    auto key = symmKeyWrapper->UnwrapKey(inWrapKey, targetAlgId, kAllowKeyImporting).Value();
    ASSERT_TRUE(key);

    // We know this is a Private Key so downcast ad check if valid
    auto privateKey = cryp::PrivateKey::Uptrc{static_cast<const cryp::PrivateKey*>(key.release())};

    auto privateKeyCoid = privateKey->GetObjectId();
    CLOG_INFO("privateKeyCoid.mCOType = %d", (int)privateKeyCoid.mCOType);
    CLOG_INFO("privateKeyCoid.mCouid.mGeneratorUid = %lu:%lu",
              privateKeyCoid.mCouid.mGeneratorUid.mQwordMs,
              privateKeyCoid.mCouid.mGeneratorUid.mQwordLs);

    ASSERT_FALSE(privateKeyCoid.mCouid.IsNil());

    // Check if the Public key was added to Private Key
    auto publicKey = privateKey->GetPublicKey().Value();
    ASSERT_TRUE(publicKey);

    auto publicKeyCoid = publicKey->GetObjectId();
    CLOG_INFO("publicKeyCoid.mCOType = %d", (int)publicKeyCoid.mCOType);
    CLOG_INFO("publicKeyCoid.mCouid.mGeneratorUid = %lu:%lu",
              publicKeyCoid.mCouid.mGeneratorUid.mQwordMs,
              publicKeyCoid.mCouid.mGeneratorUid.mQwordLs);

    ASSERT_FALSE(publicKeyCoid.mCouid.IsNil());
}

} // namespace qt
} // namespace crypto
} // namespace ara
