/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "KeyAgreementPrivateCtxImpl.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/crypto_provider.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

// **<Configuration>**

// C1
const ara::core::InstanceSpecifier kInstanceSpecifier{api::utils::kWolfsslInstanceSpecifier};

// C2
#define ECDH_ALGID "ECDH-256"

// C3
#define CURVE_ALGID "CURVE25519"

// C4
ara::crypto::AllowedUsageFlags keyAgreementFlags = ara::crypto::kAllowKeyAgreement;

// C5
const std::string kC5key = "import_data/txt/curve25519_alice_priv.txt";

// C6
const std::string kC6key = "import_data/txt/curve25519_alice_pub.txt";

// C7
const std::string kC7key = "import_data/txt/curve25519_bob_priv.txt";

// C8
const std::string kC8key = "import_data/txt/curve25519_bob_pub.txt";

// C9
const std::string kC9key = "import_data/txt/curve25519_alice_priv_2.txt";

// C10
const std::string kC10key = "import_data/txt/curve25519_alice_priv_3.txt";

// C11
const std::string kC11key = "import_data/txt/curve25519_bob_pub_2.txt";

// C12
#define AES_ALGID "AES-128"

// C13
ara::crypto::AllowedUsageFlags allowSignatureFlags = ara::crypto::kAllowSignature;

// C14
#define CBC_AES_ALGID "CBC/AES-256/PKCS7"

// C15
const std::string kC15key = "import_data/txt/aes_256.txt";

// C16
ara::crypto::CryptoTransform encryptTransform = ara::crypto::CryptoTransform::kEncrypt;

// C17
const std::vector<std::uint8_t> kIv{api::utils::bytes::fromHex("4a5d9d5ba4ce2de1728e3bf480350f25")};

ara::crypto::ReadOnlyMemRegion kIvMemRegion{kIv.data(), kIv.size()};

// C18
const std::vector<std::uint8_t> kPlainText{
    api::utils::bytes::fromHex("032e45326fa859a72ec235acff929b15d1372e30b207255f0611b8f785d76437415"
                               "2e0ac009e509e7ba30cd2f1778e113b64e135cf4e2292c75efe5288edfda4")};

ara::crypto::ReadOnlyMemRegion kPlainTextMemRegion{kPlainText.data(), kPlainText.size()};

// C19
const std::vector<std::uint8_t> kCipherText{api::utils::bytes::fromHex(
    "9aaba2e022580e2980941065a7641e60fc993f3646ba9216848413ac7e66ee02e8d5191855f01870d0f9e6ddc08358"
    "84b35946bc59feb9456d4e8ce8aa7c142d1188709c0c45b4f810e0cf16b070e3e5")};

ara::crypto::ReadOnlyMemRegion kCipherTextMemRegion{kCipherText.data(), kCipherText.size()};

// C20
#define CMAC_AES_ALGID "CMAC/AES-128"

// C21
const std::string kC21key = "import_data/txt/cmac_aes_128_3.txt";

// C22
const std::vector<std::uint8_t> kText{
    api::utils::bytes::fromHex("e07e21c947d19e3376f09b3c1e161742")};

ara::crypto::ReadOnlyMemRegion kTextMemRegion{kText.data(), kText.size()};

// C23
const std::vector<std::uint8_t> kCMAC{
    api::utils::bytes::fromHex("823fa3ef1690aabf84b3b6d16d5d47e3")};

// C24
const ara::core::InstanceSpecifier kDummyInstanceSpecifier{api::utils::kDummyCPInstanceSpecifier};

ara::crypto::ReadOnlyMemRegion kCMACMemRegion{kCMAC.data(), kCMAC.size()};

namespace ara
{
namespace crypto
{
namespace qt
{
TEST(KeyAgreement, QT_1)
{
    // Common Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // Common Step 2
    auto ecdhAlgId = provider->ConvertToAlgId(ECDH_ALGID);
    ASSERT_NE(ecdhAlgId, kAlgIdUndefined);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Test step 1
    auto curveAlgId = provider->ConvertToAlgId(CURVE_ALGID);
    ASSERT_NE(curveAlgId, kAlgIdUndefined);

    auto privateKey = provider->GeneratePrivateKey(curveAlgId, keyAgreementFlags);
    ASSERT_TRUE(privateKey.HasValue()) << "Error : " << privateKey.Error().Message();
    ;
}

TEST(KeyAgreement, QT_2)
{
    // Common Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // Common Step 2
    auto ecdhAlgId = provider->ConvertToAlgId(ECDH_ALGID);
    ASSERT_NE(ecdhAlgId, kAlgIdUndefined);

    auto keyAgreement = provider->CreateKeyAgreementPrivateCtx(ecdhAlgId);
    ASSERT_TRUE(keyAgreement.HasValue()) << "Error : " << keyAgreement.Error().Message();
    auto& keyAgreementCtx = keyAgreement.Value();

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Test Step 1
    auto privateKeyC9 = util::ImportSecuredObjFromFile<cryp::PrivateKey>(*provider, *ksp, kC9key);
    ASSERT_TRUE(privateKeyC9.HasValue()) << "Error : " << privateKeyC9.Error().Message();
    auto& keyC9 = privateKeyC9.Value();
    ASSERT_TRUE(keyC9);

    // Test Step 2
    auto setKeyRes = keyAgreementCtx->SetKey(*keyC9);
    ASSERT_TRUE(setKeyRes.CheckError(CryptoErrc::kUsageViolation));

    // Test Step 3
    auto privateKeyC10 = util::ImportSecuredObjFromFile<cryp::PrivateKey>(*provider, *ksp, kC10key);
    ASSERT_TRUE(privateKeyC10.HasValue()) << "Error : " << privateKeyC10.Error().Message();
    auto& keyC10 = privateKeyC10.Value();
    ASSERT_TRUE(keyC10);

    // Test Step 4
    setKeyRes = keyAgreementCtx->SetKey(*keyC10);
    ASSERT_TRUE(setKeyRes.CheckError(CryptoErrc::kIncompatibleObject));

    // Test Step 5
    auto privateKeyC5 = util::ImportSecuredObjFromFile<cryp::PrivateKey>(*provider, *ksp, kC5key);
    ASSERT_TRUE(privateKeyC5.HasValue()) << "Error : " << privateKeyC5.Error().Message();
    auto& keyC5 = privateKeyC5.Value();
    ASSERT_TRUE(keyC5);

    // Test Step 6
    setKeyRes = keyAgreementCtx->SetKey(*keyC5);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();
    ASSERT_TRUE(keyAgreementCtx->IsInitialized());

    // Test Step 7
    auto reset = keyAgreementCtx->Reset();
    ASSERT_TRUE(reset.HasValue()) << "Error : " << reset.Error().Message();
    ASSERT_FALSE(keyAgreementCtx->IsInitialized());

    // Uncomment below lines once an implementation is provider within dummy crypto provider for
    // GeneratePrivateKey()

    // // Test step 8
    // auto dummyProvider = LoadCryptoProvider(kDummyInstanceSpecifier);
    // ASSERT_TRUE(provider);

    // // Test step 9
    // auto curveAlgId = provider->ConvertToAlgId(CURVE_ALGID);
    // ASSERT_NE(curveAlgId, kAlgIdUndefined);
    // auto dummyPrivateKey = dummyProvider->GeneratePrivateKey(curveAlgId, keyAgreementFlags);
    // ASSERT_TRUE(dummyPrivateKey.HasValue());

    // // Test step 10
    // auto& dummyKeyValue = dummyPrivateKey.Value();
    // auto resSetDummyKey = keyAgreementCtx->SetKey(*dummyKeyValue);
    // ASSERT_FALSE(resSetDummyKey.HasValue());
    // ASSERT_TRUE(resSetDummyKey.CheckError(CryptoErrc::kIncompatibleObject));
}

TEST(KeyAgreement, QT_3)
{
    // Common Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // Common Step 2
    auto ecdhAlgId = provider->ConvertToAlgId(ECDH_ALGID);
    ASSERT_NE(ecdhAlgId, kAlgIdUndefined);

    // Test Step 1
    auto keyAgreement = provider->CreateKeyAgreementPrivateCtx(ecdhAlgId);
    ASSERT_TRUE(keyAgreement.HasValue()) << "Error : " << keyAgreement.Error().Message();
    auto& keyAgreementCtx = keyAgreement.Value();

    // Test Step 2
    auto extensionService = keyAgreementCtx->GetExtensionService();
    ASSERT_NE(extensionService, nullptr);
}

TEST(KeyAgreement, QT_4)
{
    // Common Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // Common Step 2
    auto ecdhAlgId = provider->ConvertToAlgId(ECDH_ALGID);
    ASSERT_NE(ecdhAlgId, kAlgIdUndefined);

    auto keyAgreement = provider->CreateKeyAgreementPrivateCtx(ecdhAlgId);
    ASSERT_TRUE(keyAgreement.HasValue()) << "Error : " << keyAgreement.Error().Message();
    auto& keyAgreementCtx = keyAgreement.Value();

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Test Step 1
    auto publicKeyC11 = util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kC11key);
    ASSERT_TRUE(publicKeyC11.HasValue()) << "Error : " << publicKeyC11.Error().Message();
    auto& keyC11 = publicKeyC11.Value();
    ASSERT_TRUE(keyC11);

    // Test Step 2
    auto agreeSeedRes = keyAgreementCtx->AgreeSeed(*keyC11, ara::core::nullopt);
    ASSERT_TRUE(agreeSeedRes.CheckError(CryptoErrc::kUninitializedContext));

    // Test Step 3
    auto privateKeyC5 = util::ImportSecuredObjFromFile<cryp::PrivateKey>(*provider, *ksp, kC5key);
    ASSERT_TRUE(privateKeyC5.HasValue()) << "Error : " << privateKeyC5.Error().Message();
    auto& keyC5 = privateKeyC5.Value();
    ASSERT_TRUE(keyC5);

    // Test Step 4
    auto setKeyRes = keyAgreementCtx->SetKey(*keyC5);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();

    // Test Step 5
    agreeSeedRes = keyAgreementCtx->AgreeSeed(*keyC11, ara::core::nullopt);
    ASSERT_FALSE(agreeSeedRes);
    ASSERT_TRUE(agreeSeedRes.CheckError(CryptoErrc::kIncompatibleObject))
        << agreeSeedRes.Error().Message();

    // Test Step 6
    auto publicKeyC8 = util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kC8key);
    ASSERT_TRUE(publicKeyC8.HasValue()) << "Error : " << publicKeyC8.Error().Message();
    auto& keyC8 = publicKeyC8.Value();
    ASSERT_TRUE(keyC8);

    // Test Step 7
    agreeSeedRes = keyAgreementCtx->AgreeSeed(*keyC8, ara::core::nullopt);
    ASSERT_TRUE(agreeSeedRes.HasValue()) << "Error : " << agreeSeedRes.Error().Message();

    // Test Step 8
    auto cbcAesAlgId = provider->ConvertToAlgId(CBC_AES_ALGID);
    ASSERT_NE(cbcAesAlgId, kAlgIdUndefined);

    auto streamCipher = provider->CreateStreamCipherCtx(cbcAesAlgId);
    ASSERT_TRUE(streamCipher.HasValue()) << "Error : " << streamCipher.Error().Message();
    auto& streamCipherCtx = streamCipher.Value();

    // Test Step 9
    auto symmKeyC15 = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC15key);
    ASSERT_TRUE(symmKeyC15.HasValue()) << "Error : " << symmKeyC15.Error().Message();
    auto& keyC15 = symmKeyC15.Value();
    ASSERT_TRUE(keyC15);

    // Test Step 10
    auto isInit = streamCipherCtx->SetKey(*keyC15);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    // Test Step 11
    auto startRes = streamCipherCtx->Start(kIvMemRegion);
    ASSERT_TRUE(startRes.HasValue()) << "Error : " << startRes.Error().Message();

    //  Test Step 12

    // add PKCS7 padding
    auto plaintextWithPadding = kPlainText;
    const auto padding = 16 - kPlainText.size() % 16;
    plaintextWithPadding.insert(plaintextWithPadding.end(), padding, static_cast<uint8_t>(padding));
    ReadOnlyMemRegion plaintext{plaintextWithPadding.data(), plaintextWithPadding.size()};

    auto processBlocksRes = streamCipherCtx->ProcessBlocks(plaintext);
    ASSERT_TRUE(processBlocksRes.HasValue()) << "Error : " << processBlocksRes.Error().Message();

    ASSERT_TRUE(api::utils::bytes::eq(*processBlocksRes, kCipherText))
        << "expected = " << api::utils::bytes::toHex(kCipherText) << "\n"
        << "actual   = " << api::utils::bytes::toHex(*processBlocksRes);
}

TEST(KeyAgreement, QT_5)
{
    // Common Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // Common Step 2
    auto ecdhAlgId = provider->ConvertToAlgId(ECDH_ALGID);
    ASSERT_NE(ecdhAlgId, kAlgIdUndefined);

    auto keyAgreement = provider->CreateKeyAgreementPrivateCtx(ecdhAlgId);
    ASSERT_TRUE(keyAgreement.HasValue()) << "Error : " << keyAgreement.Error().Message();
    auto& keyAgreementCtx = keyAgreement.Value();

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Test Step 1
    auto publicKeyC11 = util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kC11key);
    ASSERT_TRUE(publicKeyC11.HasValue()) << "Error : " << publicKeyC11.Error().Message();
    auto& keyC11 = publicKeyC11.Value();
    ASSERT_TRUE(keyC11);

    // Test Step 2
    auto aesAlgId = provider->ConvertToAlgId(AES_ALGID);
    ASSERT_NE(aesAlgId, kAlgIdUndefined);

    auto agreeKeyRes = keyAgreementCtx->AgreeKey(*keyC11,
                                                 ara::core::nullopt,
                                                 aesAlgId,
                                                 allowSignatureFlags,
                                                 ara::core::nullopt,
                                                 ara::core::nullopt);
    ASSERT_TRUE(agreeKeyRes.CheckError(CryptoErrc::kUninitializedContext))
        << "Error : " << agreeKeyRes.Error().Message();

    // Test Step 3
    auto privateKeyC7 = util::ImportSecuredObjFromFile<cryp::PrivateKey>(*provider, *ksp, kC7key);
    ASSERT_TRUE(privateKeyC7.HasValue()) << "Error : " << privateKeyC7.Error().Message();
    auto& keyC7 = privateKeyC7.Value();
    ASSERT_TRUE(keyC7);

    // Test Step 4
    auto setKeyRes = keyAgreementCtx->SetKey(*keyC7);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();

    // Test Step 5
    agreeKeyRes = keyAgreementCtx->AgreeKey(*keyC11,
                                            ara::core::nullopt,
                                            aesAlgId,
                                            allowSignatureFlags,
                                            ara::core::nullopt,
                                            ara::core::nullopt);
    ASSERT_TRUE(agreeKeyRes.CheckError(CryptoErrc::kIncompatibleObject))
        << "Error : " << agreeKeyRes.Error().Message();

    // Test Step 6
    auto publicKeyC6 = util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kC6key);
    ASSERT_TRUE(publicKeyC6.HasValue()) << "Error : " << publicKeyC6.Error().Message();
    auto& keyC6 = publicKeyC6.Value();
    ASSERT_TRUE(keyC6);

    // Test Step 7
    agreeKeyRes = keyAgreementCtx->AgreeKey(*keyC6,
                                            ara::core::nullopt,
                                            aesAlgId,
                                            allowSignatureFlags,
                                            ara::core::nullopt,
                                            ara::core::nullopt);
    ASSERT_TRUE(agreeKeyRes.HasValue()) << "Error : " << agreeKeyRes.Error().Message();

    // Test Step 8
    auto cmacAesAlgId = provider->ConvertToAlgId(CMAC_AES_ALGID);
    ASSERT_NE(cmacAesAlgId, kAlgIdUndefined);

    auto mac = provider->CreateMessageAuthCodeCtx(cmacAesAlgId);
    ASSERT_TRUE(mac.HasValue()) << "Error : " << mac.Error().Message();

    auto& macCtx = mac.Value();
    ASSERT_TRUE(macCtx);

    // Test Step 9
    auto symmKeyC21 = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, kC21key);
    ASSERT_TRUE(symmKeyC21.HasValue()) << "Error : " << symmKeyC21.Error().Message();
    auto& keyC21 = symmKeyC21.Value();
    ASSERT_TRUE(keyC21);

    // Test Step 10
    auto isInit = macCtx->SetKey(*keyC21);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    // Test Step 11
    auto isStarted = macCtx->Start();
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    // Test Step 12
    auto isUpdated = macCtx->Update(kTextMemRegion);
    ASSERT_TRUE(isUpdated.HasValue()) << "Error : " << isUpdated.Error().Message();

    // Test Step 13
    auto isFinished = macCtx->Finish();
    ASSERT_TRUE(isFinished.HasValue()) << "Error : " << isFinished.Error().Message();

    // Test Step 14
    auto digest = macCtx->GetDigest();
    ASSERT_TRUE(digest.HasValue()) << "Error : " << digest.Error().Message();

    ASSERT_TRUE(api::utils::bytes::eq(*digest, kCMAC))
        << "expected = " << api::utils::bytes::toHex(kCMAC) << "\n"
        << "actual   = " << api::utils::bytes::toHex(*digest);
}

} // namespace qt
} // namespace crypto
} // namespace ara
