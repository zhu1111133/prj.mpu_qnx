/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "QT_Utils.hpp"
#include "SymmetricBlockCipherCtxImpl.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/crypto_provider.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

// **<Configuration>**

// C1
#define ALGID_AES "ECB/AES-128/PKCS7"
// C2
#define ALGID_RSA "RSASSA/PSS,RSA-2048"
// C3
const std::string kKeyDataFile15 = "import_data/txt/ecb_aes_128.txt";
// C4
const std::string kKeyDataFile16 = "import_data/txt/ecb_aes_128_invalidUsage.txt";
// C5
const std::vector<std::uint8_t> kPlainText14{
    api::utils::bytes::fromHex("6bc1bee22e409f96e93d7e117393")};
// C6
const std::vector<std::uint8_t> kExpectedCipherText14{
    api::utils::bytes::fromHex("8632bd6d896273030a54b95f94ec7f80")};
// C7
const std::vector<std::uint8_t> kPlainText16{
    api::utils::bytes::fromHex("6bc1bee22e409f96e93d7e117393172a")};
// C8
const std::vector<std::uint8_t> kExpectedCipherText16{
    api::utils::bytes::fromHex("3ad77bb40d7a3660a89ecaf32466ef97")};
// C9
const std::vector<std::uint8_t> kPlainText48{
    api::utils::bytes::fromHex("6bc1bee22e409f96e93d7e117393172aaffb8632bd6d896273030a54b95f94ec7f8"
                               "01ce64b3bbcfa3958fb743fb3d116")};
// C10
const std::vector<std::uint8_t> kExpectedCipherText48{
    api::utils::bytes::fromHex("3ad77bb40d7a3660a89ecaf32466ef97ac2e0411e44aa333f1f191049f57c0a865d"
                               "458b2657be599a5a2f774ec184446")};
// C11
const char* kAesId{"AES-128"};

// C12
ara::core::InstanceSpecifier kInstanceSpecifierDummy{api::utils::kDummyCPInstanceSpecifier};

namespace ara
{
namespace crypto
{
namespace qt
{
TEST(SymmetricBlockCipher, QT_1)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    auto algIdRsa = provider->ConvertToAlgId(ALGID_RSA);
    ASSERT_NE(algIdRsa, kAlgIdUndefined);

    // Step 1
    auto blockCipherNok = provider->CreateSymmetricBlockCipherCtx(algIdRsa);
    ASSERT_FALSE(blockCipherNok.HasValue());
    ASSERT_TRUE(blockCipherNok.CheckError(CryptoErrc::kInvalidArgument));

    // Step 2
    auto blockCipher = provider->CreateSymmetricBlockCipherCtx(algIdAes);
    ASSERT_TRUE(blockCipher.HasValue()) << "Error : " << blockCipher.Error().Message();
    auto& blockCipherCtx = blockCipher.Value();

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile15);
    ASSERT_TRUE(symmKey);
    ASSERT_TRUE(symmKey.HasValue());

    // Step 4
    auto symmKeyInvalid =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile16);
    ASSERT_TRUE(symmKeyInvalid);
    ASSERT_TRUE(symmKeyInvalid.HasValue());

    // Step 5
    auto setKeyResult = blockCipherCtx->SetKey(*symmKeyInvalid.Value(), CryptoTransform::kEncrypt);
    ASSERT_FALSE(setKeyResult.HasValue());
    ASSERT_TRUE(setKeyResult.CheckError(CryptoErrorDomain::Errc::kUsageViolation));

    // Step 6
    setKeyResult = blockCipherCtx->SetKey(*symmKey.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();
}

TEST(SymmetricBlockCipher, QT_2)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 1
    auto blockCipher = provider->CreateSymmetricBlockCipherCtx(algIdAes);
    ASSERT_TRUE(blockCipher.HasValue()) << "Error : " << blockCipher.Error().Message();
    auto& blockCipherCtx = blockCipher.Value();

    // Step 2
    auto getTransformationResult = blockCipherCtx->GetTransformation();
    ASSERT_FALSE(getTransformationResult.HasValue());
    ASSERT_TRUE(getTransformationResult.CheckError(CryptoErrc::kUninitializedContext));

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile15);
    ASSERT_TRUE(symmKey);
    ASSERT_TRUE(symmKey.HasValue());

    // Step 4
    auto setKeyResult = blockCipherCtx->SetKey(*symmKey.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 5
    getTransformationResult = blockCipherCtx->GetTransformation();
    auto transformation = getTransformationResult.Value();
    ASSERT_EQ(CryptoTransform::kDecrypt, transformation);

    // Step 6
    setKeyResult = blockCipherCtx->SetKey(*symmKey.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue());

    // Step 7
    getTransformationResult = blockCipherCtx->GetTransformation();
    transformation = getTransformationResult.Value();
    ASSERT_EQ(CryptoTransform::kEncrypt, transformation);
}

TEST(SymmetricBlockCipher, QT_3)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 1
    auto blockCipher = provider->CreateSymmetricBlockCipherCtx(algIdAes);
    ASSERT_TRUE(blockCipher.HasValue()) << "Error : " << blockCipher.Error().Message();
    auto& blockCipherCtx = blockCipher.Value();

    // Step 2
    auto cryptoService = blockCipherCtx->GetCryptoService();
    EXPECT_NE(nullptr, cryptoService);
}

TEST(SymmetricBlockCipher, QT_4)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 1
    auto blockCipher = provider->CreateSymmetricBlockCipherCtx(algIdAes);
    ASSERT_TRUE(blockCipher.HasValue()) << "Error : " << blockCipher.Error().Message();
    auto& blockCipherCtx = blockCipher.Value();

    // Step 2
    ReadOnlyMemRegion textMemRegion14(kPlainText14.data(), kPlainText14.size());
    auto processBlockResult = blockCipherCtx->ProcessBlock(textMemRegion14);
    ASSERT_FALSE(processBlockResult.HasValue());
    ASSERT_TRUE(processBlockResult.CheckError(CryptoErrc::kUninitializedContext));

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile15);
    ASSERT_TRUE(symmKey);
    ASSERT_TRUE(symmKey.HasValue());

    // Step 4
    auto setKeyResult = blockCipherCtx->SetKey(*symmKey.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue());

    // Step 5
    ReadOnlyMemRegion txtMemRegion14(kPlainText14.data(), kPlainText14.size());
    processBlockResult = blockCipherCtx->ProcessBlock(txtMemRegion14, true);
    ASSERT_FALSE(processBlockResult.HasValue());
    ASSERT_TRUE(processBlockResult.CheckError(CryptoErrc::kInvalidInputSize));

    // Step 6
    ReadOnlyMemRegion textMemRegion48(kPlainText48.data(), kPlainText48.size());
    processBlockResult = blockCipherCtx->ProcessBlock(textMemRegion48, false);
    ASSERT_FALSE(processBlockResult.HasValue());
    ASSERT_TRUE(processBlockResult.CheckError(CryptoErrc::kInvalidInputSize));

    // Step 7
    ReadOnlyMemRegion textMemRegion16(kPlainText16.data(), kPlainText16.size());
    ReadOnlyMemRegion expectedCipherText16(kExpectedCipherText16.data(),
                                           kExpectedCipherText16.size());
    processBlockResult = blockCipherCtx->ProcessBlock(textMemRegion16, true);
    ASSERT_TRUE(processBlockResult.HasValue());
    ASSERT_TRUE(api::utils::bytes::eq(
        reinterpret_cast<const std::uint8_t*>(processBlockResult.Value().data()),
        processBlockResult.Value().size(),
        kExpectedCipherText16.data(),
        kExpectedCipherText16.size()));

    // Step 8
    processBlockResult = blockCipherCtx->ProcessBlock(txtMemRegion14);
    ASSERT_TRUE(processBlockResult.HasValue());
    ASSERT_TRUE(api::utils::bytes::eq(
        reinterpret_cast<const std::uint8_t*>(processBlockResult.Value().data()),
        processBlockResult.Value().size(),
        kExpectedCipherText14.data(),
        kExpectedCipherText14.size()));

    // Step 9
    setKeyResult = blockCipherCtx->SetKey(*symmKey.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyResult.HasValue());

    // Step 10
    processBlockResult = blockCipherCtx->ProcessBlock(expectedCipherText16, true);
    ASSERT_TRUE(processBlockResult.HasValue());
    ASSERT_TRUE(api::utils::bytes::eq(
        reinterpret_cast<const std::uint8_t*>(processBlockResult.Value().data()),
        processBlockResult.Value().size(),
        kPlainText16.data(),
        kPlainText16.size()));
}

TEST(SymmetricBlockCipher, QT_5)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 1
    auto blockCipher = provider->CreateSymmetricBlockCipherCtx(algIdAes);
    ASSERT_TRUE(blockCipher.HasValue()) << "Error : " << blockCipher.Error().Message();
    auto& blockCipherCtx = blockCipher.Value();

    // Step 2
    ReadOnlyMemRegion textMemRegion14(kPlainText14.data(), kPlainText14.size());
    auto processBlocksResult = blockCipherCtx->ProcessBlocks(textMemRegion14);
    ASSERT_FALSE(processBlocksResult.HasValue());
    ASSERT_TRUE(processBlocksResult.CheckError(CryptoErrc::kUninitializedContext));

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile15);
    ASSERT_TRUE(symmKey);
    ASSERT_TRUE(symmKey.HasValue());

    // Step 4
    auto setKeyResult = blockCipherCtx->SetKey(*symmKey.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue());

    // Step 5
    processBlocksResult = blockCipherCtx->ProcessBlocks(textMemRegion14);
    ASSERT_FALSE(processBlocksResult.HasValue());
    ASSERT_TRUE(processBlocksResult.CheckError(CryptoErrc::kInvalidInputSize));

    // Step 6
    ReadOnlyMemRegion textMemRegion48(kPlainText48.data(), kPlainText48.size());
    processBlocksResult = blockCipherCtx->ProcessBlocks(textMemRegion48);
    ASSERT_TRUE(processBlocksResult.HasValue());
    ASSERT_TRUE(api::utils::bytes::eq(
        reinterpret_cast<const std::uint8_t*>(processBlocksResult.Value().data()),
        processBlocksResult.Value().size(),
        kExpectedCipherText48.data(),
        kExpectedCipherText48.size()));

    // Step 7
    setKeyResult = blockCipherCtx->SetKey(*symmKey.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyResult.HasValue());

    // Step 8
    ReadOnlyMemRegion expectedCipherText48(kExpectedCipherText48.data(),
                                           kExpectedCipherText48.size());
    processBlocksResult = blockCipherCtx->ProcessBlocks(expectedCipherText48);
    ASSERT_TRUE(processBlocksResult.HasValue());
    ASSERT_TRUE(api::utils::bytes::eq(
        reinterpret_cast<const std::uint8_t*>(processBlocksResult.Value().data()),
        processBlocksResult.Value().size(),
        kPlainText48.data(),
        kPlainText48.size()));
}

TEST(SymmetricBlockCipher, QT_6)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    auto aesKeyId = provider->ConvertToAlgId(kAesId);
    ASSERT_NE(aesKeyId, kAlgIdUndefined);

    auto blockCipher = provider->CreateSymmetricBlockCipherCtx(algIdAes);
    ASSERT_TRUE(blockCipher.HasValue()) << "Error : " << blockCipher.Error().Message();
    auto& blockCipherCtx = blockCipher.Value();

    // Step 2
    auto dummyProvider = LoadCryptoProvider(kInstanceSpecifierDummy);
    ASSERT_TRUE(dummyProvider);

    // Step 3
    auto dummySymmKey = dummyProvider->GenerateSymmetricKey(aesKeyId, kAllowDataEncryption);
    ASSERT_TRUE(dummySymmKey.HasValue());

    // Step 4
    auto& dummyKeyValue = dummySymmKey.Value();
    auto resSetDummyKey = blockCipherCtx->SetKey(*dummyKeyValue);
    ASSERT_FALSE(resSetDummyKey.HasValue());
    ASSERT_TRUE(resSetDummyKey.CheckError(CryptoErrc::kIncompatibleObject))
        << resSetDummyKey.Error().Message();
}

} // namespace qt
} // namespace crypto
} // namespace ara
