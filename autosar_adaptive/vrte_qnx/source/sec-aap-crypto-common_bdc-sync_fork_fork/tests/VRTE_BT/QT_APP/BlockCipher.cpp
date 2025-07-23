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
void AesSymmetricBlock(const char* keyAlgName,
                       const char* primitiveName,
                       const std::vector<std::uint8_t>& msg)
{
    ReadOnlyMemRegion msgMem(msg.data(), msg.size());

    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    std::uint64_t keyAlgId = provider->ConvertToAlgId(keyAlgName);
    auto keyRes =
        provider->GenerateSymmetricKey(keyAlgId, kAllowDataEncryption | kAllowDataDecryption);
    ASSERT_TRUE(keyRes) << keyRes.Error().Message();

    auto& key = keyRes.Value();
    ASSERT_TRUE(key);

    std::uint64_t algId = provider->ConvertToAlgId(primitiveName);

    auto encryptCtx = provider->CreateSymmetricBlockCipherCtx(algId).Value();
    encryptCtx->SetKey(*key, CryptoTransform::kEncrypt);
    auto cipher = encryptCtx->ProcessBlocks(msgMem).Value();
    ASSERT_NE(cipher.size(), 0);

    auto decryptCtx = provider->CreateSymmetricBlockCipherCtx(algId).Value();
    decryptCtx->SetKey(*key, CryptoTransform::kDecrypt);

    ReadOnlyMemRegion cipherMem(reinterpret_cast<const std::uint8_t*>(cipher.data()),
                                cipher.size());
    auto decryptedMsg = decryptCtx->ProcessBlocks(cipherMem).Value();
    ASSERT_NE(decryptedMsg.size(), 0);

    bool status = api::utils::bytes::eq(decryptedMsg, msg);
    ASSERT_TRUE(status);
}

} // namespace

TEST(CrypBlockCipher, AesEcb)
{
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

    const std::vector<std::uint8_t> expectedCipher{
        0x3a,
        0xd7,
        0x7b,
        0xb4,
        0x0d,
        0x7a,
        0x36,
        0x60,
        0xa8,
        0x9e,
        0xca,
        0xf3,
        0x24,
        0x66,
        0xef,
        0x97,
    };

    // Data provider for encryption
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    //*************ENCRYPTION*******************//
    // Create Symmetric Cipher for CBC Encryption
    std::uint64_t algId = provider->ConvertToAlgId("ECB/AES-128/PKCS7");

    auto encryptSymmChiper = provider->CreateSymmetricBlockCipherCtx(algId).Value();

    auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider,
                                                                  *ksp,
                                                                  "import_data/aes_ecb.bin");
    ASSERT_TRUE(key);

    encryptSymmChiper->SetKey(*key.Value(), CryptoTransform::kEncrypt);

    auto outEncryptBlocks = encryptSymmChiper->ProcessBlocks(plain).Value();

    bool status = api::utils::bytes::eq(outEncryptBlocks, expectedCipher);
    ASSERT_TRUE(status);

    //******************* DECRYPTION*****************//

    auto decryptSymmChiper = provider->CreateSymmetricBlockCipherCtx(algId).Value();

    decryptSymmChiper->SetKey(*key.Value(), CryptoTransform::kDecrypt);

    // **************** Process Blocks
    auto outDecryptBlocks = decryptSymmChiper->ProcessBlocks(expectedCipher).Value();

    // ****************

    status = api::utils::bytes::eq(outDecryptBlocks, plain);
    ASSERT_TRUE(status);
}

TEST(CrypBlockCipher, Aes192Ecb)
{
    const std::vector<std::uint8_t> msg{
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
    AesSymmetricBlock("AES-192", "ECB/AES-192/PKCS7", msg);
}

TEST(CrypBlockCipher, Aes256Ecb)
{
    const std::vector<std::uint8_t> msg{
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
    AesSymmetricBlock("AES-256", "ECB/AES-256/PKCS7", msg);
}

TEST(CrypBlockCipher, AesEcbBlock)
{
    // Data provider for encryption
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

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

    const std::vector<std::uint8_t> expectedCipher{
        0x3a,
        0xd7,
        0x7b,
        0xb4,
        0x0d,
        0x7a,
        0x36,
        0x60,
        0xa8,
        0x9e,
        0xca,
        0xf3,
        0x24,
        0x66,
        0xef,
        0x97,
    };

    //*************ENCRYPTION*******************//
    // Create Symmetric Cipher for CBC Encryption
    auto algId = provider->ConvertToAlgId("ECB/AES-128/PKCS7");

    auto ctx = provider->CreateSymmetricBlockCipherCtx(algId).Value();

    auto key = util::LoadKeyFromInstance<cryp::SymmetricKey>(
        *provider,
        *ksp,
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ecb_symmetric_key");
    ASSERT_TRUE(key);

    // ctx->SetKey(*key.Value(), CryptoTransform::kEncrypt);
    auto setKey = ctx->SetKey(*key.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKey.HasValue());

    auto outEncryptBlocks = ctx->ProcessBlock(plain, true).Value();
    LOG_INFO << "outEncryptBlocks = " << api::utils::bytes::toHex(outEncryptBlocks).c_str();

    bool status = api::utils::bytes::eq(outEncryptBlocks, expectedCipher);
    ASSERT_TRUE(status);

    //******************* DECRYPTION*****************//
    ctx->SetKey(*key.Value(), CryptoTransform::kDecrypt);

    // **************** Process Block
    auto outDecryptBlocks = ctx->ProcessBlock(expectedCipher, true);
    ASSERT_TRUE(outDecryptBlocks) << outDecryptBlocks.Error().Message();

    LOG_INFO << "outDecryptBlocks = " << api::utils::bytes::toHex(*outDecryptBlocks).c_str();

    // ****************

    status = api::utils::bytes::eq(*outDecryptBlocks, plain);

    ASSERT_TRUE(status);
}

// Based on test vectors from:
// https://csrc.nist.gov/projects/cryptographic-standards-and-guidelines/example-values
// https://csrc.nist.gov/CSRC/media/Projects/Cryptographic-Standards-and-Guidelines/documents/examples/AES_ECB.pdf
class CrypBlockCipherEncDecWithTestVectors : public ::testing::Test
{
protected:
    const std::unordered_map<std::string, std::string> keysData{
        {"ecb128", "import_data/aes_with_test_vectors_ecb_128.bin"},
        {"ecb192", "import_data/aes_with_test_vectors_ecb_192.bin"},
        {"ecb256", "import_data/aes_with_test_vectors_ecb_256.bin"},
    };

    std::unordered_map<std::string, ara::crypto::cryp::SymmetricKey::Uptrc> keys;

    const std::array<std::vector<std::uint8_t>, 4> blocks{
        api::utils::bytes::fromHex("6bc1bee22e409f96e93d7e117393172a"),
        api::utils::bytes::fromHex("ae2d8a571e03ac9c9eb76fac45af8e51"),
        api::utils::bytes::fromHex("30c81c46a35ce411e5fbc1191a0a52ef"),
        api::utils::bytes::fromHex("f69f2445df4f9b17ad2b417be66c3710"),
    };

    const std::vector<std::uint8_t> iv{
        api::utils::bytes::fromHex("000102030405060708090a0b0c0d0e0f")};

    const std::vector<std::uint8_t> initCounter{
        api::utils::bytes::fromHex("f0f1f2f3f4f5f6f7f8f9fafbfcfdfeff")};

    std::unordered_map<std::string, std::array<std::vector<std::uint8_t>, 4>> ciphertexts{
        {
            "ecb128",
            {
                api::utils::bytes::fromHex("3ad77bb40d7a3660a89ecaf32466ef97"),
                api::utils::bytes::fromHex("f5d3d58503b9699de785895a96fdbaaf"),
                api::utils::bytes::fromHex("43b1cd7f598ece23881b00e3ed030688"),
                api::utils::bytes::fromHex("7b0c785e27e8ad3f8223207104725dd4"),
            },
        },
        {
            "ecb192",
            {
                api::utils::bytes::fromHex("bd334f1d6e45f25ff712a214571fa5cc"),
                api::utils::bytes::fromHex("974104846d0ad3ad7734ecb3ecee4eef"),
                api::utils::bytes::fromHex("ef7afd2270e2e60adce0ba2face6444e"),
                api::utils::bytes::fromHex("9a4b41ba738d6c72fb16691603c18e0e"),
            },
        },
        {
            "ecb256",
            {
                api::utils::bytes::fromHex("f3eed1bdb5d2a03c064b5a7e3db181f8"),
                api::utils::bytes::fromHex("591ccb10d410ed26dc5ba74a31362870"),
                api::utils::bytes::fromHex("b6ed21b99ca6f4f9f153e7b1beafed1d"),
                api::utils::bytes::fromHex("23304b7a39f9f3ff067d8d8f9e24ecc7"),
            },
        },
    };

    CrypBlockCipherEncDecWithTestVectors()
    {
        auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
        auto ksp = LoadKeyStorageProvider();

        LOG_INFO << "=========================================================";
        for (auto it = keysData.begin(); it != keysData.end(); ++it)
        {
            auto key =
                util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, it->second);
            EXPECT_TRUE(key);

            keys[it->first] = std::move(key).Value();
        }
        LOG_INFO << "=========================================================";
    }

    std::pair<std::string, int> getIdAndKeySize(const char* primitiveName)
    {
        std::string name = primitiveName;
        if (name == "ECB/AES-128/PKCS7")
        {
            return {"ecb128", 128};
        }
        if (name == "ECB/AES-192/PKCS7")
        {
            return {"ecb192", 192};
        }
        if (name == "ECB/AES-256/PKCS7")
        {
            return {"ecb256", 256};
        }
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

    void encrypt(const char* primitiveName)
    {
        auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
        std::uint64_t algId = provider->ConvertToAlgId(primitiveName);

        std::string id;
        int keySize;
        std::tie(id, keySize) = getIdAndKeySize(primitiveName);
        ASSERT_TRUE(id != "" && keySize != 0) << "unknown primitive name " << primitiveName;

        auto& key = keys[id];
        ASSERT_TRUE(key);

        auto ctx = provider->CreateSymmetricBlockCipherCtx(algId).Value();
        ctx->SetKey(*key, CryptoTransform::kEncrypt);

        const auto& ciphertext = ciphertexts[id];

        for (size_t i = 0; i < blocks.size(); ++i)
        {
            ReadOnlyMemRegion in{blocks[i].data(), blocks[i].size()};
            auto cipher = ctx->ProcessBlock(in, true).Value();
            ASSERT_NE(cipher.size(), 0);

            bool status = api::utils::bytes::eq(cipher, ciphertext[i]);
            ASSERT_TRUE(status);
        }
    }

    void decrypt(const char* primitiveName)
    {
        auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
        std::uint64_t algId = provider->ConvertToAlgId(primitiveName);

        std::string id;
        int keySize;
        std::tie(id, keySize) = getIdAndKeySize(primitiveName);
        ASSERT_TRUE(id != "" && keySize != 0) << "unknown primitive name " << primitiveName;

        auto& key = keys[id];
        ASSERT_TRUE(key);

        auto ctx = provider->CreateSymmetricBlockCipherCtx(algId).Value();
        ctx->SetKey(*key, CryptoTransform::kDecrypt);

        const auto& ciphertext = ciphertexts[id];

        for (size_t i = 0; i < ciphertext.size(); ++i)
        {
            ReadOnlyMemRegion in{ciphertext[i].data(), ciphertext[i].size()};
            auto plaintext = ctx->ProcessBlock(in, true).Value();
            ASSERT_NE(plaintext.size(), 0);

            bool status = api::utils::bytes::eq(plaintext, blocks[i]);
            ASSERT_TRUE(status);
        }
    }
};

TEST_F(CrypBlockCipherEncDecWithTestVectors, EncryptionECB128)
{
    encrypt("ECB/AES-128/PKCS7");
}

TEST_F(CrypBlockCipherEncDecWithTestVectors, DecryptionECB128)
{
    decrypt("ECB/AES-128/PKCS7");
}

TEST_F(CrypBlockCipherEncDecWithTestVectors, EncryptionECB192)
{
    encrypt("ECB/AES-192/PKCS7");
}

TEST_F(CrypBlockCipherEncDecWithTestVectors, DecryptionECB192)
{
    decrypt("ECB/AES-192/PKCS7");
}

TEST_F(CrypBlockCipherEncDecWithTestVectors, EncryptionECB256)
{
    encrypt("ECB/AES-256/PKCS7");
}

TEST_F(CrypBlockCipherEncDecWithTestVectors, DecryptionECB256)
{
    decrypt("ECB/AES-256/PKCS7");
}
} // namespace qt
} // namespace crypto
} // namespace ara
