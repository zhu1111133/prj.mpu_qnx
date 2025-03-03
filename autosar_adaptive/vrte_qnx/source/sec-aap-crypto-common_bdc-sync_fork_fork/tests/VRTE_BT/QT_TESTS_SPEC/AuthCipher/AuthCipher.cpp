/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AuthCipherCtxImpl.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/crypto_provider.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

// **<Configuration>**

// C1
const std::string kKeyDataFile28 = "import_data/txt/aes_gcm128_kAllowDataEncryption.txt";
// C2
#define ALGID_AES "GCM/AES-128"
// C3
const std::vector<std::uint8_t> kEmptyIV{api::utils::bytes::fromHex("")};
// C4
const std::vector<std::uint8_t> kIV{api::utils::bytes::fromHex("cafebabefacedbaddecaf888")};
// C5
const std::string kKeyDataFile29 = "import_data/txt/AuthCipher_InvalidKey_kAllowDataEncryption.txt";
// C6
const std::vector<std::uint8_t> kPlainText{
    api::utils::bytes::fromHex("d9313225f88406e5a55909c5aff5269a86a7a9531534f7da2e4c303d8a318a721"
                               "c3c0c95956809532fcf0e2449a6b525b16aedf5aa0de657ba637b391aafd255")};
// C7
const std::vector<std::uint8_t> kAssociatedData{
    api::utils::bytes::fromHex("3ad77bb40d7a3660a89ecaf32466ef97f5d3d58503b9699de785895a96fdbaaf43b"
                               "1cd7f598ece23881b00e3ed0306")};
// C8
const std::uint8_t kC8 = 0x88;
// C9
const std::vector<std::uint8_t> kExpectedCipherText{api::utils::bytes::fromHex(
    "42831ec2217774244b7221b784d0d49ce3aa212f2c02a4e035c17e2329aca12e21d514b25466931c7d8f"
    "6a5aac84aa051ba30b396a0aac973d58e091473f5985")};
// C10
std::vector<std::uint8_t> kTag{api::utils::bytes::fromHex("64c0232904af398a5b67c10b53a5024d")};
// C11
const std::vector<std::uint8_t> kTagWithoutAssociatedData{
    api::utils::bytes::fromHex("4d5c2af327cd64a62cf35abd2ba6fab4")};
// C12
const std::vector<std::uint8_t> kExpectedCipherTextWithoutAssociatedData{api::utils::bytes::fromHex(
    "42831ec2217774244b7221b784d0d49ce3aa212f2c02a4e035c17e2329aca12e21d514b25466931c7d8f"
    "6a5aac84aa051ba30b396a0aac973d58e091473f5985")};
// C13
const ara::core::InstanceSpecifier kInstanceSpecifier{api::utils::kWolfsslInstanceSpecifier};
// C14
const std::string kKeyDataFile30 = "import_data/txt/aes_gcm128_kAllowDataDecryption.txt";
// C15
#define SEED_ALGID "AES-128"
// C17
std::vector<std::uint8_t> kEmptyData(64);
// C18
const std::vector<std::uint8_t> kAccAssociatedData{
    api::utils::bytes::fromHex("3ad77bb40d7a3660a89ecaf32466ef97f5d3d58503b9699de785895a96fdbaaf43b"
                               "1cd7f598ece23881b00e3ed0306887b0c785e27e8ad3f8223207104725dd4")};

namespace ara
{
namespace crypto
{
namespace qt
{
using namespace api::utils;

TEST(AuthnCipher, QT_1)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2Us
    auto authCipher = provider->CreateAuthCipherCtx(algIdAes);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
    auto& authCipherCtx = authCipher.Value();

    // Step 3
    auto startWithIv4 = authCipherCtx->Start(kEmptyIV);
    ASSERT_TRUE(startWithIv4.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));

    // Step 4
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile28);
    ASSERT_TRUE(symmKey);
    ASSERT_TRUE(symmKey.HasValue());

    // Step 5
    auto setKeyResult = authCipherCtx->SetKey(*symmKey.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 6
    startWithIv4 = authCipherCtx->Start(kEmptyIV);
    ASSERT_TRUE(startWithIv4.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));

    // Step 7
    auto seedAlgId = provider->ConvertToAlgId(SEED_ALGID);
    ASSERT_NE(seedAlgId, kAlgIdUndefined);

    auto seedGmac128 = provider->GenerateSeed(seedAlgId, kAllowExport);
    ASSERT_TRUE(seedGmac128.HasValue()) << "Error : " << seedGmac128.Error().Message();
    auto& seedGmac = seedGmac128.Value();

    // Step 8
    auto startWithSeed = authCipherCtx->Start(*seedGmac);
    ASSERT_TRUE(startWithSeed.CheckError(CryptoErrorDomain::Errc::kUsageViolation));

    // Step 9
    auto reset = authCipherCtx->Reset();
    ASSERT_TRUE(reset.HasValue()) << "Error : " << reset.Error().Message();
    ASSERT_FALSE(authCipherCtx->IsInitialized());
}

TEST(AuthnCipher, QT_2)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto authCipher = provider->CreateAuthCipherCtx(algIdAes);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
    auto& authCipherCtx = authCipher.Value();

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey28 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile28);
    ASSERT_TRUE(symmKey28);
    ASSERT_TRUE(symmKey28.HasValue());

    // Step 4
    auto symmKey30 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile30);
    ASSERT_TRUE(symmKey30);
    ASSERT_TRUE(symmKey30.HasValue());

    // Step 5
    auto setKey28Result = authCipherCtx->SetKey(*symmKey28.Value(), CryptoTransform::kDecrypt);
    ASSERT_FALSE(setKey28Result.HasValue());
    ASSERT_TRUE(setKey28Result.CheckError(CryptoErrorDomain::Errc::kUsageViolation));

    // Step 6
    auto setKey30Result = authCipherCtx->SetKey(*symmKey30.Value(), CryptoTransform::kEncrypt);
    ASSERT_FALSE(setKey30Result.HasValue());
    ASSERT_TRUE(setKey30Result.CheckError(CryptoErrorDomain::Errc::kUsageViolation));

    // Step 7
    auto symmKey29 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile29);
    ASSERT_TRUE(symmKey29);
    ASSERT_TRUE(symmKey29.HasValue());

    // Step 8
    auto setKey29Result = authCipherCtx->SetKey(*symmKey29.Value(), CryptoTransform::kEncrypt);
    ASSERT_FALSE(setKey29Result.HasValue());
    ASSERT_TRUE(setKey29Result.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject));
}

TEST(AuthnCipher, QT_3)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto authCipher = provider->CreateAuthCipherCtx(algIdAes);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
    auto& authCipherCtx = authCipher.Value();

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey28 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile28);
    ASSERT_TRUE(symmKey28);
    ASSERT_TRUE(symmKey28.HasValue());

    // Step 4
    auto setKeyResult = authCipherCtx->SetKey(*symmKey28.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 5
    auto updateC5 = authCipherCtx->UpdateAssociatedData(kAssociatedData);
    ASSERT_TRUE(updateC5.CheckError(CryptoErrc::kProcessingNotStarted));

    // Step 6
    auto symmKey29 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile29);
    ASSERT_TRUE(symmKey29);
    ASSERT_TRUE(symmKey29.HasValue());

    // Step 7
    auto updateC7 = authCipherCtx->UpdateAssociatedData(*symmKey29.Value());
    ASSERT_TRUE(updateC7.CheckError(CryptoErrc::kProcessingNotStarted));

    // Step 8
    auto updateC8 = authCipherCtx->UpdateAssociatedData(kC8);
    ASSERT_TRUE(updateC8.CheckError(CryptoErrc::kProcessingNotStarted));

    // Step 9
    auto startWithIvC9 = authCipherCtx->Start(kIV);
    ASSERT_TRUE(startWithIvC9.HasValue()) << "Error : " << startWithIvC9.Error().Message();

    // Step 10
    auto processC10 = authCipherCtx->ProcessConfidentialData(kPlainText, ara::core::nullopt);
    ASSERT_TRUE(processC10.HasValue()) << "Error : " << processC10.Error().Message();

    // Step 11
    updateC5 = authCipherCtx->UpdateAssociatedData(kAssociatedData);
    ASSERT_TRUE(updateC5.CheckError(CryptoErrc::kInvalidUsageOrder));

    // Step 12
    updateC7 = authCipherCtx->UpdateAssociatedData(*symmKey29.Value());
    ASSERT_TRUE(updateC7.CheckError(CryptoErrc::kInvalidUsageOrder));

    // Step 13
    updateC8 = authCipherCtx->UpdateAssociatedData(kC8);
    ASSERT_TRUE(updateC8.CheckError(CryptoErrc::kInvalidUsageOrder));
}

TEST(AuthnCipher, QT_4)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto authCipher = provider->CreateAuthCipherCtx(algIdAes);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
    auto& authCipherCtx = authCipher.Value();

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey28 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile28);
    ASSERT_TRUE(symmKey28);
    ASSERT_TRUE(symmKey28.HasValue());

    // Step 4
    auto setKeyResult = authCipherCtx->SetKey(*symmKey28.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 5
    auto startWithIvC5 = authCipherCtx->Start(kIV);
    ASSERT_TRUE(startWithIvC5.HasValue()) << "Error : " << startWithIvC5.Error().Message();

    // Step 6
    auto updateC6 = authCipherCtx->UpdateAssociatedData(kAssociatedData);
    ASSERT_TRUE(updateC6) << "Error : " << updateC6.Error().Message();

    // Step 7
    auto updateC7 = authCipherCtx->UpdateAssociatedData(kC8);
    ASSERT_TRUE(updateC7) << "Error : " << updateC7.Error().Message();

    // Step 8
    auto symmKey29 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile29);
    ASSERT_TRUE(symmKey29);
    ASSERT_TRUE(symmKey29.HasValue());

    // Step 9
    auto updateC9 = authCipherCtx->UpdateAssociatedData(*symmKey29.Value());
    ASSERT_TRUE(updateC9) << "Error : " << updateC9.Error().Message();

    // Step 10
    auto processC10 = authCipherCtx->ProcessConfidentialData(kPlainText, ara::core::nullopt);
    ASSERT_TRUE(processC10.HasValue()) << "Error : " << processC10.Error().Message();

    // Step 11
    ASSERT_TRUE(bytes::eq(processC10.Value(), kExpectedCipherText))
        << "expected = " << bytes::toHex(kExpectedCipherText) << "\n"
        << "have     = " << bytes::toHex(processC10.Value());

    // Step 12
    const auto signature =
        provider->CreateSignature(CtxAlgId::GMAC_AES_128, kTag, *symmKey28.Value());
    ASSERT_TRUE(signature) << signature.Error().Message();
    ASSERT_TRUE(*signature) << "null object";

    // Step 13
    auto checkRes = authCipherCtx->Check(*signature.Value().get());
    ASSERT_TRUE(checkRes);

    {
        // Step 14
        auto digest = authCipherCtx->GetDigest();
        ASSERT_TRUE(digest) << digest.Error().Message();

        // Step 15
        ASSERT_TRUE(api::utils::bytes::eq(*digest, kTag))
            << "want = " << api::utils::bytes::toHex(kTag) << "\n"
            << "have = " << api::utils::bytes::toHex(*digest);
    }

    {
        // Step 16
        const size_t offset = 2;
        auto digest = authCipherCtx->GetDigest(offset);
        ASSERT_TRUE(digest) << digest.Error().Message();

        // Step 17
        const auto expectedTag = core::Span<const uint8_t>{kTag}.subspan(offset);
        ASSERT_TRUE(api::utils::bytes::eq(*digest, expectedTag))
            << "want = " << api::utils::bytes::toHex(expectedTag) << "\n"
            << "have = " << api::utils::bytes::toHex(*digest);
    }

    // Step 18
    {
        const auto offset = authCipherCtx->GetDigestService()->GetDigestSize() + 1;
        auto digest = authCipherCtx->GetDigest(offset);
        ASSERT_TRUE(digest) << digest.Error().Message();
        ASSERT_TRUE(digest->empty());
    }

    // Step 19
    auto digestService = authCipherCtx->GetDigestService();
    ASSERT_TRUE(digestService);

    // Step 20
    auto digestSize = digestService->GetDigestSize();
    ASSERT_EQ(digestSize, 16);

    // Step 21
    auto maxSize = authCipherCtx->GetMaxAssociatedDataSize();
    ASSERT_EQ(maxSize, 16);
}

TEST(AuthnCipher, QT_5)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto authCipher = provider->CreateAuthCipherCtx(algIdAes);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
    auto& authCipherCtx = authCipher.Value();

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey30 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile30);
    ASSERT_TRUE(symmKey30);
    ASSERT_TRUE(symmKey30.HasValue());

    // Step 4
    auto setKeyResult = authCipherCtx->SetKey(*symmKey30.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 5
    auto startWithIvC5 = authCipherCtx->Start(kIV);
    ASSERT_TRUE(startWithIvC5.HasValue()) << "Error : " << startWithIvC5.Error().Message();

    // Step 6
    auto updateC6 = authCipherCtx->UpdateAssociatedData(kAssociatedData);
    ASSERT_TRUE(updateC6.HasValue()) << "Error : " << updateC6.Error().Message();

    // Step 7
    auto updateC7 = authCipherCtx->UpdateAssociatedData(kC8);
    ASSERT_TRUE(updateC7) << "Error : " << updateC7.Error().Message();

    // Step 8
    auto symmKey29 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile29);
    ASSERT_TRUE(symmKey29);
    ASSERT_TRUE(symmKey29.HasValue());

    // Step 9
    auto updateC9 = authCipherCtx->UpdateAssociatedData(*symmKey29.Value());
    ASSERT_TRUE(updateC9) << "Error : " << updateC9.Error().Message();

    // Step 10
    ReadOnlyMemRegion expectedTagMemRegion(kTagWithoutAssociatedData.data(),
                                           kTagWithoutAssociatedData.size());
    auto processC10 =
        authCipherCtx->ProcessConfidentialData(kExpectedCipherText, expectedTagMemRegion);
    ASSERT_FALSE(processC10.HasValue());
    ASSERT_TRUE(processC10.CheckError(CryptoErrorDomain::Errc::kAuthTagNotValid));

    // Step 11
    ReadOnlyMemRegion tagMemRegion(kTag.data(), kTag.size());
    auto processC11 = authCipherCtx->ProcessConfidentialData(kExpectedCipherText, tagMemRegion);
    ASSERT_TRUE(processC11.HasValue()) << "Error : " << processC11.Error().Message();

    // Step 12
    ASSERT_TRUE(api::utils::bytes::eq(processC11.Value(), kPlainText));
}

TEST(AuthnCipher, QT_6)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto authCipher = provider->CreateAuthCipherCtx(algIdAes);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
    auto& authCipherCtx = authCipher.Value();

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey28 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile28);
    ASSERT_TRUE(symmKey28);
    ASSERT_TRUE(symmKey28.HasValue());

    // Step 4
    auto setKeyResult = authCipherCtx->SetKey(*symmKey28.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 5
    auto startWithIvC5 = authCipherCtx->Start(kIV);
    ASSERT_TRUE(startWithIvC5.HasValue()) << "Error : " << startWithIvC5.Error().Message();

    // Step 6
    auto processC6 = authCipherCtx->ProcessConfidentialData(kPlainText, ara::core::nullopt);
    ASSERT_TRUE(processC6.HasValue()) << "Error : " << processC6.Error().Message();

    // Step 7
    ASSERT_TRUE(api::utils::bytes::eq(processC6.Value(), kExpectedCipherTextWithoutAssociatedData));

    // Step 8
    auto digest = authCipherCtx->GetDigest();
    ASSERT_TRUE(digest);

    // Step 9
    ASSERT_TRUE(api::utils::bytes::eq(digest.Value(), kTagWithoutAssociatedData))
        << "Digest =" << api::utils::bytes::toHex(digest.Value());
}

TEST(AuthnCipher, QT_7)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto authCipher = provider->CreateAuthCipherCtx(algIdAes);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
    auto& authCipherCtx = authCipher.Value();

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey30 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile30);
    ASSERT_TRUE(symmKey30);
    ASSERT_TRUE(symmKey30.HasValue());

    // Step 4
    auto setKeyResult = authCipherCtx->SetKey(*symmKey30.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 5
    auto startWithIvC5 = authCipherCtx->Start(kIV);
    ASSERT_TRUE(startWithIvC5.HasValue()) << "Error : " << startWithIvC5.Error().Message();

    // Step 6
    ReadOnlyMemRegion expectedTagMemRegion(kTagWithoutAssociatedData.data(),
                                           kTagWithoutAssociatedData.size());
    auto processC6 =
        authCipherCtx->ProcessConfidentialData(kExpectedCipherTextWithoutAssociatedData,
                                               expectedTagMemRegion);
    ASSERT_TRUE(processC6.HasValue()) << "Error : " << processC6.Error().Message();

    // Step 7
    ASSERT_TRUE(api::utils::bytes::eq(processC6.Value(), kPlainText));
}

TEST(AuthnCipher, QT_8)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto authCipher = provider->CreateAuthCipherCtx(algIdAes);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
    auto& authCipherCtx = authCipher.Value();

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey28 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile28);
    ASSERT_TRUE(symmKey28);
    ASSERT_TRUE(symmKey28.HasValue());

    // // Step 4
    auto symmKey30 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile30);

    ASSERT_TRUE(symmKey30);
    ASSERT_TRUE(symmKey30.HasValue());

    // Step 5
    auto setKey28Result = authCipherCtx->SetKey(*symmKey28.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKey28Result.HasValue()) << "Error : " << setKey28Result.Error().Message();

    // Step 6
    auto transform = authCipherCtx->GetTransformation();
    ASSERT_EQ(transform.Value(), CryptoTransform::kEncrypt)
        << "Actual CryptoTannsform :" << static_cast<int>(transform.Value());

    // Step 7
    auto setKey30Result = authCipherCtx->SetKey(*symmKey30.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKey30Result.HasValue()) << "Error : " << setKey30Result.Error().Message();

    // Step 8
    transform = authCipherCtx->GetTransformation();
    ASSERT_EQ(transform.Value(), CryptoTransform::kDecrypt)
        << "Actual CryptoTannsform :" << static_cast<int>(transform.Value());
    ;
}

TEST(AuthnCipher, QT_9)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto authCipher = provider->CreateAuthCipherCtx(algIdAes);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
    auto& authCipherCtx = authCipher.Value();

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey30 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile30);
    ASSERT_TRUE(symmKey30);
    ASSERT_TRUE(symmKey30.HasValue());

    // Step 4
    auto setKeyResult = authCipherCtx->SetKey(*symmKey30.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 5
    auto startWithIvC5 = authCipherCtx->Start(kIV);
    ASSERT_TRUE(startWithIvC5.HasValue()) << "Error : " << startWithIvC5.Error().Message();

    // Step 6
    auto readWriteMemCopy = kExpectedCipherTextWithoutAssociatedData;

    ReadWriteMemRegion readWriteMem(readWriteMemCopy.data(), readWriteMemCopy.size());
    // step 7
    ReadOnlyMemRegion expectedTagMemRegion(kTagWithoutAssociatedData.data(),
                                           kTagWithoutAssociatedData.size());
    auto processC7 = authCipherCtx->ProcessConfidentialData(readWriteMem, expectedTagMemRegion);
    ASSERT_TRUE(processC7.HasValue()) << "Error : " << processC7.Error().Message();

    // Step 8
    ASSERT_TRUE(api::utils::bytes::eq(readWriteMem, kPlainText));
}

TEST(AuthnCipher, QT_10)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto authCipher = provider->CreateAuthCipherCtx(algIdAes);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
    auto& authCipherCtx = authCipher.Value();

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey28 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile28);
    ASSERT_TRUE(symmKey28);
    ASSERT_TRUE(symmKey28.HasValue());

    // Step 4
    auto setKeyResult = authCipherCtx->SetKey(*symmKey28.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 5
    ReadWriteMemRegion outData(kEmptyData.data(), kEmptyData.size());

    std::uint8_t tagBuff[16];
    ReadWriteMemRegion tagOut(tagBuff, sizeof(tagBuff));

    // Step 6
    auto singleShot =
        authCipherCtx->ProcessSingleShot(kPlainText, outData, tagOut, kAccAssociatedData, kIV);
    ASSERT_TRUE(singleShot.HasValue()) << "Error : " << singleShot.Error().Message();
    ASSERT_TRUE(singleShot.HasValue());

    // Step 7
    ASSERT_TRUE(api::utils::bytes::eq(outData, kExpectedCipherText))
        << "expected = " << bytes::toHex(outData) << "\n"
        << "have     = " << bytes::toHex(kExpectedCipherText) << "\n";

    // Step 8
    const auto signature =
        provider->CreateSignature(CtxAlgId::GMAC_AES_128, kTag, *symmKey28.Value());
    ASSERT_TRUE(signature) << signature.Error().Message();
    ASSERT_TRUE(*signature) << "null object";

    // Step 9
    auto checkRes = authCipherCtx->Check(*signature.Value().get());
    ASSERT_TRUE(checkRes);

    {
        // Step 10
        auto digest = authCipherCtx->GetDigest();
        ASSERT_TRUE(digest) << digest.Error().Message();

        // Step 11
        ASSERT_TRUE(api::utils::bytes::eq(*digest, kTag))
            << "want = " << api::utils::bytes::toHex(kTag) << "\n"
            << "have = " << api::utils::bytes::toHex(*digest);
    }

    {
        // Step 12
        const size_t offset = 2;
        auto digest = authCipherCtx->GetDigest(offset);
        ASSERT_TRUE(digest) << digest.Error().Message();

        // Step 13
        const auto expectedTag = core::Span<const uint8_t>{kTag}.subspan(offset);
        ASSERT_TRUE(api::utils::bytes::eq(*digest, expectedTag))
            << "want = " << api::utils::bytes::toHex(expectedTag) << "\n"
            << "have = " << api::utils::bytes::toHex(*digest);
    }

    // Step 14
    {
        const auto offset = authCipherCtx->GetDigestService()->GetDigestSize() + 1;
        auto digest = authCipherCtx->GetDigest(offset);
        ASSERT_TRUE(digest) << digest.Error().Message();
        ASSERT_TRUE(digest->empty());
    }

    // Step 15
    auto digestService = authCipherCtx->GetDigestService();
    ASSERT_TRUE(digestService);

    // Step 16
    auto digestSize = digestService->GetDigestSize();
    ASSERT_EQ(digestSize, 16);

    // Step 17
    auto maxSize = authCipherCtx->GetMaxAssociatedDataSize();
    ASSERT_EQ(maxSize, 16);
}

TEST(AuthnCipher, QT_11)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto authCipher = provider->CreateAuthCipherCtx(algIdAes);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
    auto& authCipherCtx = authCipher.Value();

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey28 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile28);
    ASSERT_TRUE(symmKey28);
    ASSERT_TRUE(symmKey28.HasValue());

    // Step 4
    auto setKeyResult = authCipherCtx->SetKey(*symmKey28.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 5
    ReadWriteMemRegion outData(kEmptyData.data(), kEmptyData.size());

    std::uint8_t tagBuff[32];
    ReadWriteMemRegion tagOut(tagBuff, sizeof(tagBuff));
    ReadOnlyMemRegion emptyAssociatedData{};

    // step 6
    auto singleShot =
        authCipherCtx->ProcessSingleShot(kPlainText, outData, tagOut, emptyAssociatedData, kIV);
    ASSERT_TRUE(singleShot.HasValue()) << "Error : " << singleShot.Error().Message();

    // Step 7
    ASSERT_TRUE(api::utils::bytes::eq(kExpectedCipherTextWithoutAssociatedData, outData));

    // Step 8
    auto digest = authCipherCtx->GetDigest();
    ASSERT_TRUE(digest);

    // Step 9
    ASSERT_TRUE(api::utils::bytes::eq(digest.Value(), kTagWithoutAssociatedData))
        << "Digest =" << api::utils::bytes::toHex(digest.Value());
}

TEST(AuthnCipher, QT_12)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto authCipher = provider->CreateAuthCipherCtx(algIdAes);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
    auto& authCipherCtx = authCipher.Value();

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey30 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile30);
    ASSERT_TRUE(symmKey30);
    ASSERT_TRUE(symmKey30.HasValue());

    // Step 4
    auto setKeyResult = authCipherCtx->SetKey(*symmKey30.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 5
    ReadOnlyMemRegion indata(kExpectedCipherText.data(), kExpectedCipherText.size());
    ReadWriteMemRegion outdata(kEmptyData.data(), kEmptyData.size());
    ReadWriteMemRegion macInOut(kTag.data(), kTag.size());

    // Step6
    auto singleShot =
        authCipherCtx->ProcessSingleShot(indata, outdata, macInOut, kAccAssociatedData, kIV);
    ASSERT_TRUE(singleShot.HasValue());

    // Step 7
    ASSERT_TRUE(api::utils::bytes::eq(outdata, kPlainText));
}

TEST(AuthnCipher, QT_13)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto authCipher = provider->CreateAuthCipherCtx(algIdAes);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
    auto& authCipherCtx = authCipher.Value();

    // Step 3
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey30 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile30);
    ASSERT_TRUE(symmKey30);
    ASSERT_TRUE(symmKey30.HasValue());

    // Step 4
    auto setKeyResult = authCipherCtx->SetKey(*symmKey30.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 5
    auto in = kExpectedCipherTextWithoutAssociatedData;
    ReadOnlyMemRegion inData(in.data(), in.size());
    ReadWriteMemRegion outData(kEmptyData.data(), kEmptyData.size());
    auto tag = kTagWithoutAssociatedData;
    ReadWriteMemRegion macInOut(tag.data(), tag.size());

    // step 6
    auto singleShot = authCipherCtx->ProcessSingleShot(in, outData, tag, {}, kIV);
    ASSERT_TRUE(singleShot.HasValue());

    // Step 7
    ASSERT_TRUE(api::utils::bytes::eq(outData, kPlainText))
        << "want = " << api::utils::bytes::toHex(outData) << "\n"
        << "have = " << api::utils::bytes::toHex(kPlainText);
}

TEST(AuthnCipher, QT_14)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdAes = provider->ConvertToAlgId(ALGID_AES);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto authCipher = provider->CreateAuthCipherCtx(algIdAes);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
    auto& authCipherCtx = authCipher.Value();

    // Step 3
    {
        auto singleShot = authCipherCtx->ProcessSingleShot({}, {}, {}, {}, ara::core::nullopt);
        ASSERT_FALSE(singleShot.HasValue()) << "Error : " << singleShot.Error().Message();
        ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kInvalidUsageOrder));
    }

    // Step 4
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto symmKey28 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kKeyDataFile28);
    ASSERT_TRUE(symmKey28);
    ASSERT_TRUE(symmKey28.HasValue());

    // Step 5
    auto setKeyResult = authCipherCtx->SetKey(*symmKey28.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 6
    std::uint8_t smallData[5];
    ReadWriteMemRegion outDataSmall(smallData, sizeof(smallData));

    std::uint8_t tagBuff[32];
    ReadWriteMemRegion tagOut(tagBuff, sizeof(tagBuff));
    ReadOnlyMemRegion emptyAssociatedData{};

    {
        auto singleShot = authCipherCtx->ProcessSingleShot(kPlainText,
                                                           outDataSmall,
                                                           tagOut,
                                                           emptyAssociatedData,
                                                           kIV);
        ASSERT_FALSE(singleShot.HasValue()) << "Error : " << singleShot.Error().Message();
        ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kInsufficientCapacity));
    }

    // Step 7
    ReadWriteMemRegion outData(kEmptyData.data(), kEmptyData.size());

    {
        auto singleShot = authCipherCtx->ProcessSingleShot(kPlainText,
                                                           outData,
                                                           outDataSmall,
                                                           emptyAssociatedData,
                                                           kIV);
        ASSERT_FALSE(singleShot.HasValue()) << "Error : " << singleShot.Error().Message();
        ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kInsufficientCapacity));
    }

    // Step 8
    {
        auto singleShot = authCipherCtx->ProcessSingleShot(kPlainText,
                                                           outData,
                                                           tagOut,
                                                           emptyAssociatedData,
                                                           ara::core::nullopt);
        ASSERT_FALSE(singleShot.HasValue()) << "Error : " << singleShot.Error().Message();
        ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kMissingArgument));
    }
}

} // namespace qt
} // namespace crypto
} // namespace ara
