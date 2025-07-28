#include "AlgIdFuncs.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "gtest/gtest.h"

using namespace ara::crypto::cryp;
using namespace ara::crypto;
using namespace api::utils;

// **<Configuration>**

// C1
const auto kInstanceSpecifier = api::utils::kWolfsslInstanceSpecifier;

// C2
#define KEYWRAP_AES_ALGID "KEYWRAP/AES-128"

// C3
const CryptoTransform kDecryptTransform = CryptoTransform::kDecrypt;

// C4
const CryptoTransform kEncryptTransform = CryptoTransform::kEncrypt;

// C5
const ReadOnlyMemRegion kEmpyMemRegion{};

// C6
const std::string kKeyDataFile19 = "import_data/txt/kek_aes_128_kAllowKeyExporting.txt";

// C7
const std::string kKeyDataFile20 = "import_data/txt/kek_aes_128_kAllowKeyImporting.txt";

// C8
const std::string kKeyDataFile21 = "import_data/txt/keywrap_aes_128_kAllowExport.txt";

// C9
const std::uint8_t kExpectedWrappedKey[] = {0x1F, 0xA6, 0x8B, 0x0A, 0x81, 0x12, 0xB4, 0x47,
                                            0xAE, 0xF3, 0x4B, 0xD8, 0xFB, 0x5A, 0x7B, 0x82,
                                            0x9D, 0x3E, 0x86, 0x23, 0x71, 0xD2, 0xCF, 0xE5};

// C10
const std::uint8_t kPlainText[] = {0x5c,
                                   0x33,
                                   0x7d,
                                   0xe5,
                                   0xca,
                                   0xf3,
                                   0x5d,
                                   0x18,
                                   0xed,
                                   0x90,
                                   0xb5,
                                   0xcd,
                                   0xdf,
                                   0xce,
                                   0x00,
                                   0x1c};

// C11
const std::uint8_t kExpectedCipherText[] = {0x02,
                                            0x50,
                                            0xd7,
                                            0x00,
                                            0x1f,
                                            0xa9,
                                            0x43,
                                            0xe7,
                                            0x18,
                                            0xca,
                                            0x0c,
                                            0xb7,
                                            0x72,
                                            0xec,
                                            0x88,
                                            0xc5};

// C12
const std::uint8_t kIv[] = {0xE7,
                            0xCC,
                            0x8D,
                            0x8C,
                            0xED,
                            0xE6,
                            0x2B,
                            0xE6,
                            0xE7,
                            0xCC,
                            0x8D,
                            0x8C,
                            0xED,
                            0xE6,
                            0x2B,
                            0xE6};

// C13
#define STREAM_CIPHER_ALGID "CTR/AES-128"

// C14
#define AES_ALGID "AES-128"

// C15
ara::core::InstanceSpecifier kInstanceSpecifierDummy("dummyCP");

namespace ara
{
namespace crypto
{
namespace qt
{
TEST(SymmetricKeyWrapper, QT_1)
{
    // [TS1]
    auto provider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto keyWrapAlgId = provider->ConvertToAlgId(KEYWRAP_AES_ALGID);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    // [TS2]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile19);
    ASSERT_TRUE(symmKey.HasValue());
    auto& key = symmKey.Value();

    // [TS3]
    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue());

    // [TS4]
    auto& keyWrapperCtx = keyWrapper.Value();
    auto keySize = keyWrapperCtx->CalculateWrappedKeySize(key->GetPayloadSize());
    ASSERT_NE(keySize, 0);
}

TEST(SymmetricKeyWrapper, QT_2)
{
    // [TS1]
    auto provider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(provider);

    // [TS2]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto exportSymmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile19);
    ASSERT_TRUE(exportSymmKey.HasValue());
    auto& exportKey = exportSymmKey.Value();

    // [TS3]
    auto keyWrapAlgId = provider->ConvertToAlgId(KEYWRAP_AES_ALGID);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue());

    auto& keyWrapperCtx = keyWrapper.Value();

    // [TS4]
    auto setKeyRes = keyWrapperCtx->SetKey(*exportKey, kDecryptTransform);
    ASSERT_TRUE(setKeyRes.CheckError(CryptoErrc::kUsageViolation));

    // [TS5]
    setKeyRes = keyWrapperCtx->SetKey(*exportKey, kEncryptTransform);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();
}

TEST(SymmetricKeyWrapper, QT_3)
{
    // TS1
    auto provider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(provider);

    // TS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto exportSymmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile19);
    ASSERT_TRUE(exportSymmKey.HasValue());
    auto& exportingKey = exportSymmKey.Value();

    // TS3
    auto importSymmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile20);
    ASSERT_TRUE(importSymmKey.HasValue());
    auto& importingKey = importSymmKey.Value();

    // TS4
    auto keyWrapAlgId = provider->ConvertToAlgId(KEYWRAP_AES_ALGID);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue());

    auto& keyWrapperCtx = keyWrapper.Value();

    // TS5
    auto wrapKeyResult = keyWrapperCtx->WrapKeyMaterial(*importingKey);
    ASSERT_TRUE(wrapKeyResult.CheckError(CryptoErrc::kUninitializedContext))
        << "Error : " << wrapKeyResult.Error().Message();

    // TS6
    auto setKeyRes = keyWrapperCtx->SetKey(*exportingKey, kEncryptTransform);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();
    ASSERT_TRUE(keyWrapperCtx->IsInitialized());

    // TS7
    wrapKeyResult = keyWrapperCtx->WrapKeyMaterial(*importingKey);
    ASSERT_FALSE(wrapKeyResult.HasValue()) << "Value : "
                                           << "";
    ASSERT_TRUE(wrapKeyResult.CheckError(CryptoErrc::kUsageViolation))
        << "Error : " << wrapKeyResult.Error().Message();

    // TS8
    auto wrappingKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile21);
    ASSERT_TRUE(wrappingKey.HasValue());
    auto& keyToWrap = wrappingKey.Value();

    // TS9
    wrapKeyResult = keyWrapperCtx->WrapKeyMaterial(*keyToWrap);
    ASSERT_TRUE(wrapKeyResult.HasValue()) << "Error : " << wrapKeyResult.Error().Message();

    ASSERT_TRUE(
        api::utils::bytes::eq(reinterpret_cast<const std::uint8_t*>(wrapKeyResult.Value().data()),
                              wrapKeyResult.Value().size(),
                              kExpectedWrappedKey,
                              sizeof(kExpectedWrappedKey)));

    // TS10
    auto extensionService = keyWrapperCtx->GetExtensionService();
    ASSERT_TRUE(extensionService);

    // TS11
    auto allowedUsage = extensionService->GetAllowedUsage();
    ASSERT_EQ(allowedUsage, kAllowKeyExporting);

    // TS12
    auto isKeyAvailabe = extensionService->IsKeyAvailable();
    ASSERT_TRUE(isKeyAvailabe);

    // TS13
    auto isKeyLengthSupported = extensionService->IsKeyBitLengthSupported(KeySizeFromAlgId(keyWrapAlgId)*8);
    ASSERT_TRUE(isKeyLengthSupported) << "MinKeyBitLength : " << extensionService->GetMinKeyBitLength() << "MaxKeyBitLength : " << extensionService->GetMaxKeyBitLength();

    // TS14
    auto reset = keyWrapperCtx->Reset();
    ASSERT_TRUE(reset.HasValue()) << "Error : " << reset.Error().Message();
    ASSERT_FALSE(keyWrapperCtx->IsInitialized());


}

TEST(SymmetricKeyWrapper, QT_4)
{
    // TS1
    auto provider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(provider);

    // TS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto importSymmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile20);
    ASSERT_TRUE(importSymmKey.HasValue());
    auto& importingKey = importSymmKey.Value();

    // TS3
    auto keyWrapAlgId = provider->ConvertToAlgId(KEYWRAP_AES_ALGID);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue());

    auto& keyWrapperCtx = keyWrapper.Value();

    // TS4
    auto setKeyRes = keyWrapperCtx->SetKey(*importingKey, kDecryptTransform);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();

    // TS5
    auto aesAlgId = provider->ConvertToAlgId(AES_ALGID);
    ASSERT_NE(aesAlgId, kAlgIdUndefined);

    ReadOnlyMemRegion wrappedKey(kExpectedWrappedKey, sizeof(kExpectedWrappedKey));

    auto unwrapKeyRes = keyWrapperCtx->UnwrapKey(wrappedKey, aesAlgId, kAllowDataEncryption);
    ASSERT_TRUE(unwrapKeyRes.HasValue()) << "Error : " << unwrapKeyRes.Error().Message();

    // TS6
    auto ctrAlgId = provider->ConvertToAlgId(STREAM_CIPHER_ALGID);
    ASSERT_NE(ctrAlgId, kAlgIdUndefined);

    auto streamCipher = provider->CreateStreamCipherCtx(ctrAlgId);
    ASSERT_TRUE(streamCipher.HasValue());

    auto& cipherCtx = *streamCipher.Value();

    // TS7
    auto symmKey = static_cast<const cryp::SymmetricKey*>(unwrapKeyRes.Value().get());

    auto isInit = cipherCtx.SetKey(*symmKey);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    // TS8
    ReadOnlyMemRegion iv(kIv, sizeof(kIv));
    auto isStarted = cipherCtx.Start(iv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    // TS9
    ReadOnlyMemRegion plainText(kPlainText, sizeof(kPlainText));
    auto encryptedMessage = cipherCtx.FinishBytes(plainText);
    ASSERT_TRUE(encryptedMessage.HasValue()) << "Error : " << encryptedMessage.Error().Message();

    // TS10
    ASSERT_TRUE(api::utils::bytes::eq(
        reinterpret_cast<const std::uint8_t*>(encryptedMessage.Value().data()),
        encryptedMessage.Value().size(),
        kExpectedCipherText,
        sizeof(kExpectedCipherText)));
}

TEST(SymmetricKeyWrapper, QT_5)
{
    // TS1
    auto provider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(provider);

    // TS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto exportSymmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile19);
    ASSERT_TRUE(exportSymmKey.HasValue());
    auto& exportingKey = exportSymmKey.Value();

    // TS3
    auto importSymmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile20);
    ASSERT_TRUE(importSymmKey.HasValue());
    auto& importingKey = importSymmKey.Value();

    // TS4
    auto keyWrapAlgId = provider->ConvertToAlgId(KEYWRAP_AES_ALGID);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue());

    auto& keyWrapperCtx = keyWrapper.Value();

    // TS5
    auto unwrapKeyRes = keyWrapperCtx->UnwrapKey(kEmpyMemRegion, keyWrapAlgId, kAllowKeyImporting);
    ASSERT_TRUE(unwrapKeyRes.CheckError(CryptoErrc::kUninitializedContext));

    // TS6
    auto setKeyRes = keyWrapperCtx->SetKey(*exportingKey, kEncryptTransform);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();
    ASSERT_TRUE(keyWrapperCtx->IsInitialized());

    // TS7
    unwrapKeyRes = keyWrapperCtx->UnwrapKey(kEmpyMemRegion, keyWrapAlgId, kAllowKeyImporting);
    ASSERT_TRUE(unwrapKeyRes.CheckError(CryptoErrc::kUsageViolation));

    // TS8
    setKeyRes = keyWrapperCtx->SetKey(*importingKey, kDecryptTransform);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();

    // TS9
    unwrapKeyRes = keyWrapperCtx->UnwrapKey(kEmpyMemRegion, keyWrapAlgId, kAllowKeyImporting);
    ASSERT_TRUE(unwrapKeyRes.CheckError(CryptoErrc::kInvalidInputSize));
}

TEST(SymmetricKeyWrapper, QT_6)
{
    // TS1
    auto provider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(provider);

    // TS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto exportSymmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile19);
    ASSERT_TRUE(exportSymmKey.HasValue());
    auto& exportingKey = exportSymmKey.Value();

    // TS3
    auto importSymmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile20);
    ASSERT_TRUE(importSymmKey.HasValue());
    auto& importingKey = importSymmKey.Value();

    // TS4
    auto keyWrapAlgId = provider->ConvertToAlgId(KEYWRAP_AES_ALGID);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue());

    auto& keyWrapperCtx = keyWrapper.Value();

    // TS5
    auto setKeyRes = keyWrapperCtx->SetKey(*exportingKey, kEncryptTransform);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();
    ASSERT_TRUE(keyWrapperCtx->IsInitialized());

    // TS6
    auto aesAlgId = provider->ConvertToAlgId(AES_ALGID);
    ASSERT_NE(aesAlgId, kAlgIdUndefined);

    auto seedToWrapRes = provider->GenerateSeed(aesAlgId, kAllowExport);
    ASSERT_TRUE(seedToWrapRes) << seedToWrapRes.Error().Message();
    auto& seedToWrap = seedToWrapRes.Value();
    ASSERT_TRUE(seedToWrap);

    // TS7
    auto wrapSeedRes = keyWrapperCtx->WrapKeyMaterial(*seedToWrap);
    ASSERT_TRUE(wrapSeedRes.HasValue())
        << "Error : " << wrapSeedRes.Error().Message()
        << "Ctx Usage : " << keyWrapperCtx->GetExtensionService()->GetAllowedUsage();

    // TS8
    setKeyRes = keyWrapperCtx->SetKey(*importingKey, kDecryptTransform);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();

    // TS9
    ReadOnlyMemRegion wrappedSeed(reinterpret_cast<const std::uint8_t*>(wrapSeedRes.Value().data()),
                                  wrapSeedRes.Value().size());

    auto unwrapSeedRes = keyWrapperCtx->UnwrapSeed(wrappedSeed, keyWrapAlgId, kAllowKeyImporting);
    ASSERT_TRUE(unwrapSeedRes.HasValue()) << "Error : " << unwrapSeedRes.Error().Message();
}

TEST(SymmetricKeyWrapper, QT_7)
{
    // TS1
    auto provider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(provider);

    // TS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto exportSymmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile19);
    ASSERT_TRUE(exportSymmKey.HasValue());
    auto& exportingKey = exportSymmKey.Value();

    // TS3
    auto importSymmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile20);
    ASSERT_TRUE(importSymmKey.HasValue());
    auto& importingKey = importSymmKey.Value();

    // TS4
    auto keyWrapAlgId = provider->ConvertToAlgId(KEYWRAP_AES_ALGID);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue());

    auto& keyWrapperCtx = keyWrapper.Value();

    // TS5
    auto unwrapSeedRes =
        keyWrapperCtx->UnwrapSeed(kEmpyMemRegion, keyWrapAlgId, kAllowKeyImporting);
    ASSERT_TRUE(unwrapSeedRes.CheckError(CryptoErrc::kUninitializedContext));

    // TS6
    auto setKeyRes = keyWrapperCtx->SetKey(*exportingKey, kEncryptTransform);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();
    ASSERT_TRUE(keyWrapperCtx->IsInitialized());

    // TS7
    unwrapSeedRes =
        keyWrapperCtx->UnwrapSeed(kExpectedCipherText, keyWrapAlgId, kAllowKeyImporting);
    ASSERT_FALSE(unwrapSeedRes.HasValue());
    ASSERT_TRUE(unwrapSeedRes.CheckError(CryptoErrc::kUsageViolation))
        << "Ctx Usage : " << keyWrapperCtx->GetExtensionService()->GetAllowedUsage();

    // TS8
    setKeyRes = keyWrapperCtx->SetKey(*importingKey, kDecryptTransform);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();

    // TS9
    unwrapSeedRes = keyWrapperCtx->UnwrapSeed(kEmpyMemRegion, keyWrapAlgId, kAllowKeyImporting);
    ASSERT_TRUE(unwrapSeedRes.CheckError(CryptoErrc::kInvalidInputSize));
}

TEST(SymmetricKeyWrapper, QT_8)
{
    //[TS1]
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    //[TS2]
    auto keyWrapAlgId = cryptoProvider->ConvertToAlgId(KEYWRAP_AES_ALGID);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    auto keyWrapper = cryptoProvider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue()) << keyWrapper.Error().Message();

    auto wrap = std::move(keyWrapper).Value();
    ASSERT_TRUE(wrap) << "[TS2] Invalid KeyWrap";

    // [TS3]
    auto dummyProvider = LoadCryptoProvider(kInstanceSpecifierDummy);
    ASSERT_TRUE(dummyProvider);

    // [TS4]
    auto generateRes =
        dummyProvider->GenerateSymmetricKey(cryptoProvider->ConvertToAlgId(AES_ALGID),
                                            kAllowKeyExporting);
    ASSERT_TRUE(generateRes.HasValue())
        << "[TS1] GenerateSymmKey failed: " << generateRes.Error().Message();

    auto& symmKey = generateRes.Value();
    ASSERT_TRUE(symmKey);

    // [TS5]
    auto setKeyRes = wrap->SetKey(*symmKey, kEncryptTransform);
    ASSERT_FALSE(setKeyRes.HasValue());
    ASSERT_TRUE(setKeyRes.CheckError(ara::crypto::CryptoErrc::kIncompatibleObject));

    // [TS6]
    generateRes = dummyProvider->GenerateSymmetricKey(cryptoProvider->ConvertToAlgId(AES_ALGID),
                                                      kAllowKeyImporting);
    ASSERT_TRUE(generateRes.HasValue())
        << "[TS1] GenerateSymmKey failed: " << generateRes.Error().Message();

    auto& symmKeyDec = generateRes.Value();
    ASSERT_TRUE(symmKeyDec);

    // [TS7]
    setKeyRes = wrap->SetKey(*symmKeyDec, kDecryptTransform);
    ASSERT_FALSE(setKeyRes.HasValue());
    ASSERT_TRUE(setKeyRes.CheckError(ara::crypto::CryptoErrc::kIncompatibleObject));
}

} // namespace qt
} // namespace crypto
} // namespace ara
