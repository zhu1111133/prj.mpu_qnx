/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "gtest/gtest.h"

#include <unordered_map>

#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"

namespace ara
{
namespace crypto
{
namespace qt
{
namespace
{
using namespace api::utils;

const int kAesBlockSize = 16;

void AesStreamCipher(const char* keyName,
                     const char* primitiveName,
                     const std::vector<std::uint8_t>& iv,
                     const std::vector<std::uint8_t>& msg)
{
    ReadOnlyMemRegion ivMem(iv.data(), iv.size());
    ReadOnlyMemRegion msgMem(msg.data(), msg.size());

    auto provider = LoadCryptoProvider(kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    const auto keyAlgId = provider->ConvertToAlgId(keyName);

    auto keyRes =
        provider->GenerateSymmetricKey(keyAlgId, kAllowDataEncryption | kAllowDataDecryption);
    ASSERT_TRUE(keyRes) << keyRes.Error().Message();
    auto& key = keyRes.Value();
    ASSERT_TRUE(key);

    const auto ctxAlgId = provider->ConvertToAlgId(primitiveName);
    auto encryptCtx = provider->CreateStreamCipherCtx(ctxAlgId).Value();

    auto voidRes = encryptCtx->SetKey(*key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    voidRes = encryptCtx->Start(ivMem);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    auto cipher = encryptCtx->ProcessBlocks(msgMem);
    ASSERT_TRUE(cipher) << cipher.Error().Message();
    ASSERT_NE(cipher->size(), 0);

    auto decryptCtx = provider->CreateStreamCipherCtx(ctxAlgId).Value();

    voidRes = decryptCtx->SetKey(*key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    voidRes = decryptCtx->Start(ivMem);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    ReadOnlyMemRegion cipherMem(reinterpret_cast<const std::uint8_t*>(cipher->data()),
                                cipher->size());
    auto decryptedMsg = decryptCtx->ProcessBlocks(cipherMem);
    ASSERT_TRUE(decryptedMsg) << decryptedMsg.Error().Message();
    ASSERT_NE(decryptedMsg->size(), 0);

    bool status = bytes::eq(*decryptedMsg, msg);
    ASSERT_TRUE(status);
}

} // namespace

TEST(CrypStreamCipher, AesCbc)
{
    // Data provider for encryption

    auto provider = LoadCryptoProvider(kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    //************* ENCRYPTION *******************//

    // Create Symmetric Cipher for CBC Encryption with PKCS7 padding
    std::uint64_t algId = provider->ConvertToAlgId("CBC/AES-128/PKCS7");

    auto encryptStreamCipherRes = provider->CreateStreamCipherCtx(algId);
    ASSERT_TRUE(encryptStreamCipherRes) << encryptStreamCipherRes.Error().Message();
    auto& encryptStreamCipher = encryptStreamCipherRes.Value();

    auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(
        *provider,
        *ksp,
        "import_data/aes_with_test_vectors_cbc_128.bin");
    ASSERT_TRUE(key) << key.Error().Message();

    auto voidRes = encryptStreamCipher->SetKey(*key.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    auto blockService = encryptStreamCipher->GetBlockService();
    ASSERT_TRUE(blockService);

    auto transformation = encryptStreamCipher->GetTransformation().Value();
    ASSERT_EQ(transformation, CryptoTransform::kEncrypt);

    ASSERT_FALSE(encryptStreamCipher->IsBytewiseMode());
    ASSERT_FALSE(encryptStreamCipher->IsSeekableMode());

    // Initialize the Cipher with an IV
    const std::vector<std::uint8_t> iv{
        0x76,
        0x49,
        0xAB,
        0xAC,
        0x81,
        0x19,
        0xB2,
        0x46,
        0xCE,
        0xE9,
        0x8E,
        0x9B,
        0x12,
        0xE9,
        0x19,
        0x7D,
    };

    voidRes = encryptStreamCipher->Start(iv);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // prepare input and output buffers for plaintext/ciphertext

    // Process encryption
    const std::vector<std::uint8_t> message{
        0xae,
        0x2d,
        0x8a,
        0x57,
        0x1e,
        0x03,
        0xac,
        0x9c,
        0x9e,
        0xb7,
        0x6f,
        0xac,
        0x45,
        0xaf,
        0x8e,
        0x51,
    };
    auto outRes = encryptStreamCipher->ProcessBlocks(message);
    ASSERT_TRUE(outRes) << outRes.Error().Message();
    auto& out = outRes.Value();

    LOG_INFO << "out= " << bytes::toHex(out).c_str();

    const std::vector<std::uint8_t> expectedCipher{
        0x50,
        0x86,
        0xcb,
        0x9b,
        0x50,
        0x72,
        0x19,
        0xee,
        0x95,
        0xdb,
        0x11,
        0x3a,
        0x91,
        0x76,
        0x78,
        0xb2,
    };

    ASSERT_TRUE(bytes::eq(out, expectedCipher))
        << "expected = " << bytes::toHex(expectedCipher) << "\n"
        << "have     = " << bytes::toHex(out);

    //************* DECRYPTION *******************//

    // Set the new key for decryption (true = encryption, false = decryption)
    auto decryptStreamCipherRes = provider->CreateStreamCipherCtx(algId);
    ASSERT_TRUE(decryptStreamCipherRes) << decryptStreamCipherRes.Error().Message();
    auto& decryptStreamCipher = decryptStreamCipherRes.Value();

    voidRes = decryptStreamCipher->SetKey(*key.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // Prepare and set IV
    voidRes = decryptStreamCipher->Start(iv);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // Process encryption
    auto outDecryptRes = decryptStreamCipher->ProcessBlocks(expectedCipher);
    ASSERT_TRUE(outDecryptRes) << outDecryptRes.Error().Message();
    auto& outDecrypt = outDecryptRes.Value();

    LOG_INFO << "WritableMemRegion size= " << outDecrypt.size();

    ASSERT_TRUE(bytes::eq(outDecrypt, message));
}

TEST(CrypStreamCipher, Aes192Cbc)
{
    const std::vector<std::uint8_t> iv{
        0x76,
        0x49,
        0xAB,
        0xAC,
        0x81,
        0x19,
        0xB2,
        0x46,
        0xCE,
        0xE9,
        0x8E,
        0x9B,
        0x12,
        0xE9,
        0x19,
        0x7D,
    };
    const std::vector<std::uint8_t> msg{
        0xae,
        0x2d,
        0x8a,
        0x57,
        0x1e,
        0x03,
        0xac,
        0x9c,
        0x9e,
        0xb7,
        0x6f,
        0xac,
        0x45,
        0xaf,
        0x8e,
        0x51,
    };
    AesStreamCipher("AES-192", "CBC/AES-192/PKCS7", iv, msg);
}

TEST(CrypStreamCipher, Aes256Cbc)
{
    const std::vector<std::uint8_t> iv{
        0x76,
        0x49,
        0xAB,
        0xAC,
        0x81,
        0x19,
        0xB2,
        0x46,
        0xCE,
        0xE9,
        0x8E,
        0x9B,
        0x12,
        0xE9,
        0x19,
        0x7D,
    };
    const std::vector<std::uint8_t> msg{
        0xae,
        0x2d,
        0x8a,
        0x57,
        0x1e,
        0x03,
        0xac,
        0x9c,
        0x9e,
        0xb7,
        0x6f,
        0xac,
        0x45,
        0xaf,
        0x8e,
        0x51,
    };
    AesStreamCipher("AES-256", "CBC/AES-256/PKCS7", iv, msg);
}

//**********************************AESCBC**************************************

//**********************************AESCTR**************************************

TEST(CrypStreamCipher, AesCtrBlockSeek)
{
    //*************ENCRYPTION*******************/
    //******************************************//
    // Create Stream Cipher for Encryption
    // Data provider for encryption

    auto provider = LoadCryptoProvider(kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // Create stream cipher context AES-CTR, padding not done
    std::uint64_t algId = provider->ConvertToAlgId("CTR/AES-128");
    auto encryptStreamCipher = provider->CreateStreamCipherCtx(algId).Value();

    // Set the ney Key for Encryption

    auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider,
                                                                  *ksp,
                                                                  "import_data/aes_ctr.bin");
    ASSERT_TRUE(key);

    encryptStreamCipher->SetKey(*key.Value(), CryptoTransform::kEncrypt);

    // Send IV to Service and set
    const std::vector<std::uint8_t> iv{
        0xE7,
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
        0xE6,
    };
    encryptStreamCipher->Start(iv);

    size_t i = 0;

    std::uint8_t message[96] = {
        0x5c, 0x33, 0x7d, 0xe5, 0xca, 0xf3, 0x5d, 0x18, 0xed, 0x90, 0xb5, 0xcd, 0xdf, 0xce,
        0x00, 0x1c, 0x5c, 0x33, 0x7d, 0xe5, 0xca, 0xf3, 0x5d, 0x18, 0xed, 0x90, 0xb5, 0xcd,
        0xdf, 0xce, 0x00, 0x1c, 0x5c, 0x33, 0x7d, 0xe5, 0xca, 0xf3, 0x5d, 0x18, 0xed, 0x90,
        0xb5, 0xcd, 0xdf, 0xce, 0x00, 0x1c, 0x5c, 0x33, 0x7d, 0xe5, 0xca, 0xf3, 0x5d, 0x18,
        0xed, 0x90, 0xb5, 0xcd, 0xdf, 0xce, 0x00, 0x1c, 0x5c, 0x33, 0x7d, 0xe5, 0xca, 0xf3,
        0x5d, 0x18, 0xed, 0x90, 0xb5, 0xcd, 0xdf, 0xce, 0x00, 0x1c, 0x5c, 0x33, 0x7d, 0xe5,
        0xca, 0xf3, 0x5d, 0x18, 0xed, 0x90, 0xb5, 0xcd, 0xdf, 0xce, 0x00, 0x1c};
    ReadOnlyMemRegion messageMem(message, sizeof(message));

    std::uint8_t cipher[96] = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

    // Process all blocks except the last one which should be done by calling FinishBytes
    while (i < (sizeof(message) - kAesBlockSize) && sizeof(message) > kAesBlockSize)
    {
        ReadOnlyMemRegion inTmp(message + i, kAesBlockSize);
        ara::core::Vector<ara::core::Byte> outTmp =
            encryptStreamCipher->ProcessBlocks(inTmp).Value();
        memcpy(cipher + i, outTmp.data(), outTmp.size());
        i = i + kAesBlockSize;
    }

    // Process last block
    ReadOnlyMemRegion inTmpLast(message + i, sizeof(message) - i);

    // encrypt last part of data
    ara::core::Vector<ara::core::Byte> outLast =
        encryptStreamCipher->FinishBytes(inTmpLast).Value();
    memcpy(cipher + i, outLast.data(), outLast.size());

    //*************DECRYPTION*******************//
    //*****************************************//

    // Create Symmetric Cipher for Decryption
    // Data provider for encryption

    auto decryptStreamCipher = provider->CreateStreamCipherCtx(algId).Value();

    // send key
    decryptStreamCipher->SetKey(*key.Value(), CryptoTransform::kDecrypt);

    // prepare IV & send
    auto voidRes = decryptStreamCipher->Start(iv);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // **************** Process request in blocks of 16 bytes

    // skip 1st block of encrypted data, in order to decrypt the 2nd one
    std::int64_t offset = 1;
    voidRes = decryptStreamCipher->Seek(offset * kAesBlockSize);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // decrypt 2nd block (due to seek(1)
    ReadOnlyMemRegion inDecTmp(cipher + kAesBlockSize, kAesBlockSize);
    ara::core::Vector<ara::core::Byte> out1stBlock =
        decryptStreamCipher->ProcessBlocks(inDecTmp).Value();

    LOG_INFO << "Comparing block of size AES_BLOCK_SIZE from anOffset 1";
    bool status = bytes::eq(message + kAesBlockSize,
                            kAesBlockSize,
                            reinterpret_cast<const uint8_t*>(out1stBlock.data()),
                            kAesBlockSize);
    ASSERT_TRUE(status);

    //    memcpy(aOutDecrypt.get() + AES_BLOCK_SIZE, outDecTmp.data(), AES_BLOCK_SIZE);

    /* Skip 1 block
     * Given a previous seek, we skipped a total of 3 blocks.
     * This means we are at the start of block 4
     */

    offset = 3;
    voidRes = decryptStreamCipher->Seek(offset * kAesBlockSize);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // prepare and decrypt last block
    ReadOnlyMemRegion inDec3rd(cipher + kAesBlockSize * offset, kAesBlockSize);
    ara::core::Vector<ara::core::Byte> out3rdBlock =
        decryptStreamCipher->ProcessBlocks(inDec3rd).Value();

    LOG_INFO << "Comparing block of size AES_BLOCK_SIZE from anOffset 3";
    status = bytes::eq(message + kAesBlockSize * offset,
                       kAesBlockSize,
                       reinterpret_cast<const uint8_t*>(out3rdBlock.data()),
                       kAesBlockSize);
    ASSERT_TRUE(status);

    /* Skip 1 block
     * Given a previous seek, we skipped a total of 3 blocks.
     * This means we are at the start of block 4
     */
    //     Reset IV to test if OFFSET in service works correctly
    voidRes = decryptStreamCipher->Start(iv);

    offset = 5;
    voidRes = decryptStreamCipher->Seek(offset * kAesBlockSize);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // prepare and decrypt last block
    //    memcpy(aTmpInput.get(), aDecryptFile.get() + (AES_BLOCK_SIZE * (anOffset)),
    //    AES_BLOCK_SIZE); aStreamCipher->ProcessBlocks(outDecTmp, inDecTmp);
    //    memcpy(aOutDecrypt.get() + (AES_BLOCK_SIZE * (anOffset)), outDecTmp.data(),
    //    AES_BLOCK_SIZE);

    ReadOnlyMemRegion inDec5th(cipher + kAesBlockSize * offset, kAesBlockSize);
    ara::core::Vector<ara::core::Byte> out5thBlock =
        decryptStreamCipher->ProcessBlocks(inDec5th).Value();

    LOG_INFO << "Comparing block of size AES_BLOCK_SIZE from anOffset 5";
    status = bytes::eq(message + kAesBlockSize * offset,
                       kAesBlockSize,
                       reinterpret_cast<const uint8_t*>(out5thBlock.data()),
                       kAesBlockSize);

    ASSERT_TRUE(status);
}

TEST(CrypStreamCipher, AesCtr)
{
    //************* ENCRYPTION *******************
    // Create Stream Cipher for Encryption
    // Data provider for encryption
    auto provider = LoadCryptoProvider(kWolfsslInstanceSpecifier);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    std::uint64_t algId = provider->ConvertToAlgId("CTR/AES-128");

    auto encryptStreamCipher = provider->CreateStreamCipherCtx(algId).Value();

    auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider,
                                                                  *ksp,
                                                                  "import_data/aes_ctr.bin");
    ASSERT_TRUE(key);

    encryptStreamCipher->SetKey(*key.Value(), CryptoTransform::kEncrypt);

    // Send Key & IV to Service
    std::uint8_t iv[16] = {
        0xE7,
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
        0xE6,
    };
    ReadOnlyMemRegion ivMem(iv, sizeof(iv));
    encryptStreamCipher->Start(ivMem);

    // Process encryption
    const std::vector<std::uint8_t> message{
        0x5c,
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
        0x1c,
    };
    auto outEncrypt = encryptStreamCipher->FinishBytes(message).Value();

    LOG_INFO << "WritableMemRegion size= " << outEncrypt.size();

    const std::vector<std::uint8_t> expectedCipher{
        0x02,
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
        0xc5,
    };

    bool status = bytes::eq(outEncrypt, expectedCipher);
    ASSERT_TRUE(status);

    //*************DECRYPTION*******************

    // Create Symmetric Cipher for Decryption

    auto decryptStreamCipher = provider->CreateStreamCipherCtx(algId).Value();

    // Data provider for encryption
    decryptStreamCipher->SetKey(*key.Value(), CryptoTransform::kDecrypt);

    decryptStreamCipher->Start(ivMem);

    // Process decryption
    std::uint8_t cipher[16] = {
        0x02,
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
        0xc5,
    };
    ReadOnlyMemRegion cipherMem(cipher, sizeof(cipher));
    auto outDecrypt = decryptStreamCipher->FinishBytes(cipherMem).Value();

    LOG_INFO << "WritableMemRegion size = " << outDecrypt.size();

    status = bytes::eq(outDecrypt, message);

    ASSERT_TRUE(status);
}

TEST(CrypStreamCipher, Aes192Ctr)
{
    const std::vector<std::uint8_t> iv{
        0xE7,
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
        0xE6,
    };
    const std::vector<std::uint8_t> msg{
        0x5c,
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
        0x1c,
    };
    AesStreamCipher("AES-192", "CTR/AES-192", iv, msg);
}

TEST(CrypStreamCipher, Aes256Ctr)
{
    const std::vector<std::uint8_t> iv{
        0xE7,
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
        0xE6,
    };
    const std::vector<std::uint8_t> msg{
        0x5c,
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
        0x1c,
    };
    AesStreamCipher("AES-256", "CTR/AES-256", iv, msg);
}

TEST(CrypStreamCipher, AesCtrByBlock)
{
    // test_ encryption

    //*************ENCRYPTION*******************//
    //******************************************//

    // Create Stream Cipher for Encryption
    // Data provider for encryption
    auto provider = LoadCryptoProvider(kWolfsslInstanceSpecifier);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    std::uint64_t algId = provider->ConvertToAlgId("CTR/AES-128");

    auto streamCipher = provider->CreateStreamCipherCtx(algId).Value();

    auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider,
                                                                  *ksp,
                                                                  "import_data/aes_ctr.bin");
    ASSERT_TRUE(key);

    streamCipher->SetKey(*key.Value());

    // Send Key & IV to Service
    std::uint8_t iv[16] = {
        0xE7,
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
        0xE6,
    };
    ReadOnlyMemRegion ivMem(iv, sizeof(iv));
    streamCipher->Start(ivMem);

    // **************** Process request in blocks of 16 bytes

    std::uint8_t message[32] = {0x5c, 0x33, 0x7d, 0xe5, 0xca, 0xf3, 0x5d, 0x18, 0xed, 0x90, 0xb5,
                                0xcd, 0xdf, 0xce, 0x00, 0x1c, 0x5c, 0x33, 0x7d, 0xe5, 0xca, 0xf3,
                                0x5d, 0x18, 0xed, 0x90, 0xb5, 0xcd, 0xdf, 0xce, 0x00, 0x1c};
    ReadOnlyMemRegion messageMem(message, sizeof(message));

    std::uint8_t cipher[32] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                               0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                               0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

    std::uint8_t expectedMessage[32] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

    size_t i = 0;
    // Process all blocks except the last one which should be done by calling FinishBytes
    while (i < (sizeof(message) - kAesBlockSize) && sizeof(message) > kAesBlockSize)
    {
        ReadOnlyMemRegion inTmp(message + i, kAesBlockSize);
        auto outTmp = streamCipher->ProcessBlocks(inTmp).Value();
        memcpy(cipher + i, outTmp.data(), outTmp.size());
        i = i + kAesBlockSize;
    }

    // encrypt last part of data
    // Process last block
    ReadOnlyMemRegion inTmpLast(message + i, sizeof(message) - i);
    auto outLast = streamCipher->FinishBytes(inTmpLast);
    ASSERT_TRUE(outLast) << outLast.Error().Message();
    memcpy(cipher + i, outLast->data(), outLast->size());

    //************* DECRYPTION *******************//
    //*******************************************//

    // Create Symmetric Cipher for Decryption
    // Data provider for encryption
    {
        auto res = streamCipher->SetKey(*key.Value());
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // Send Key & IV to Service
    {
        auto res = streamCipher->Start(ivMem);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // **************** Process request in blocks of 16 bytes
    i = 0;

    // Process all blocks except the last one which should be done by calling FinishBytes
    while (i < (sizeof(cipher) - kAesBlockSize) && sizeof(cipher) > kAesBlockSize)
    {
        ReadOnlyMemRegion inTmp(cipher + i, kAesBlockSize);
        auto outTmp = streamCipher->ProcessBlocks(inTmp);
        ASSERT_TRUE(outTmp) << outTmp.Error().Message();
        memcpy(expectedMessage + i, outTmp->data(), outTmp->size());
        i = i + kAesBlockSize;
    }

    // Process last block
    ReadOnlyMemRegion inDecTmpLast(cipher + i, sizeof(cipher) - i);

    auto decryptLast = streamCipher->FinishBytes(inDecTmpLast).Value();
    memcpy(expectedMessage + i, decryptLast.data(), decryptLast.size());

    bool status = bytes::eq(expectedMessage, sizeof(expectedMessage), message, sizeof(message));

    ASSERT_TRUE(status);
}

TEST(CrypStreamCipher, AesCtrBySeed)
{
    //************* ENCRYPTION *******************
    // Create Stream Cipher for Encryption
    // Data provider for encryption
    auto provider = LoadCryptoProvider(kWolfsslInstanceSpecifier);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    std::uint64_t algId = provider->ConvertToAlgId("CTR/AES-128");
    std::uint64_t seedAlgId = provider->ConvertToAlgId("AES-128");

    auto streamCipher = provider->CreateStreamCipherCtx(algId).Value();

    auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider,
                                                                  *ksp,
                                                                  "import_data/aes_ctr.bin");
    ASSERT_TRUE(key);

    streamCipher->SetKey(*key.Value());

    // Send IV to Service
    auto seed =
        provider->GenerateSeed(seedAlgId, kAllowDataEncryption | kAllowDataDecryption).Value();

    streamCipher->Start(*seed);
    // Process encryption
    const std::vector<std::uint8_t> message{
        0x5c,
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
        0x1c,
    };
    auto outEncrypt = streamCipher->FinishBytes(message).Value();

    LOG_INFO << "WritableMemRegion size = " <<  outEncrypt.size();

    //*************DECRYPTION*******************

    // Create Symmetric Cipher for Decryption
    // Data provider for encryption
    streamCipher->SetKey(*key.Value());

    streamCipher->Start(*seed);
    ReadOnlyMemRegion inCtrDecrypt(reinterpret_cast<const uint8_t*>(outEncrypt.data()),
                                   outEncrypt.size());

    // Process decryption
    auto outCtrDecrypt = streamCipher->FinishBytes(inCtrDecrypt).Value();

    LOG_INFO << "WritableMemRegion size = " << outCtrDecrypt.size();

    bool status = bytes::eq(outCtrDecrypt, message);

    ASSERT_TRUE(status);
}

// Based on test vectors from:
// https://csrc.nist.gov/projects/cryptographic-standards-and-guidelines/example-values
// https://csrc.nist.gov/CSRC/media/Projects/Cryptographic-Standards-and-Guidelines/documents/examples/AES_CBC.pdf
// https://csrc.nist.gov/CSRC/media/Projects/Cryptographic-Standards-and-Guidelines/documents/examples/AES_CTR.pdf
class CrypStreamCipherEncDecWithTestVectors : public ::testing::Test
{
protected:
    const std::unordered_map<std::string, std::string> keysData{
        {"cbc128", "import_data/aes_with_test_vectors_cbc_128.bin"},
        {"ctr128", "import_data/aes_with_test_vectors_ctr_128.bin"},

        {"cbc192", "import_data/aes_with_test_vectors_cbc_192.bin"},
        {"ctr192", "import_data/aes_with_test_vectors_ctr_192.bin"},

        {"cbc256", "import_data/aes_with_test_vectors_cbc_256.bin"},
        {"ctr256", "import_data/aes_with_test_vectors_ctr_256.bin"},
    };

    std::unordered_map<std::string, ara::crypto::cryp::SymmetricKey::Uptrc> keys;

    const std::array<std::vector<std::uint8_t>, 4> blocks{
        bytes::fromHex("6bc1bee22e409f96e93d7e117393172a"),
        bytes::fromHex("ae2d8a571e03ac9c9eb76fac45af8e51"),
        bytes::fromHex("30c81c46a35ce411e5fbc1191a0a52ef"),
        bytes::fromHex("f69f2445df4f9b17ad2b417be66c3710"),
    };

    const std::vector<std::uint8_t> iv{bytes::fromHex("000102030405060708090a0b0c0d0e0f")};

    const std::vector<std::uint8_t> initCounter{bytes::fromHex("f0f1f2f3f4f5f6f7f8f9fafbfcfdfeff")};

    std::unordered_map<std::string, std::array<std::vector<std::uint8_t>, 4>> ciphertexts{
        {
            "cbc128",
            {
                bytes::fromHex("7649abac8119b246cee98e9b12e9197d"),
                bytes::fromHex("5086cb9b507219ee95db113a917678b2"),
                bytes::fromHex("73bed6b8e3c1743b7116e69e22229516"),
                bytes::fromHex("3ff1caa1681fac09120eca307586e1a7"),
            },
        },
        {
            "cbc192",
            {
                bytes::fromHex("4f021db243bc633d7178183a9fa071e8"),
                bytes::fromHex("b4d9ada9ad7dedf4e5e738763f69145a"),
                bytes::fromHex("571b242012fb7ae07fa9baac3df102e0"),
                bytes::fromHex("08b0e27988598881d920a9e64f5615cd"),
            },
        },
        {
            "cbc256",
            {
                bytes::fromHex("f58c4c04d6e5f1ba779eabfb5f7bfbd6"),
                bytes::fromHex("9cfc4e967edb808d679f777bc6702c7d"),
                bytes::fromHex("39f23369a9d9bacfa530e26304231461"),
                bytes::fromHex("b2eb05e2c39be9fcda6c19078c6a9d1b"),
            },
        },
        {
            "ctr128",
            {
                bytes::fromHex("874d6191b620e3261bef6864990db6ce"),
                bytes::fromHex("9806f66b7970fdff8617187bb9fffdff"),
                bytes::fromHex("5ae4df3edbd5d35e5b4f09020db03eab"),
                bytes::fromHex("1e031dda2fbe03d1792170a0f3009cee"),
            },
        },
        {
            "ctr192",
            {
                bytes::fromHex("1abc932417521ca24f2b0459fe7e6e0b"),
                bytes::fromHex("090339ec0aa6faefd5ccc2c6f4ce8e94"),
                bytes::fromHex("1e36b26bd1ebc670d1bd1d665620abf7"),
                bytes::fromHex("4f78a7f6d29809585a97daec58c6b050"),
            },
        },
        {
            "ctr256",
            {
                bytes::fromHex("601ec313775789a5b7a7f504bbf3d228"),
                bytes::fromHex("f443e3ca4d62b59aca84e990cacaf5c5"),
                bytes::fromHex("2b0930daa23de94ce87017ba2d84988d"),
                bytes::fromHex("dfc9c58db67aada613c2dd08457941a6"),
            },
        },
    };

    CrypStreamCipherEncDecWithTestVectors()
    {
        auto provider = LoadCryptoProvider(kWolfsslInstanceSpecifier);
        EXPECT_TRUE(provider);
        auto ksp = LoadKeyStorageProvider();
        EXPECT_TRUE(provider);

        LOG_INFO << "=========================================================";
        for (auto it = keysData.begin(); it != keysData.end(); ++it)
        {
            auto key =
                util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, it->second);
            EXPECT_TRUE(key) << key.Error().Message();

            keys[it->first] = std::move(key).Value();
        }
        LOG_INFO << "=========================================================";
    }

    std::pair<std::string, int> getIdAndKeySize(const char* primitiveName)
    {
        std::string name = primitiveName;
        if (name == "CBC/AES-128/PKCS7")
        {
            return {"cbc128", 128};
        }
        if (name == "CBC/AES-192/PKCS7")
        {
            return {"cbc192", 192};
        }
        if (name == "CBC/AES-256/PKCS7")
        {
            return {"cbc256", 256};
        }
        if (name == "CTR/AES-128")
        {
            return {"ctr128", 128};
        }
        if (name == "CTR/AES-192")
        {
            return {"ctr192", 192};
        }
        if (name == "CTR/AES-256")
        {
            return {"ctr256", 256};
        }
        return {"", 0};
    }

    void encrypt(const char* primitiveName, const std::vector<std::uint8_t>& iv)
    {
        auto provider = LoadCryptoProvider(kWolfsslInstanceSpecifier);
        std::uint64_t algId = provider->ConvertToAlgId(primitiveName);

        std::string id;
        int keySize;
        std::tie(id, keySize) = getIdAndKeySize(primitiveName);
        ASSERT_TRUE(id != "" && keySize != 0) << "unknown primitive name " << primitiveName;

        auto& key = keys[id];
        ASSERT_TRUE(key);

        auto ctx = provider->CreateStreamCipherCtx(algId).Value();

        ctx->SetKey(*key, CryptoTransform::kEncrypt);

        ctx->Start({iv.data(), iv.size()});

        const auto& ciphertext = ciphertexts[id];
        for (size_t i = 0; i < blocks.size() - 1; ++i)
        {
            ReadOnlyMemRegion in{blocks[i].data(), blocks[i].size()};
            auto cipher = ctx->ProcessBlocks(in).Value();
            ASSERT_NE(cipher.size(), 0);

            bool status = bytes::eq(cipher, ciphertext[i]);
            ASSERT_TRUE(status);
        }

        ReadOnlyMemRegion in{blocks.back().data(), blocks.back().size()};
        auto cipher = ctx->ProcessBlocks(in).Value();
        ASSERT_NE(cipher.size(), 0);

        bool status = bytes::eq(cipher, ciphertext.back());
        ASSERT_TRUE(status);
    }

    void decrypt(const char* primitiveName, const std::vector<std::uint8_t>& iv)
    {
        auto provider = LoadCryptoProvider(kWolfsslInstanceSpecifier);
        std::uint64_t algId = provider->ConvertToAlgId(primitiveName);

        std::string id;
        int keySize;
        std::tie(id, keySize) = getIdAndKeySize(primitiveName);
        ASSERT_TRUE(id != "" && keySize != 0) << "unknown primitive name " << primitiveName;

        auto& key = keys[id];
        ASSERT_TRUE(key);

        auto ctx = provider->CreateStreamCipherCtx(algId).Value();

        ctx->SetKey(*key, CryptoTransform::kDecrypt);

        ctx->Start({iv.data(), iv.size()});

        const auto& ciphertext = ciphertexts[id];
        for (size_t i = 0; i < ciphertext.size() - 1; ++i)
        {
            ReadOnlyMemRegion in{ciphertext[i].data(), ciphertext[i].size()};
            auto plaintext = ctx->ProcessBlocks(in).Value();
            ASSERT_NE(plaintext.size(), 0);

            bool status = bytes::eq(plaintext, blocks[i]);
            ASSERT_TRUE(status);
        }

        ReadOnlyMemRegion in{ciphertext.back().data(), ciphertext.back().size()};
        auto plaintext = ctx->ProcessBlocks(in).Value();
        ASSERT_NE(plaintext.size(), 0);

        bool status = bytes::eq(plaintext, blocks.back());
        ASSERT_TRUE(status);
    }
};

TEST_F(CrypStreamCipherEncDecWithTestVectors, EncryptionCBC128)
{
    encrypt("CBC/AES-128/PKCS7", iv);
}

TEST_F(CrypStreamCipherEncDecWithTestVectors, DecryptionCBC128)
{
    decrypt("CBC/AES-128/PKCS7", iv);
}

TEST_F(CrypStreamCipherEncDecWithTestVectors, EncryptionCBC192)
{
    encrypt("CBC/AES-192/PKCS7", iv);
}

TEST_F(CrypStreamCipherEncDecWithTestVectors, DecryptionCBC192)
{
    decrypt("CBC/AES-192/PKCS7", iv);
}

TEST_F(CrypStreamCipherEncDecWithTestVectors, EncryptionCBC256)
{
    encrypt("CBC/AES-256/PKCS7", iv);
}

TEST_F(CrypStreamCipherEncDecWithTestVectors, DecryptionCBC256)
{
    decrypt("CBC/AES-256/PKCS7", iv);
}

TEST_F(CrypStreamCipherEncDecWithTestVectors, EncryptionCTR128)
{
    encrypt("CTR/AES-128", initCounter);
}

TEST_F(CrypStreamCipherEncDecWithTestVectors, DecryptionCTR128)
{
    decrypt("CTR/AES-128", initCounter);
}

TEST_F(CrypStreamCipherEncDecWithTestVectors, EncryptionCTR192)
{
    encrypt("CTR/AES-192", initCounter);
}

TEST_F(CrypStreamCipherEncDecWithTestVectors, DecryptionCTR192)
{
    decrypt("CTR/AES-192", initCounter);
}

TEST_F(CrypStreamCipherEncDecWithTestVectors, EncryptionCTR256)
{
    encrypt("CTR/AES-256", initCounter);
}

TEST_F(CrypStreamCipherEncDecWithTestVectors, DecryptionCTR256)
{
    decrypt("CTR/AES-256", initCounter);
}

TEST(CrypStreamCipher, CbcDelayedEncryption)
{
    // clang-format off
    const std::vector<std::uint8_t> input{bytes::fromHex(
        "6bc1bee22e409f96e93d7e117393172a"
        "ae2d8a571e03ac9c9eb76fac45af8e51"
        "30c81c46a35ce411e5fbc1191a0a52ef"
        "f69f2445df4f9b17ad2b417be66c3710"
    )};
    // clang-format on

    const std::vector<std::uint8_t> ciphertext1{bytes::fromHex("7649abac8119b246cee98e9b12e9197d")};
    const std::vector<std::uint8_t> ciphertext2{bytes::fromHex("5086cb9b507219ee95db113a917678b2")};
    const std::vector<std::uint8_t> ciphertext3{bytes::fromHex("73bed6b8e3c1743b7116e69e22229516")};
    const std::vector<std::uint8_t> ciphertext4{bytes::fromHex("3ff1caa1681fac09120eca307586e1a7")};
    const std::vector<std::uint8_t> ciphertextPadding{
        bytes::fromHex("8cb82807230e1321d3fae00d18cc2012")};

    const std::vector<std::uint8_t> iv{bytes::fromHex("000102030405060708090a0b0c0d0e0f")};

    auto provider = LoadCryptoProvider(kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(provider);

    auto keyRes = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(
        *provider,
        *ksp,
        "import_data/aes_with_test_vectors_cbc_128.bin");
    ASSERT_TRUE(keyRes) << keyRes.Error().Message();
    auto& key = keyRes.Value();

    const auto algId = provider->ConvertToAlgId("CBC/AES-128/PKCS7");
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctxRes = provider->CreateStreamCipherCtx(algId);
    ASSERT_TRUE(ctxRes) << ctxRes.Error().Message();
    auto& ctx = ctxRes.Value();

    {
        auto res = ctx->SetKey(*key, CryptoTransform::kEncrypt);
        ASSERT_TRUE(res) << res.Error().Message();

        res = ctx->Start(iv);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // process part of  of 1st block
    auto res = ctx->ProcessBytes({input.data(), 4});
    ASSERT_TRUE(res) << res.Error().Message();
    ASSERT_EQ(res->size(), 0);
    ASSERT_EQ(ctx->CountBytesInCache(), 4);

    // process remaing bytes of 1st block
    res = ctx->ProcessBytes({input.data() + 4, 12});
    ASSERT_TRUE(res) << res.Error().Message();
    ASSERT_EQ(res->size(), 16);
    ASSERT_EQ(ctx->CountBytesInCache(), 0);

    // compare
    {
        ReadOnlyMemRegion result{(const uint8_t*)res->data(), res->size()};
        ASSERT_TRUE(bytes::eq(result, ciphertext1))
            << "expected = " << bytes::toHex(ciphertext1) << "\n"
            << "result   = " << bytes::toHex(result);
    }

    // process 2nd block + some of the 3rd block
    res = ctx->ProcessBytes({input.data() + 16, 28});
    ASSERT_TRUE(res) << res.Error().Message();
    ASSERT_EQ(res->size(), 16);
    ASSERT_EQ(ctx->CountBytesInCache(), 12);

    // compare
    {
        ReadOnlyMemRegion result{(const uint8_t*)res->data(), res->size()};
        ASSERT_TRUE(bytes::eq(result, ciphertext2))
            << "expected = " << bytes::toHex(ciphertext2) << "\n"
            << "result   = " << bytes::toHex(result);
    }

    // finish with remaining bytes of 3rd block + 4th block
    res = ctx->FinishBytes({input.data() + 44, 20});
    ASSERT_TRUE(res) << res.Error().Message();
    ASSERT_EQ(res->size(), 48);
    ASSERT_EQ(ctx->CountBytesInCache(), 0);

    // compare
    {
        {
            ReadOnlyMemRegion result{(const uint8_t*)res->data(), 16};
            ASSERT_TRUE(bytes::eq(result, ciphertext3))
                << "expected = " << bytes::toHex(ciphertext3) << "\n"
                << "result   = " << bytes::toHex(result);
        }

        {
            ReadOnlyMemRegion result{(const uint8_t*)res->data() + 16, 16};
            ASSERT_TRUE(bytes::eq(result, ciphertext4))
                << "expected = " << bytes::toHex(ciphertext4) << "\n"
                << "result   = " << bytes::toHex(result);
        }

        {
            ReadOnlyMemRegion result{(const uint8_t*)res->data() + 32, 16};
            ASSERT_TRUE(bytes::eq(result, ciphertextPadding))
                << "expected = " << bytes::toHex(ciphertextPadding) << "\n"
                << "result   = " << bytes::toHex(result);
        }
    }
}

TEST(CrypStreamCipher, CbcDelayedDecryption)
{
    // clang-format off
    const std::vector<std::uint8_t> input{bytes::fromHex(
        "7649abac8119b246cee98e9b12e9197d"
        "5086cb9b507219ee95db113a917678b2"
        "73bed6b8e3c1743b7116e69e22229516"
        "3ff1caa1681fac09120eca307586e1a7"
        "8cb82807230e1321d3fae00d18cc2012" // padding
    )};
    // clang-format on

    const std::vector<std::uint8_t> plaintext1{bytes::fromHex("6bc1bee22e409f96e93d7e117393172a")};
    const std::vector<std::uint8_t> plaintext2{bytes::fromHex("ae2d8a571e03ac9c9eb76fac45af8e51")};
    const std::vector<std::uint8_t> plaintext3{bytes::fromHex("30c81c46a35ce411e5fbc1191a0a52ef")};
    const std::vector<std::uint8_t> plaintext4{bytes::fromHex("f69f2445df4f9b17ad2b417be66c3710")};

    const std::vector<std::uint8_t> iv{bytes::fromHex("000102030405060708090a0b0c0d0e0f")};

    auto provider = LoadCryptoProvider(kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(provider);

    auto keyRes = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(
        *provider,
        *ksp,
        "import_data/aes_with_test_vectors_cbc_128.bin");
    ASSERT_TRUE(keyRes) << keyRes.Error().Message();
    auto& key = keyRes.Value();

    const auto algId = provider->ConvertToAlgId("CBC/AES-128/PKCS7");
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctxRes = provider->CreateStreamCipherCtx(algId);
    ASSERT_TRUE(ctxRes) << ctxRes.Error().Message();
    auto& ctx = ctxRes.Value();

    {
        auto res = ctx->SetKey(*key, CryptoTransform::kDecrypt);
        ASSERT_TRUE(res) << res.Error().Message();

        res = ctx->Start(iv);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // process part of  of 1st block
    auto res = ctx->ProcessBytes({input.data(), 4});
    ASSERT_TRUE(res) << res.Error().Message();
    ASSERT_EQ(res->size(), 0);
    ASSERT_EQ(ctx->CountBytesInCache(), 4);

    // process remaing bytes of 1st block
    res = ctx->ProcessBytes({input.data() + 4, 12});
    ASSERT_TRUE(res) << res.Error().Message();
    ASSERT_EQ(res->size(), 16);
    ASSERT_EQ(ctx->CountBytesInCache(), 0);

    // compare
    {
        ReadOnlyMemRegion result{(const uint8_t*)res->data(), res->size()};
        ASSERT_TRUE(bytes::eq(result, plaintext1))
            << "expected = " << bytes::toHex(plaintext1) << "\n"
            << "result   = " << bytes::toHex(result);
    }

    // process 2nd block + some of the 3rd block
    res = ctx->ProcessBytes({input.data() + 16, 28});
    ASSERT_TRUE(res) << res.Error().Message();
    ASSERT_EQ(res->size(), 16);
    ASSERT_EQ(ctx->CountBytesInCache(), 12);

    // compare
    {
        ReadOnlyMemRegion result{(const uint8_t*)res->data(), res->size()};
        ASSERT_TRUE(bytes::eq(result, plaintext2))
            << "expected = " << bytes::toHex(plaintext2) << "\n"
            << "result   = " << bytes::toHex(result);
    }

    // finish with remaining bytes of 3rd block + 4th block + padding block
    res = ctx->FinishBytes({input.data() + 44, 36});
    ASSERT_TRUE(res) << res.Error().Message();
    ASSERT_EQ(res->size(), 32);
    ASSERT_EQ(ctx->CountBytesInCache(), 0);

    // compare
    {
        {
            ReadOnlyMemRegion result{(const uint8_t*)res->data(), 16};
            ASSERT_TRUE(bytes::eq(result, plaintext3))
                << "expected = " << bytes::toHex(plaintext3) << "\n"
                << "result   = " << bytes::toHex(result);
        }

        {
            ReadOnlyMemRegion result{(const uint8_t*)res->data() + 16, 16};
            ASSERT_TRUE(bytes::eq(result, plaintext4))
                << "expected = " << bytes::toHex(plaintext4) << "\n"
                << "result   = " << bytes::toHex(result);
        }
    }
}

} // namespace qt
} // namespace crypto
} // namespace ara
