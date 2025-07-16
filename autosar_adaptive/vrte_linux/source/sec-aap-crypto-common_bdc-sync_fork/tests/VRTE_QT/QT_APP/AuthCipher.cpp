#include <unordered_map>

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
TEST(CrypAuthCipher, AesGcmEncrypt)
{
    std::uint8_t iv[12] = {0xb3, 0xd8, 0xcc, 0x01, 0x7c, 0xbb, 0x89, 0xb3, 0x9e, 0x0f, 0x67, 0xe2};
    ReadOnlyMemRegion ivMem(iv, sizeof(iv));

    std::uint8_t plainText[16] = {
        0xc3,
        0xb3,
        0xc4,
        0x1f,
        0x11,
        0x3a,
        0x31,
        0xb7,
        0x3d,
        0x9a,
        0x5c,
        0xd4,
        0x32,
        0x10,
        0x30,
        0x69,
    };
    ReadOnlyMemRegion plainTextMem(plainText, sizeof(plainText));

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    //*************Decryption*******************
    // Create Symmetric Cipher for Decryption
    // Data provider for encryption
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    std::uint64_t algId = provider->ConvertToAlgId("GCM/AES-128");

    auto authCipher = provider->CreateAuthCipherCtx(algId).Value();

    auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider,
                                                                  *ksp,
                                                                  "import_data/aes_gcm.bin");
    ASSERT_TRUE(key);

    CLOG_INFO(" GetAllowedUsage=%u", key.Value()->GetAllowedUsage());

    auto res = authCipher->SetKey(*key.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(res) << res.Error().Message();

    // Start execution by sending IV
    res = authCipher->Start(ivMem);
    ASSERT_TRUE(res) << res.Error().Message();

    std::uint8_t authenDataFirst[13] = {
        0x24,
        0x82,
        0x56,
        0x02,
        0xbd,
        0x12,
        0xa9,
        0x84,
        0xe0,
        0x09,
        0x2d,
        0x3e,
        0x44,
    };

    std::uint8_t authenDataSecond[3] = {
        0x8e,
        0xda,
        0x5f,
    };

    ReadOnlyMemRegion authenDataMemFirst(authenDataFirst, sizeof(authenDataFirst));
    ReadOnlyMemRegion authenDataMemSecond(authenDataSecond, sizeof(authenDataSecond));
    // Send AuthIn tag
    res = authCipher->UpdateAssociatedData(authenDataMemFirst);
    ASSERT_TRUE(res) << res.Error().Message();

    res = authCipher->UpdateAssociatedData(authenDataMemSecond);
    ASSERT_TRUE(res) << res.Error().Message();
    
    // Process encryption
    {
        auto res = authCipher->ProcessConfidentialData(plainTextMem, ara::core::nullopt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    auto outTagAuth = authCipher->GetDigest().Value();

    const std::vector<std::uint8_t> tagExpected{
        0x00,
        0x32,
        0xa1,
        0xdc,
        0x85,
        0xf1,
        0xc9,
        0x78,
        0x69,
        0x25,
        0xa2,
        0xe7,
        0x1d,
        0x82,
        0x72,
        0xdd,
    };

    bool status = api::utils::bytes::eq(outTagAuth, tagExpected);
    ASSERT_TRUE(status);
}

TEST(CrypAuthCipher, AesGcmDecrypt)
{
    std::uint8_t iv[12] = {0xb3, 0xd8, 0xcc, 0x01, 0x7c, 0xbb, 0x89, 0xb3, 0x9e, 0x0f, 0x67, 0xe2};
    ReadOnlyMemRegion ivMem(iv, sizeof(iv));

    const std::vector<std::uint8_t> plainTextExpected{
        0xc3,
        0xb3,
        0xc4,
        0x1f,
        0x11,
        0x3a,
        0x31,
        0xb7,
        0x3d,
        0x9a,
        0x5c,
        0xd4,
        0x32,
        0x10,
        0x30,
        0x69,
    };

    std::uint8_t cipher[16] = {
        0x93,
        0xfe,
        0x7d,
        0x9e,
        0x9b,
        0xfd,
        0x10,
        0x34,
        0x8a,
        0x56,
        0x06,
        0xe5,
        0xca,
        0xfa,
        0x73,
        0x54,
    };
    ReadOnlyMemRegion cipherMem(cipher, sizeof(cipher));

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    //*************Decryption*******************
    // Create Symmetric Cipher for Decryption
    // Data provider for encryption
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    std::uint64_t aAlgId = provider->ConvertToAlgId("GCM/AES-128");

    auto authCipher = provider->CreateAuthCipherCtx(aAlgId).Value();

    auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider,
                                                                  *ksp,
                                                                  "import_data/aes_gcm.bin");
    ASSERT_TRUE(key);

    {
        auto res = authCipher->SetKey(*key.Value(), CryptoTransform::kDecrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // Send IV to Service
    {
        auto res = authCipher->Start(ivMem);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    std::uint8_t authenData[16] = {
        0x24,
        0x82,
        0x56,
        0x02,
        0xbd,
        0x12,
        0xa9,
        0x84,
        0xe0,
        0x09,
        0x2d,
        0x3e,
        0x44,
        0x8e,
        0xda,
        0x5f,
    };
    ReadOnlyMemRegion authenDataMem(authenData, sizeof(authenData));
    // Send AuthIn tag
    {
        auto res = authCipher->UpdateAssociatedData(authenDataMem);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // Send AuthOut tag
    std::uint8_t tagExpected[16] = {
        0x00,
        0x32,
        0xa1,
        0xdc,
        0x85,
        0xf1,
        0xc9,
        0x78,
        0x69,
        0x25,
        0xa2,
        0xe7,
        0x1d,
        0x82,
        0x72,
        0xdd,
    };
    ReadOnlyMemRegion tagOut(tagExpected, sizeof(tagExpected));

    // Process encryption
    auto outDecrypt = authCipher->ProcessConfidentialData(cipherMem, tagOut).Value();

    CLOG_INFO("outDecrypt: %s", api::utils::bytes::toHex(outDecrypt).c_str());

    auto status = api::utils::bytes::eq(outDecrypt, plainTextExpected);
    ASSERT_TRUE(status);
}

// based on test vectors from(Example #4):
// https://csrc.nist.gov/projects/cryptographic-standards-and-guidelines/example-values
// https://csrc.nist.gov/CSRC/media/Projects/Cryptographic-Standards-and-Guidelines/documents/examples/AES_GCM.pdf
class CrypAuthCipherGcmWithTestVectors : public ::testing::Test
{
protected:
    const std::unordered_map<int, std::string> keysData{
        {128, "import_data/gcm_with_test_vectors_128.bin"},
        {192, "import_data/gcm_with_test_vectors_192.bin"},
        {256, "import_data/gcm_with_test_vectors_256.bin"},
    };

    const std::vector<std::uint8_t> iv{api::utils::bytes::fromHex("cafebabefacedbaddecaf888")};

    const std::vector<std::uint8_t> additionalData{api::utils::bytes::fromHex(
        "3ad77bb40d7a3660a89ecaf32466ef97f5d3d58503b9699de785895a96fdbaaf43b1cd7f598"
        "ece23881b00e3ed0306887b0c785e27e8ad3f8223207104725dd4")};

    const std::vector<std::uint8_t> plaintext{api::utils::bytes::fromHex(
        "d9313225f88406e5a55909c5aff5269a86a7a9531534f7da2e4c303d8a318a721c3c0c95956"
        "809532fcf0e2449a6b525b16aedf5aa0de657ba637b391aafd255")};

    std::unordered_map<int, std::vector<std::uint8_t>> ciphertexts{
        {128,
         api::utils::bytes::fromHex(
             "42831ec2217774244b7221b784d0d49ce3aa212f2c02a4e035c17e2329aca12e21d514b254"
             "66931c7d8f6a5aac84aa051ba30b396a0aac973d58e091473f5985")},
        {192,
         api::utils::bytes::fromHex(
             "3980ca0b3c00e841eb06fac4872a2757859e1ceaa6efd984628593b40ca1e19c7d773d00c1"
             "44c525ac619d18c84a3f4718e2448b2fe324d9ccda2710acade256")},
        {256,
         api::utils::bytes::fromHex(
             "522dc1f099567d07f47f37a32a84427d643a8cdcbfe5c0c97598a2bd2555d1aa8cb08e4859"
             "0dbb3da7b08b1056828838c5f61e6393ba7a0abcc9f662898015ad")},
    };

    std::unordered_map<int, std::vector<std::uint8_t>> tags{
        {128, api::utils::bytes::fromHex("64c0232904af398a5b67c10b53a5024d")},
        {192, api::utils::bytes::fromHex("3b9153b4e7318a5f3bbeac108f8a8edb")},
        {256, api::utils::bytes::fromHex("c06d76f31930fef37acae23ed465ae62")},
    };

    std::unordered_map<int, ara::crypto::cryp::SymmetricKey::Uptrc> keys;

    CrypAuthCipherGcmWithTestVectors()
    {
        auto ksp = LoadKeyStorageProvider();
        EXPECT_TRUE(ksp);

        auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

        CLOG_INFO("=========================================================");
        for (auto it = keysData.begin(); it != keysData.end(); ++it)
        {
            auto key =
                util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, it->second);
            EXPECT_TRUE(key);

            keys[it->first] = std::move(key).Value();
        }
        CLOG_INFO("=========================================================");
    }

    int getKeySize(const char* primitiveName)
    {
        std::string name = primitiveName;
        if (name == "GCM/AES-128")
        {
            return 128;
        }
        if (name == "GCM/AES-192")
        {
            return 192;
        }
        if (name == "GCM/AES-256")
        {
            return 256;
        }
        return 0;
    }

    void encryptGenerate(const char* primitiveName)
    {
        auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
        std::uint64_t algId = provider->ConvertToAlgId(primitiveName);

        auto keySize = getKeySize(primitiveName);
        ASSERT_TRUE(keySize != 0) << "unknown primitive name " << primitiveName;

        auto& key = keys[keySize];
        ASSERT_TRUE(key);

        auto ctx = provider->CreateAuthCipherCtx(algId).Value();

        {
            auto res = ctx->SetKey(*key, CryptoTransform::kEncrypt);
            ASSERT_TRUE(res) << res.Error().Message();

            ctx->Start(iv);
            ASSERT_TRUE(res) << res.Error().Message();

            ctx->UpdateAssociatedData(additionalData);
            ASSERT_TRUE(res) << res.Error().Message();
        }

        auto ciphertext = ctx->ProcessConfidentialData(plaintext, ara::core::nullopt);
        ASSERT_TRUE(ciphertext) << ciphertext.Error().Message();

        bool status = api::utils::bytes::eq(*ciphertext, ciphertexts[keySize]);
        ASSERT_TRUE(status);

        auto tag = ctx->GetDigest();
        ASSERT_TRUE(tag) << tag.Error().Message();

        status = api::utils::bytes::eq(*tag, tags[keySize]);
        ASSERT_TRUE(status);
    }

    void decryptVerify(const char* primitiveName)
    {
        auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
        std::uint64_t algId = provider->ConvertToAlgId(primitiveName);

        auto keySize = getKeySize(primitiveName);
        ASSERT_TRUE(keySize != 0) << "unknown primitive name " << primitiveName;

        auto& key = keys[keySize];
        ASSERT_TRUE(key);

        auto ctx = provider->CreateAuthCipherCtx(algId).Value();

        {
            auto res = ctx->SetKey(*key, CryptoTransform::kDecrypt);
            ASSERT_TRUE(res) << res.Error().Message();

            res = ctx->Start(iv);
            ASSERT_TRUE(res) << res.Error().Message();

            res = ctx->UpdateAssociatedData(additionalData);
            ASSERT_TRUE(res) << res.Error().Message();
        }

        auto ciphertext = ciphertexts[keySize];
        ReadOnlyMemRegion ciphertextMem{ciphertext.data(), ciphertext.size()};

        auto decryptedPlaintext = ctx->ProcessConfidentialData(ciphertextMem, {tags[keySize]});
        ASSERT_TRUE(decryptedPlaintext) << decryptedPlaintext.Error().Message();

        bool status = api::utils::bytes::eq(*decryptedPlaintext, plaintext);
        ASSERT_TRUE(status);
    }
};

TEST_F(CrypAuthCipherGcmWithTestVectors, EncryptGenerateAes128)
{
    encryptGenerate("GCM/AES-128");
}

TEST_F(CrypAuthCipherGcmWithTestVectors, DecryptVerifyAes128)
{
    decryptVerify("GCM/AES-128");
}

TEST_F(CrypAuthCipherGcmWithTestVectors, EncryptGenerateAes192)
{
    encryptGenerate("GCM/AES-192");
}

TEST_F(CrypAuthCipherGcmWithTestVectors, DecryptVerifyAes192)
{
    decryptVerify("GCM/AES-192");
}

TEST_F(CrypAuthCipherGcmWithTestVectors, EncryptGenerateAes256)
{
    encryptGenerate("GCM/AES-256");
}

TEST_F(CrypAuthCipherGcmWithTestVectors, DecryptVerifyAes256)
{
    decryptVerify("GCM/AES-256");
}

} // namespace qt
} // namespace crypto
} // namespace ara
