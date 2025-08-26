/// @copyright 2022 DENSO CORPORATION. All rights reserved.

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
const auto kKeywrapAesAlgid = "KEYWRAP/AES-128";

// C3
const CryptoTransform kDecryptTransform = CryptoTransform::kDecrypt;

// C4
const CryptoTransform kEncryptTransform = CryptoTransform::kEncrypt;

// C6
const std::string kKeyDataFile19 = "import_data/txt/kek_aes_128_kAllowKeyExporting.txt";

// C7
const std::string kKeyDataFile20 = "import_data/txt/kek_aes_128_kAllowKeyImporting.txt";

// C8
const std::string kKeyDataFile21 = "import_data/txt/keywrap_aes_128_kAllowExport.txt";

// C9
const auto kExpectedWrappedKey = bytes::fromHex("1FA68B0A8112B447AEF34BD8FB5A7B829D3E862371D2CFE5");

// C10
const auto kPlainText = bytes::fromHex("5c337de5caf35d18ed90b5cddfce001c");

// C11
const auto kExpectedCipherText = bytes::fromHex("0250d7001fa943e718ca0cb772ec88c5");

// C12
const auto kIv = bytes::fromHex("E7CC8D8CEDE62BE6E7CC8D8CEDE62BE6");

// C13
const auto kStreamCipherAlgid = "CTR/AES-128";

// C14
const auto kAesAlgid = "AES-128";

// C15
const ara::core::InstanceSpecifier kInstanceSpecifierDummy{kDummyCPInstanceSpecifier};

// C16
const auto kC16 = "import_data/txt/keywrap_invalid_size.txt";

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

    auto keyWrapAlgId = provider->ConvertToAlgId(kKeywrapAesAlgid);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    // [TS2]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile19);
    ASSERT_TRUE(symmKey.HasValue());
    const auto& key = symmKey.Value();

    // [TS3]
    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue());

    // [TS4]
    const auto& keyWrapperCtx = keyWrapper.Value();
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
    const auto& exportKey = exportSymmKey.Value();

    // [TS3]
    auto keyWrapAlgId = provider->ConvertToAlgId(kKeywrapAesAlgid);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue());

    const auto& keyWrapperCtx = keyWrapper.Value();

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
    const auto& exportingKey = exportSymmKey.Value();

    // TS3
    auto importSymmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile20);
    ASSERT_TRUE(importSymmKey.HasValue());
    const auto& importingKey = importSymmKey.Value();

    // TS4
    auto keyWithInvalidSize =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC16);
    ASSERT_TRUE(keyWithInvalidSize.HasValue());

    // TS5
    auto keyWrapAlgId = provider->ConvertToAlgId(kKeywrapAesAlgid);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue());

    const auto& keyWrapperCtx = keyWrapper.Value();

    // TS6
    auto wrapKeyResult = keyWrapperCtx->WrapKeyMaterial(*importingKey);
    ASSERT_FALSE(wrapKeyResult.HasValue());
    ASSERT_TRUE(wrapKeyResult.CheckError(CryptoErrc::kUninitializedContext))
        << "Error : " << wrapKeyResult.Error().Message();

    // TS7
    auto setKeyRes = keyWrapperCtx->SetKey(*exportingKey, kEncryptTransform);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();
    ASSERT_TRUE(keyWrapperCtx->IsInitialized());

    // TS8
    wrapKeyResult = keyWrapperCtx->WrapKeyMaterial(*importingKey);
    ASSERT_FALSE(wrapKeyResult.HasValue());
    ASSERT_TRUE(wrapKeyResult.CheckError(CryptoErrc::kUsageViolation))
        << "Error : " << wrapKeyResult.Error().Message();

    // TS9
    wrapKeyResult = keyWrapperCtx->WrapKeyMaterial(*keyWithInvalidSize.Value());
    ASSERT_FALSE(wrapKeyResult.HasValue());
    ASSERT_TRUE(wrapKeyResult.CheckError(CryptoErrc::kInvalidInputSize))
        << "Error : " << wrapKeyResult.Error().Message();

    // TS10
    auto wrappingKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile21);
    ASSERT_TRUE(wrappingKey.HasValue());
    const auto& keyToWrap = wrappingKey.Value();

    // TS11
    wrapKeyResult = keyWrapperCtx->WrapKeyMaterial(*keyToWrap);
    ASSERT_TRUE(wrapKeyResult.HasValue()) << "Error : " << wrapKeyResult.Error().Message();

    ASSERT_TRUE(bytes::eq(*wrapKeyResult, kExpectedWrappedKey))
        << "expected = " << bytes::toHex(kExpectedWrappedKey) << "\n"
        << "have     = " << bytes::toHex(*wrapKeyResult);

    // TS12
    auto extensionService = keyWrapperCtx->GetExtensionService();
    ASSERT_TRUE(extensionService);

    // TS13
    auto allowedUsage = extensionService->GetAllowedUsage();
    ASSERT_EQ(allowedUsage, kAllowKeyExporting);

    // TS14
    auto isKeyAvailabe = extensionService->IsKeyAvailable();
    ASSERT_TRUE(isKeyAvailabe);

    // TS15
    auto isKeyLengthSupported =
        extensionService->IsKeyBitLengthSupported(KeySizeFromAlgId(keyWrapAlgId) * 8);
    ASSERT_TRUE(isKeyLengthSupported)
        << "MinKeyBitLength : " << extensionService->GetMinKeyBitLength()
        << "MaxKeyBitLength : " << extensionService->GetMaxKeyBitLength();

    // TS16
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
    const auto& importingKey = importSymmKey.Value();

    // TS3
    auto keyWrapAlgId = provider->ConvertToAlgId(kKeywrapAesAlgid);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue());

    const auto& keyWrapperCtx = keyWrapper.Value();

    // TS4
    auto setKeyRes = keyWrapperCtx->SetKey(*importingKey, kDecryptTransform);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();

    // TS5
    auto aesAlgId = provider->ConvertToAlgId(kAesAlgid);
    ASSERT_NE(aesAlgId, kAlgIdUndefined);

    auto unwrapKeyRes =
        keyWrapperCtx->UnwrapKey(kExpectedWrappedKey, aesAlgId, kAllowDataEncryption);
    ASSERT_TRUE(unwrapKeyRes.HasValue()) << "Error : " << unwrapKeyRes.Error().Message();

    // TS6
    auto ctrAlgId = provider->ConvertToAlgId(kStreamCipherAlgid);
    ASSERT_NE(ctrAlgId, kAlgIdUndefined);

    auto streamCipher = provider->CreateStreamCipherCtx(ctrAlgId);
    ASSERT_TRUE(streamCipher.HasValue());

    auto& cipherCtx = *streamCipher.Value();

    // TS7
    const auto* symmKey = dynamic_cast<const cryp::SymmetricKey*>(unwrapKeyRes.Value().get());

    auto isInit = cipherCtx.SetKey(*symmKey);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    // TS8
    auto isStarted = cipherCtx.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    // TS9
    auto encryptedMessage = cipherCtx.FinishBytes(kPlainText);
    ASSERT_TRUE(encryptedMessage.HasValue()) << "Error : " << encryptedMessage.Error().Message();

    // TS10
    ASSERT_TRUE(bytes::eq(*encryptedMessage, kExpectedCipherText))
        << "expected = " << bytes::toHex(kExpectedCipherText) << "\n"
        << "have     = " << bytes::toHex(*encryptedMessage);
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
    const auto& exportingKey = exportSymmKey.Value();

    // TS3
    auto importSymmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile20);
    ASSERT_TRUE(importSymmKey.HasValue());
    const auto& importingKey = importSymmKey.Value();

    // TS4
    auto keyWrapAlgId = provider->ConvertToAlgId(kKeywrapAesAlgid);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue());

    const auto& keyWrapperCtx = keyWrapper.Value();

    // TS5
    auto unwrapKeyRes = keyWrapperCtx->UnwrapKey({}, keyWrapAlgId, kAllowKeyImporting);
    ASSERT_TRUE(unwrapKeyRes.CheckError(CryptoErrc::kUninitializedContext));

    // TS6
    auto setKeyRes = keyWrapperCtx->SetKey(*exportingKey, kEncryptTransform);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();
    ASSERT_TRUE(keyWrapperCtx->IsInitialized());

    // TS7
    unwrapKeyRes = keyWrapperCtx->UnwrapKey({}, keyWrapAlgId, kAllowKeyImporting);
    ASSERT_TRUE(unwrapKeyRes.CheckError(CryptoErrc::kUsageViolation));

    // TS8
    setKeyRes = keyWrapperCtx->SetKey(*importingKey, kDecryptTransform);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();

    // TS9
    unwrapKeyRes = keyWrapperCtx->UnwrapKey({}, keyWrapAlgId, kAllowKeyImporting);
    ASSERT_TRUE(unwrapKeyRes.CheckError(CryptoErrc::kInvalidInputSize));

    // TS10
    const std::array<uint8_t, 42> wrappedDataWithInvalidSize{};
    unwrapKeyRes =
        keyWrapperCtx->UnwrapKey(wrappedDataWithInvalidSize, keyWrapAlgId, kAllowKeyImporting);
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
    const auto& exportingKey = exportSymmKey.Value();

    // TS3
    auto importSymmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile20);
    ASSERT_TRUE(importSymmKey.HasValue());
    const auto& importingKey = importSymmKey.Value();

    // TS4
    auto keyWrapAlgId = provider->ConvertToAlgId(kKeywrapAesAlgid);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue());

    const auto& keyWrapperCtx = keyWrapper.Value();

    // TS5
    auto setKeyRes = keyWrapperCtx->SetKey(*exportingKey, kEncryptTransform);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();
    ASSERT_TRUE(keyWrapperCtx->IsInitialized());

    // TS6
    auto aesAlgId = provider->ConvertToAlgId(kAesAlgid);
    ASSERT_NE(aesAlgId, kAlgIdUndefined);

    auto seedToWrapRes = provider->GenerateSeed(aesAlgId, kAllowExport);
    ASSERT_TRUE(seedToWrapRes) << seedToWrapRes.Error().Message();
    const auto& seedToWrap = seedToWrapRes.Value();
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
    const auto& exportingKey = exportSymmKey.Value();

    // TS3
    auto importSymmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile20);
    ASSERT_TRUE(importSymmKey.HasValue());
    const auto& importingKey = importSymmKey.Value();

    // TS4
    auto keyWrapAlgId = provider->ConvertToAlgId(kKeywrapAesAlgid);
    ASSERT_NE(keyWrapAlgId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(keyWrapAlgId);
    ASSERT_TRUE(keyWrapper.HasValue());

    const auto& keyWrapperCtx = keyWrapper.Value();

    // TS5
    auto unwrapSeedRes = keyWrapperCtx->UnwrapSeed({}, keyWrapAlgId, kAllowKeyImporting);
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
    unwrapSeedRes = keyWrapperCtx->UnwrapSeed({}, keyWrapAlgId, kAllowKeyImporting);
    ASSERT_TRUE(unwrapSeedRes.CheckError(CryptoErrc::kInvalidInputSize));

    // TS10
    const std::array<uint8_t, 42> wrappedDataWithInvalidSize{};
    unwrapSeedRes =
        keyWrapperCtx->UnwrapSeed(wrappedDataWithInvalidSize, keyWrapAlgId, kAllowKeyImporting);
    ASSERT_TRUE(unwrapSeedRes.CheckError(CryptoErrc::kInvalidInputSize));
}

TEST(SymmetricKeyWrapper, QT_8)
{
    //[TS1]
    auto cryptoProvider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    //[TS2]
    auto keyWrapAlgId = cryptoProvider->ConvertToAlgId(kKeywrapAesAlgid);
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
        dummyProvider->GenerateSymmetricKey(cryptoProvider->ConvertToAlgId(kAesAlgid),
                                            kAllowKeyExporting);
    ASSERT_TRUE(generateRes.HasValue())
        << "[TS1] GenerateSymmKey failed: " << generateRes.Error().Message();

    const auto& symmKey = generateRes.Value();
    ASSERT_TRUE(symmKey);

    // [TS5]
    auto setKeyRes = wrap->SetKey(*symmKey, kEncryptTransform);
    ASSERT_FALSE(setKeyRes.HasValue());
    ASSERT_TRUE(setKeyRes.CheckError(ara::crypto::CryptoErrc::kIncompatibleObject));

    // [TS6]
    generateRes = dummyProvider->GenerateSymmetricKey(cryptoProvider->ConvertToAlgId(kAesAlgid),
                                                      kAllowKeyImporting);
    ASSERT_TRUE(generateRes.HasValue())
        << "[TS1] GenerateSymmKey failed: " << generateRes.Error().Message();

    const auto& symmKeyDec = generateRes.Value();
    ASSERT_TRUE(symmKeyDec);

    // [TS7]
    setKeyRes = wrap->SetKey(*symmKeyDec, kDecryptTransform);
    ASSERT_FALSE(setKeyRes.HasValue());
    ASSERT_TRUE(setKeyRes.CheckError(ara::crypto::CryptoErrc::kIncompatibleObject));
}

} // namespace qt
} // namespace crypto
} // namespace ara
