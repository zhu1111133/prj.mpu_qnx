#include "AdaptiveCryptoUtils.hpp"
#include "BytesUtil.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "base_id_types.h"
#include "gtest/gtest.h"

using namespace ara::crypto;
using namespace api::utils;

namespace ara
{
namespace crypto
{
namespace qt
{
TEST(CrypKeyEncapsulatorDecapsulator, KeyEncDec)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto keyingAlgId = cryptoProvider->ConvertToAlgId("AES-128");
    auto ctxAlgId = cryptoProvider->ConvertToAlgId("KEM/RSA-2048");
    auto shalgId = cryptoProvider->ConvertToAlgId("PBKDF2,SHA-1");
    auto keyAlgId = cryptoProvider->ConvertToAlgId("RSA-2048");
    auto kekAlgId = cryptoProvider->ConvertToAlgId("KEYWRAP/AES-128");

    auto encapsulatorRes = cryptoProvider->CreateKeyEncapsulatorPublicCtx(ctxAlgId);
    ASSERT_TRUE(encapsulatorRes) << encapsulatorRes.Error().Message();
    auto& encapsulator = encapsulatorRes.Value();

    auto decapsulatorRes = cryptoProvider->CreateKeyDecapsulatorPrivateCtx(ctxAlgId);
    ASSERT_TRUE(decapsulatorRes) << decapsulatorRes.Error().Message();
    auto& decapsulator = decapsulatorRes.Value();

    auto privateKeyRes = cryptoProvider->GeneratePrivateKey(keyAlgId,
                                                            kAllowKeyImporting | kAllowKdfMaterial |
                                                                kAllowKeyExporting);

    ASSERT_TRUE(privateKeyRes) << privateKeyRes.Error().Message();
    auto& privateKey = privateKeyRes.Value();

    auto publicKeyRes = privateKey->GetPublicKey();
    ASSERT_TRUE(publicKeyRes) << publicKeyRes.Error().Message();
    auto& publicKey = publicKeyRes.Value();

    auto voidRes = encapsulator->SetKey(*publicKey);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // Add keying data
    auto symKeyRes =
        cryptoProvider->GenerateSymmetricKey(keyingAlgId,
                                             kAllowDataEncryption | kAllowDataDecryption |
                                                 kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowExport);

    ASSERT_TRUE(symKeyRes) << symKeyRes.Error().Message();
    auto& symKey = symKeyRes.Value();

    voidRes = encapsulator->AddKeyingData(*symKey);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    auto kdfRes = cryptoProvider->CreateKeyDerivationFunctionCtx(shalgId);
    ASSERT_TRUE(kdfRes) << kdfRes.Error().Message();
    auto& kdf = kdfRes.Value();

    auto res = kdf->SetSourceKeyMaterial(*symKey);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();

    voidRes = kdf->Init(ReadOnlyMemRegion(), keyingAlgId, kAllowDataEncryption);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    voidRes = kdf->AddSalt(
        std::vector<std::uint8_t>{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 18, 19});
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    kdf->ConfigIterations(9);

    auto outEncRes = encapsulator->Encapsulate(*kdf, kekAlgId);

    ASSERT_TRUE(outEncRes) << outEncRes.Error().Message();
    auto& outEnc = outEncRes.Value();
    ASSERT_NE(outEnc.size(), 0);

    CLOG_INFO("encapsulated buffer: %zu %s",
              outEnc.size(),
              api::utils::bytes::toHex(outEnc).c_str());

    voidRes = decapsulator->SetKey(*privateKey);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    ReadOnlyMemRegion input(reinterpret_cast<const std::uint8_t*>(outEnc.data()), outEnc.size());

    auto decKeyRes = decapsulator->DecapsulateKey(input,
                                                  keyingAlgId,
                                                  *kdf,
                                                  kekAlgId,
                                                  kAllowDataEncryption | kAllowDataDecryption);

    ASSERT_TRUE(decKeyRes) << decKeyRes.Error().Message();
    auto& decKey = decKeyRes.Value();
    ASSERT_TRUE(decKey);

    // Test symmetric encryption/decryption with Symmetric Key used for encapsulation
    // Verification using symmetric key encapsulated to encrypt a text
    // and decrypt the returned cipher with the decapsulated symmetric key
    const std::vector<std::uint8_t> plain{
        0x6b,
        0xc1,
        0xbe,
        0xe2,
        0x2e,
        0x40,
        0x9f,
        0x96,
        0xe9,
        0x3d,
        0x7e,
        0x11,
        0x73,
        0x93,
        0x17,
        0x2a,
    };

    // Create Symmetric Cipher for CBC Encryption / Setkey / Encrypt
    std::uint64_t ecbAlgdId = cryptoProvider->ConvertToAlgId("ECB/AES-128/PKCS7");

    auto symmCipherRes = cryptoProvider->CreateSymmetricBlockCipherCtx(ecbAlgdId);
    ASSERT_TRUE(symmCipherRes) << symmCipherRes.Error().Message();
    auto& symmCipher = symmCipherRes.Value();

    voidRes = symmCipher->SetKey((*symKey), CryptoTransform::kEncrypt);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    auto outCipherRes = symmCipher->ProcessBlocks(plain);
    ASSERT_TRUE(outCipherRes) << outCipherRes.Error().Message();
    auto& outCipher = outCipherRes.Value();

    // SetKey / Decrypt
    ReadOnlyMemRegion inDecrypt(reinterpret_cast<const std::uint8_t*>(outCipher.data()),
                                outCipher.size());

    voidRes = symmCipher->SetKey((*decKey), CryptoTransform::kDecrypt);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    auto outPlainRes = symmCipher->ProcessBlocks(inDecrypt);
    ASSERT_TRUE(outPlainRes) << outPlainRes.Error().Message();
    auto& outPlain = outPlainRes.Value();

    // Compare Plain text with decrypted text
    auto aStatus = bytes::eq(outPlain, plain);

    EXPECT_TRUE(aStatus);
}

#ifdef USE_LOCAL_PROVIDER
TEST(CrypKeyEncapsulatorDecapsulator, KeyEncDec_LocalProvider)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslLocalInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto algId = cryptoProvider->ConvertToAlgId("KEM/RSA-2048,AES-128");
    auto shalgId = cryptoProvider->ConvertToAlgId("PBKDF2,SHA-1");

    auto encapsulatorRes = cryptoProvider->CreateKeyEncapsulatorPublicCtx(algId);
    ASSERT_TRUE(encapsulatorRes) << encapsulatorRes.Error().Message();
    auto& encapsulator = encapsulatorRes.Value();

    auto decapsulatorRes = cryptoProvider->CreateKeyDecapsulatorPrivateCtx(algId);
    ASSERT_TRUE(decapsulatorRes) << decapsulatorRes.Error().Message();
    auto& decapsulator = decapsulatorRes.Value();

    // Generate Private/Public key in RNG context
    auto privateKeyRes =
        cryptoProvider->GeneratePrivateKey(algId, kAllowSignature | kAllowKdfMaterial);
    ASSERT_TRUE(privateKeyRes) << privateKeyRes.Error().Message();
    auto& privateKey = privateKeyRes.Value();

    auto publicKeyRes = privateKey->GetPublicKey();
    ASSERT_TRUE(publicKeyRes) << publicKeyRes.Error().Message();
    auto& publicKey = publicKeyRes.Value();

    auto voidRes = encapsulator->SetKey(*publicKey);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // Add keying data
    auto symKeyRes = cryptoProvider->GenerateSymmetricKey(algId, kAllowDataEncryption);
    ASSERT_TRUE(symKeyRes) << symKeyRes.Error().Message();
    auto& symKey = symKeyRes.Value();

    voidRes = encapsulator->AddKeyingData(*symKey);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    auto kdfRes = cryptoProvider->CreateKeyDerivationFunctionCtx(shalgId);
    ASSERT_TRUE(kdfRes) << kdfRes.Error().Message();
    auto& kdf = kdfRes.Value();

    voidRes = kdf->Init(ReadOnlyMemRegion(), algId);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    voidRes = kdf->AddSalt(std::vector<std::uint8_t>{1, 2, 3, 4, 5, 6, 7, 8});
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    auto outEncRes = encapsulator->Encapsulate(*kdf, algId);
    ASSERT_TRUE(outEncRes) << outEncRes.Error().Message();
    auto& outEnc = outEncRes.Value();
    ASSERT_NE(outEnc.size(), 0);

    voidRes = decapsulator->SetKey(*privateKey);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    ReadOnlyMemRegion input(reinterpret_cast<const std::uint8_t*>(outEnc.data()), outEnc.size());
    auto decKeyRes = decapsulator->DecapsulateKey(input, algId, *kdf, shalgId, ara::core::nullopt);
    ASSERT_TRUE(decKeyRes) << decKeyRes.Error().Message();
    auto& decKey = decKeyRes.Value();
    ASSERT_TRUE(decKey);

    // Test symmetric encryption/decryption with Symmetric Key used for encapsulation
    // Verification using symmetric key encapsulated to encrypt a text
    // and decrypt the returned cipher with the decapsulated symmetric key
    const std::vector<std::uint8_t> plain{
        0x6b,
        0xc1,
        0xbe,
        0xe2,
        0x2e,
        0x40,
        0x9f,
        0x96,
        0xe9,
        0x3d,
        0x7e,
        0x11,
        0x73,
        0x93,
        0x17,
        0x2a,
    };

    // Create Symmetric Cipher for CBC Encryption / Setkey / Encrypt
    std::uint64_t ecbAlgdId = cryptoProvider->ConvertToAlgId("ECB/AES-128/PKCS7");

    auto symmCipherRes = cryptoProvider->CreateSymmetricBlockCipherCtx(ecbAlgdId);
    ASSERT_TRUE(symmCipherRes) << symmCipherRes.Error().Message();
    auto& symmCipher = symmCipherRes.Value();

    voidRes = symmCipher->SetKey((*symKey), CryptoTransform::kEncrypt);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    auto outCipherRes = symmCipher->ProcessBlocks(plain);
    ASSERT_TRUE(outCipherRes) << outCipherRes.Error().Message();
    auto& outCipher = outCipherRes.Value();

    // SetKey / Decrypt
    ReadOnlyMemRegion inDecrypt(reinterpret_cast<const std::uint8_t*>(outCipher.data()),
                                outCipher.size());

    voidRes = symmCipher->SetKey((*decKey), CryptoTransform::kDecrypt);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    auto outPlainRes = symmCipher->ProcessBlocks(inDecrypt);
    ASSERT_TRUE(outPlainRes) << outPlainRes.Error().Message();
    auto& outPlain = outPlainRes.Value();

    // Compare Plain text with decrypted text
    auto aStatus = bytes::eq(outPlain, plain);

    EXPECT_TRUE(aStatus);
}
#endif

TEST(CrypKeyEncapsulatorDecapsulator, KeyEncDecWithKeysFromKeystore)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    auto ksp = LoadKeyStorageProvider();

    auto kemAlgId = cryptoProvider->ConvertToAlgId("KEM/RSA-2048");
    auto kdfAlgId = cryptoProvider->ConvertToAlgId("PBKDF2,SHA-1");
    auto kekAlgId = cryptoProvider->ConvertToAlgId("KEYWRAP/AES-128");
    auto keyingDataAlgId = cryptoProvider->ConvertToAlgId("AES-128");

    auto encapsulatorRes = cryptoProvider->CreateKeyEncapsulatorPublicCtx(kemAlgId);

    ASSERT_TRUE(encapsulatorRes) << encapsulatorRes.Error().Message();
    auto& encapsulator = encapsulatorRes.Value();

    auto decapsulatorRes = cryptoProvider->CreateKeyDecapsulatorPrivateCtx(kemAlgId);
    ASSERT_TRUE(decapsulatorRes) << decapsulatorRes.Error().Message();
    auto& decapsulator = decapsulatorRes.Value();

    auto privateKey = util::LoadKeyFromInstance<cryp::PrivateKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_private_key");
    ASSERT_TRUE(privateKey);

    auto publicKey = util::LoadKeyFromInstance<cryp::PublicKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_public_key");
    ASSERT_TRUE(publicKey);

    auto voidRes = encapsulator->SetKey(*publicKey.Value());
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // keying data
    auto keyingData = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
    ASSERT_TRUE(keyingData);

    voidRes = encapsulator->AddKeyingData(*keyingData.Value());
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    auto kdfRes = cryptoProvider->CreateKeyDerivationFunctionCtx(kdfAlgId);
    ASSERT_TRUE(kdfRes) << kdfRes.Error().Message();
    auto& kdf = kdfRes.Value();

    auto symKeyRes = cryptoProvider->GenerateSymmetricKey(keyingDataAlgId,
                                                          kAllowKdfMaterial | kAllowDataEncryption |
                                                              kAllowDerivedDataEncryption);
    ASSERT_TRUE(symKeyRes) << symKeyRes.Error().Message();
    auto& symKey = symKeyRes.Value();

    auto res = kdf->SetSourceKeyMaterial(*symKey);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();

    voidRes = kdf->Init(ReadOnlyMemRegion(), keyingDataAlgId, kAllowDataEncryption);

    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    voidRes = kdf->AddSalt(
        std::vector<std::uint8_t>{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 18, 19});
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    kdf->ConfigIterations(9);

    auto outEncRes = encapsulator->Encapsulate(*kdf, kekAlgId);

    ASSERT_TRUE(outEncRes) << outEncRes.Error().Message();
    auto& outEnc = outEncRes.Value();
    ASSERT_NE(outEnc.size(), 0);

    CLOG_INFO("encapsulated buffer: %zu %s",
              outEnc.size(),
              api::utils::bytes::toHex(outEnc).c_str());

    voidRes = decapsulator->SetKey(*privateKey.Value());
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    ReadOnlyMemRegion input(reinterpret_cast<const std::uint8_t*>(outEnc.data()), outEnc.size());
    auto decKeyRes = decapsulator->DecapsulateKey(input,
                                                  keyingDataAlgId,
                                                  *kdf,
                                                  kekAlgId,
                                                  kAllowDataEncryption | kAllowDataDecryption);
    ASSERT_TRUE(decKeyRes) << decKeyRes.Error().Message();
    auto& decKey = decKeyRes.Value();
    ASSERT_TRUE(decKey);

    // Test symmetric encryption/decryption with Symmetric Key used for encapsulation
    // Verification using symmetric key encapsulated to encrypt a text
    // and decrypt the returned cipher with the decapsulated symmetric key
    const std::vector<std::uint8_t> plain{
        0x6b,
        0xc1,
        0xbe,
        0xe2,
        0x2e,
        0x40,
        0x9f,
        0x96,
        0xe9,
        0x3d,
        0x7e,
        0x11,
        0x73,
        0x93,
        0x17,
        0x2a,
    };

    // Create Symmetric Cipher for CBC Encryption / Setkey / Encrypt
    std::uint64_t ecbAlgdId = cryptoProvider->ConvertToAlgId("ECB/AES-128/PKCS7");

    auto symmCipherRes = cryptoProvider->CreateSymmetricBlockCipherCtx(ecbAlgdId);
    ASSERT_TRUE(symmCipherRes) << symmCipherRes.Error().Message();
    auto& symmCipher = symmCipherRes.Value();

    voidRes = symmCipher->SetKey((*keyingData.Value()), CryptoTransform::kEncrypt);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    auto outCipherRes = symmCipher->ProcessBlocks(plain);
    ASSERT_TRUE(outCipherRes) << outCipherRes.Error().Message();
    auto& outCipher = outCipherRes.Value();

    // SetKey / Decrypt
    ReadOnlyMemRegion inDecrypt(reinterpret_cast<const std::uint8_t*>(outCipher.data()),
                                outCipher.size());

    voidRes = symmCipher->SetKey((*decKey), CryptoTransform::kDecrypt);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    auto outPlainRes = symmCipher->ProcessBlocks(inDecrypt);
    ASSERT_TRUE(outPlainRes) << outPlainRes.Error().Message();
    auto& outPlain = outPlainRes.Value();

    // Compare Plain text with decrypted text
    auto aStatus = bytes::eq(outPlain, plain);

    EXPECT_TRUE(aStatus);
}

} // namespace qt
} // namespace crypto
} // namespace ara
