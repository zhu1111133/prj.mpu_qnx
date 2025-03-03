/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "AlgIdFuncs.hpp"
#include "base_id_types.h"

#include "gtest/gtest.h"
#include <vector>

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
// using namespace api::utils;

template<typename T>
void TestIsValidAlgId(const std::vector<ara::crypto::CryptoAlgId>& algIds, T func)
{
    for (auto algId: algIds)
    {
        ASSERT_TRUE(func(algId));
    }
}

TEST(AlgIdFuncs, IsSymmetricKeyAlgId)
{
    const std::vector<ara::crypto::CryptoAlgId> validAlgIds{KeyAlgId::kAes128,
                                                            KeyAlgId::kAes192,
                                                            KeyAlgId::kAes256};
    TestIsValidAlgId(validAlgIds, ara::crypto::IsSymmetricKeyAlgId);

    const std::vector<ara::crypto::CryptoAlgId> invalidAlgIds{KeyAlgId::kRsa2048,
                                                              KeyAlgId::kRsa3072,
                                                              KeyAlgId::kRsa4096,
                                                              KeyAlgId::kEd25519,
                                                              KeyAlgId::kSecp256R1,
                                                              KeyAlgId::kCurve25519};
    TestIsValidAlgId(invalidAlgIds, [](auto algId) { return !IsSymmetricKeyAlgId(algId); });
}

TEST(AlgIdFuncs, IsPrivateKeyAlgId)
{
    const std::vector<ara::crypto::CryptoAlgId> validAlgIds{KeyAlgId::kRsa2048,
                                                            KeyAlgId::kRsa3072,
                                                            KeyAlgId::kRsa4096,
                                                            KeyAlgId::kEd25519,
                                                            KeyAlgId::kSecp256R1,
                                                            KeyAlgId::kCurve25519};
    TestIsValidAlgId(validAlgIds, ara::crypto::IsPrivateKeyAlgId);

    const std::vector<ara::crypto::CryptoAlgId> invalidAlgIds{KeyAlgId::kAes128,
                                                              KeyAlgId::kAes192,
                                                              KeyAlgId::kAes256};
    TestIsValidAlgId(invalidAlgIds,
                     [](auto algId) { return !ara::crypto::IsPrivateKeyAlgId(algId); });
}

TEST(AlgIdFuncs, IsRsaKeyAlgId)
{
    const std::vector<ara::crypto::CryptoAlgId> validAlgIds{KeyAlgId::kRsa2048,
                                                            KeyAlgId::kRsa3072,
                                                            KeyAlgId::kRsa4096};
    TestIsValidAlgId(validAlgIds, ara::crypto::IsRsaKeyAlgId);

    const std::vector<ara::crypto::CryptoAlgId> invalidAlgIds{KeyAlgId::kAes128,
                                                              KeyAlgId::kAes192,
                                                              KeyAlgId::kAes256,
                                                              KeyAlgId::kEd25519,
                                                              KeyAlgId::kSecp256R1,
                                                              KeyAlgId::kCurve25519};
    TestIsValidAlgId(invalidAlgIds, [](auto algId) { return !ara::crypto::IsRsaKeyAlgId(algId); });
}
TEST(AlgIdFuncs, IsValidSignatureAlgId)
{
    // IsDigitalSignatureCtxAlgId
    ASSERT_TRUE(IsValidSignatureAlgId(CtxAlgId::RSASSA_PSS_RSA_2048));

    // IsMessageAuthenticationCodeCtxAlgId
    ASSERT_TRUE(IsValidSignatureAlgId(CtxAlgId::GMAC_AES_128));

    ASSERT_FALSE(IsValidSignatureAlgId(CtxAlgId::KEM_RSA_2048_AES_192_KDF2_SHA_256));
}

TEST(AlgIdFuncs, CryptoObjectTypeFromCtxAlgId)
{
    const std::vector<ara::crypto::CryptoAlgId> symmetricKeyAlgIds{CtxAlgId::ECB_AES_128_PKCS7,
                                                                   CtxAlgId::ECB_AES_192_PKCS7,
                                                                   CtxAlgId::ECB_AES_256_PKCS7,
                                                                   CtxAlgId::CBC_AES_128_PKCS7,
                                                                   CtxAlgId::CBC_AES_192_PKCS7,
                                                                   CtxAlgId::CBC_AES_256_PKCS7,
                                                                   CtxAlgId::CTR_AES_128,
                                                                   CtxAlgId::CTR_AES_192,
                                                                   CtxAlgId::CTR_AES_256,
                                                                   CtxAlgId::GMAC_AES_128,
                                                                   CtxAlgId::GMAC_AES_192,
                                                                   CtxAlgId::GMAC_AES_256,
                                                                   CtxAlgId::GCM_AES_128,
                                                                   CtxAlgId::GCM_AES_192,
                                                                   CtxAlgId::GCM_AES_256,
                                                                   CtxAlgId::CMAC_AES_128,
                                                                   CtxAlgId::CMAC_AES_192,
                                                                   CtxAlgId::CMAC_AES_256,
                                                                   CtxAlgId::KEYWRAP_AES_128,
                                                                   CtxAlgId::KEYWRAP_AES_192,
                                                                   CtxAlgId::KEYWRAP_AES_256,
                                                                   CtxAlgId::PBKDF2,
                                                                   CtxAlgId::AES_MP};
    TestIsValidAlgId(symmetricKeyAlgIds, [](auto algId) {
        return CryptoObjectTypeFromCtxAlgId(algId) == CryptoObjectType::kSymmetricKey;
    });

    const std::vector<ara::crypto::CryptoAlgId> privateKeyAlgIds{
        CtxAlgId::RSASSA_PSS_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096,
        CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048,
        CtxAlgId::KEM_RSA_2048,
        CtxAlgId::KEM_RSA_3072,
        /*
        CtxAlgId::KEM_RSA_4096,
        CtxAlgId::SIG_RSA_2048,
        CtxAlgId::SIG_RSA_3072,
        CtxAlgId::SIG_RSA_4096,
        CtxAlgId::REC_RSA_2048,
        CtxAlgId::REC_RSA_3072,
        CtxAlgId::REC_RSA_4096,
        */
        CtxAlgId::ECDH_256,
        CtxAlgId::EDDSA_ED25519};
    TestIsValidAlgId(privateKeyAlgIds, [](auto algId) {
        return CryptoObjectTypeFromCtxAlgId(algId) == CryptoObjectType::kPrivateKey;
    });

    // kUndefined
    ASSERT_TRUE(CryptoObjectTypeFromCtxAlgId(kAlgIdUndefined) == CryptoObjectType::kUndefined);
}

TEST(AlgIdFuncs, CryptoObjectTypeFromKeyAlgId)
{
    const std::vector<ara::crypto::CryptoAlgId> symmetricKeyAlgIds{KeyAlgId::kAes128,
                                                                   KeyAlgId::kAes192,
                                                                   KeyAlgId::kAes256};
    TestIsValidAlgId(symmetricKeyAlgIds, [](auto algId) {
        return CryptoObjectTypeFromKeyAlgId(algId) == CryptoObjectType::kSymmetricKey;
    });

    const std::vector<ara::crypto::CryptoAlgId> privateKeyAlgIds{KeyAlgId::kRsa2048,
                                                                 KeyAlgId::kRsa3072,
                                                                 KeyAlgId::kRsa4096,
                                                                 KeyAlgId::kEd25519,
                                                                 KeyAlgId::kSecp256R1,
                                                                 KeyAlgId::kCurve25519};
    TestIsValidAlgId(privateKeyAlgIds, [](auto algId) {
        return CryptoObjectTypeFromKeyAlgId(algId) == CryptoObjectType::kPrivateKey;
    });

    // kUndefined
    ASSERT_TRUE(CryptoObjectTypeFromKeyAlgId(kAlgIdUndefined) == CryptoObjectType::kUndefined);
}

TEST(AlgIdFuncs, KeySizeFromAlgId)
{
    const std::vector<ara::crypto::CryptoAlgId> size16{KeyAlgId::kAes128,
                                                       CtxAlgId::ECB_AES_128_PKCS7,
                                                       CtxAlgId::CBC_AES_128_PKCS7,
                                                       CtxAlgId::CTR_AES_128,
                                                       CtxAlgId::ECDH_256,
                                                       CtxAlgId::KEM_RSA_2048,
                                                       CtxAlgId::CMAC_AES_128,
                                                       CtxAlgId::GMAC_AES_128,
                                                       CtxAlgId::GCM_AES_128,
                                                       CtxAlgId::KEYWRAP_AES_128,
                                                       CtxAlgId::PBKDF2};
    TestIsValidAlgId(size16, [](auto algId) { return KeySizeFromAlgId(algId) == 16; });

    const std::vector<ara::crypto::CryptoAlgId> size24{KeyAlgId::kAes192,
                                                       CtxAlgId::ECB_AES_192_PKCS7,
                                                       CtxAlgId::CBC_AES_192_PKCS7,
                                                       CtxAlgId::CTR_AES_192,
                                                       CtxAlgId::CMAC_AES_192,
                                                       CtxAlgId::GMAC_AES_192,
                                                       CtxAlgId::GCM_AES_192,
                                                       CtxAlgId::KEYWRAP_AES_192};
    TestIsValidAlgId(size24, [](auto algId) { return KeySizeFromAlgId(algId) == 24; });

    const std::vector<ara::crypto::CryptoAlgId> size32{KeyAlgId::kAes256,
                                                       KeyAlgId::kEd25519,
                                                       KeyAlgId::kSecp256R1,
                                                       KeyAlgId::kCurve25519,
                                                       CtxAlgId::EDDSA_ED25519,
                                                       CtxAlgId::ECDSA_SECP256R1_SHA_256,
                                                       CtxAlgId::ECB_AES_256_PKCS7,
                                                       CtxAlgId::CBC_AES_256_PKCS7,
                                                       CtxAlgId::CTR_AES_256,
                                                       CtxAlgId::CMAC_AES_256,
                                                       CtxAlgId::GMAC_AES_256,
                                                       CtxAlgId::GCM_AES_256,
                                                       CtxAlgId::KEYWRAP_AES_256};
    TestIsValidAlgId(size32, [](auto algId) { return KeySizeFromAlgId(algId) == 32; });

    const std::vector<ara::crypto::CryptoAlgId> size256{
        KeyAlgId::kRsa2048,
        CtxAlgId::RSASSA_PSS_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048 /*,
        CtxAlgId::REC_RSA_2048*/};
    TestIsValidAlgId(size256, [](auto algId) { return KeySizeFromAlgId(algId) == 256; });

    const std::vector<ara::crypto::CryptoAlgId> size384{
        KeyAlgId::kRsa3072,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072 /*,
        CtxAlgId::REC_RSA_3072 */};
    TestIsValidAlgId(size384, [](auto algId) { return KeySizeFromAlgId(algId) == 384; });

    const std::vector<ara::crypto::CryptoAlgId> size512{
        KeyAlgId::kRsa4096,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096 /*,
        CtxAlgId::REC_RSA_4096 */};
    TestIsValidAlgId(size512, [](auto algId) { return KeySizeFromAlgId(algId) == 512; });
}

TEST(AlgIdFuncs, DigestSizeFromAlgId)
{
    const std::vector<ara::crypto::CryptoAlgId> size16{CtxAlgId::CMAC_AES_128,
                                                       CtxAlgId::GMAC_AES_128,
                                                       CtxAlgId::CMAC_AES_192,
                                                       CtxAlgId::GMAC_AES_192,
                                                       CtxAlgId::CMAC_AES_256,
                                                       CtxAlgId::GMAC_AES_256,
                                                       CtxAlgId::GCM_AES_128,
                                                       CtxAlgId::GCM_AES_192,
                                                       CtxAlgId::GCM_AES_256};
    TestIsValidAlgId(size16, [](auto algId) { return DigestSizeFromAlgId(algId) == 16; });

    const std::vector<ara::crypto::CryptoAlgId> size20{CtxAlgId::SHA_1};
    TestIsValidAlgId(size20, [](auto algId) { return DigestSizeFromAlgId(algId) == 20; });

    const std::vector<ara::crypto::CryptoAlgId> size28{CtxAlgId::SHA_224};
    TestIsValidAlgId(size28, [](auto algId) { return DigestSizeFromAlgId(algId) == 28; });

    const std::vector<ara::crypto::CryptoAlgId> size32{CtxAlgId::SHA_256};
    TestIsValidAlgId(size32, [](auto algId) { return DigestSizeFromAlgId(algId) == 32; });

    const std::vector<ara::crypto::CryptoAlgId> size48{CtxAlgId::SHA_384};
    TestIsValidAlgId(size48, [](auto algId) { return DigestSizeFromAlgId(algId) == 48; });

    const std::vector<ara::crypto::CryptoAlgId> size64{CtxAlgId::SHA_512};
    TestIsValidAlgId(size64, [](auto algId) { return DigestSizeFromAlgId(algId) == 64; });

    // size 0;
    ASSERT_EQ(DigestSizeFromAlgId(kAlgIdDefault), 0);
}

TEST(AlgIdFuncs, IvSizeFromAlgId)
{
    const std::vector<ara::crypto::CryptoAlgId> size0{CtxAlgId::SHA_1,
                                                      CtxAlgId::SHA_224,
                                                      CtxAlgId::SHA_256,
                                                      CtxAlgId::SHA_384,
                                                      CtxAlgId::SHA_512,
                                                      CtxAlgId::CMAC_AES_128,
                                                      CtxAlgId::CMAC_AES_192,
                                                      CtxAlgId::CMAC_AES_256};
    TestIsValidAlgId(size0, [](auto algId) { return IvSizeFromAlgId(algId) == 0; });

    const std::vector<ara::crypto::CryptoAlgId> size12{CtxAlgId::GMAC_AES_128,
                                                       CtxAlgId::GMAC_AES_192,
                                                       CtxAlgId::GMAC_AES_256};
    TestIsValidAlgId(size12, [](auto algId) { return IvSizeFromAlgId(algId) == 12; });

    const std::vector<ara::crypto::CryptoAlgId> sizeMax{CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096};
    TestIsValidAlgId(sizeMax, [](auto algId) {
        return IvSizeFromAlgId(algId) == std::numeric_limits<size_t>::max();
    });
}

TEST(AlgIdFuncs, SignatureSizeFromAlgId)
{
    const std::vector<ara::crypto::CryptoAlgId> size16{CtxAlgId::GMAC_AES_128,
                                                       CtxAlgId::CMAC_AES_128};
    TestIsValidAlgId(size16, [](auto algId) { return SignatureSizeFromAlgId(algId) == 16; });

    const std::vector<ara::crypto::CryptoAlgId> size24{CtxAlgId::GMAC_AES_192,
                                                       CtxAlgId::CMAC_AES_192};
    TestIsValidAlgId(size24, [](auto algId) { return SignatureSizeFromAlgId(algId) == 24; });

    const std::vector<ara::crypto::CryptoAlgId> size32{CtxAlgId::GMAC_AES_256,
                                                       CtxAlgId::CMAC_AES_256};
    TestIsValidAlgId(size32, [](auto algId) { return SignatureSizeFromAlgId(algId) == 32; });

    const std::vector<ara::crypto::CryptoAlgId> size256{
        CtxAlgId::RSASSA_PSS_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048};
    TestIsValidAlgId(size256, [](auto algId) { return SignatureSizeFromAlgId(algId) == 256; });

    const std::vector<ara::crypto::CryptoAlgId> size384{
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072};
    TestIsValidAlgId(size384, [](auto algId) { return SignatureSizeFromAlgId(algId) == 384; });

    const std::vector<ara::crypto::CryptoAlgId> size512{
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096};
    TestIsValidAlgId(size512, [](auto algId) { return SignatureSizeFromAlgId(algId) == 512; });

    const std::vector<ara::crypto::CryptoAlgId> size64{CtxAlgId::EDDSA_ED25519,
                                                       CtxAlgId::ECDSA_SECP256R1_SHA_256};
    TestIsValidAlgId(size64, [](auto algId) { return SignatureSizeFromAlgId(algId) == 64; });

    const std::vector<ara::crypto::CryptoAlgId> size0{CtxAlgId::ECB_AES_128_PKCS7};
    TestIsValidAlgId(size0, [](auto algId) { return SignatureSizeFromAlgId(algId) == 0; });
}

TEST(AlgIdFuncs, SeedSizeFromAlgId_IsValidKeyAlgId)
{
    ASSERT_EQ(SeedSizeFromAlgId(KeyAlgId::kAes128), 16);
}

TEST(AlgIdFuncs, SeedSizeFromAlgId_IsHashingCtxAlgId)
{
    ASSERT_EQ(SeedSizeFromAlgId(CtxAlgId::SHA_1), 20);
}

TEST(AlgIdFuncs, SeedSizeFromAlgId_IsValidSignatureAlgId)
{
    ASSERT_EQ(SeedSizeFromAlgId(CtxAlgId::GMAC_AES_128), 16);
}

TEST(AlgIdFuncs, SeedSizeFromAlgId)
{
    const std::vector<ara::crypto::CryptoAlgId> aes128{CtxAlgId::ECB_AES_128_PKCS7,
                                                       CtxAlgId::CBC_AES_128_PKCS7,
                                                       CtxAlgId::CTR_AES_128,
                                                       CtxAlgId::GCM_AES_128,
                                                       CtxAlgId::KEYWRAP_AES_128};
    TestIsValidAlgId(aes128, [](auto algId) { return SeedSizeFromAlgId(algId) == 16; });

    const std::vector<ara::crypto::CryptoAlgId> aes192{CtxAlgId::ECB_AES_192_PKCS7,
                                                       CtxAlgId::CBC_AES_192_PKCS7,
                                                       CtxAlgId::CTR_AES_192,
                                                       CtxAlgId::GCM_AES_192,
                                                       CtxAlgId::KEYWRAP_AES_192};
    TestIsValidAlgId(aes192, [](auto algId) { return SeedSizeFromAlgId(algId) == 24; });

    const std::vector<ara::crypto::CryptoAlgId> aes256{CtxAlgId::ECB_AES_256_PKCS7,
                                                       CtxAlgId::CBC_AES_256_PKCS7,
                                                       CtxAlgId::CTR_AES_256,
                                                       CtxAlgId::GCM_AES_256,
                                                       CtxAlgId::KEYWRAP_AES_256};

    TestIsValidAlgId(aes256, [](auto algId) { return SeedSizeFromAlgId(algId) == 32; });

    // size 0
    ASSERT_EQ(SeedSizeFromAlgId(kAlgIdDefault), 0);
}

TEST(AlgIdFuncs, IsSignAlgCompatibleWithHashAlgId)
{
    const std::vector<ara::crypto::CryptoAlgId> sha1{CtxAlgId::RSASSA_PSS_RSA_2048,
                                                     CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                                                     CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048,
                                                     CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048};
    TestIsValidAlgId(sha1, [](auto algId) {
        return IsSignAlgIdCompatibleWithHashAlgId(algId, CtxAlgId::SHA_1);
    });

    const std::vector<ara::crypto::CryptoAlgId> sha224{
        CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048};
    TestIsValidAlgId(sha224, [](auto algId) {
        return IsSignAlgIdCompatibleWithHashAlgId(algId, CtxAlgId::SHA_224);
    });

    const std::vector<ara::crypto::CryptoAlgId> sha256{CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048,
                                                       CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072,
                                                       CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096,
                                                       CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                                                       CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072,
                                                       CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096,
                                                       CtxAlgId::ECDSA_SECP256R1_SHA_256};
    TestIsValidAlgId(sha256, [](auto algId) {
        return IsSignAlgIdCompatibleWithHashAlgId(algId, CtxAlgId::SHA_256);
    });

    const std::vector<ara::crypto::CryptoAlgId> sha384{
        CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048};
    TestIsValidAlgId(sha384, [](auto algId) {
        return IsSignAlgIdCompatibleWithHashAlgId(algId, CtxAlgId::SHA_384);
    });

    const std::vector<ara::crypto::CryptoAlgId> sha512{CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048,
                                                       CtxAlgId::EDDSA_ED25519};
    TestIsValidAlgId(sha256, [](auto algId) {
        return IsSignAlgIdCompatibleWithHashAlgId(algId, CtxAlgId::SHA_256);
    });

    const std::vector<ara::crypto::CryptoAlgId> incompatibleAlgIds{CtxAlgId::SHA_1,
                                                                   CtxAlgId::SHA_224,
                                                                   CtxAlgId::SHA_256,
                                                                   CtxAlgId::SHA_384,
                                                                   CtxAlgId::SHA_512};
    TestIsValidAlgId(incompatibleAlgIds, [](auto algId) {
        return !IsSignAlgIdCompatibleWithHashAlgId(CtxAlgId::ECB_AES_128_PKCS7, algId);
    });
}

TEST(AlgIdFuncs, IsKeyAlgIdCompatibleWithCtxAlgId)
{
    // aes128
    const std::vector<ara::crypto::CryptoAlgId> aes128{CtxAlgId::CTR_AES_128,
                                                       CtxAlgId::CBC_AES_128_PKCS7,
                                                       CtxAlgId::GMAC_AES_128,
                                                       CtxAlgId::CMAC_AES_128,
                                                       CtxAlgId::GCM_AES_128,
                                                       CtxAlgId::ECB_AES_128_PKCS7,
                                                       CtxAlgId::KEYWRAP_AES_128,
                                                       CtxAlgId::SHE_LOAD_KEY};
    TestIsValidAlgId(aes128, [](auto algId) {
        return IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kAes128, algId);
    });

    const std::vector<ara::crypto::CryptoAlgId> incompatibleAes128{CtxAlgId::CTR_AES_192};
    TestIsValidAlgId(incompatibleAes128, [](auto algId) {
        return !IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kAes128, algId);
    });

    // aes192
    const std::vector<ara::crypto::CryptoAlgId> aes192{CtxAlgId::CTR_AES_192,
                                                       CtxAlgId::CBC_AES_192_PKCS7,
                                                       CtxAlgId::GMAC_AES_192,
                                                       CtxAlgId::CMAC_AES_192,
                                                       CtxAlgId::GCM_AES_192,
                                                       CtxAlgId::ECB_AES_192_PKCS7,
                                                       CtxAlgId::KEYWRAP_AES_192,
                                                       CtxAlgId::SHE_LOAD_KEY};
    TestIsValidAlgId(aes192, [](auto algId) {
        return IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kAes192, algId);
    });

    const std::vector<ara::crypto::CryptoAlgId> incompatibleAes192{CtxAlgId::CTR_AES_128};
    TestIsValidAlgId(incompatibleAes192, [](auto algId) {
        return !IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kAes192, algId);
    });

    // aes256
    const std::vector<ara::crypto::CryptoAlgId> aes256{CtxAlgId::CTR_AES_256,
                                                       CtxAlgId::CBC_AES_256_PKCS7,
                                                       CtxAlgId::GMAC_AES_256,
                                                       CtxAlgId::CMAC_AES_256,
                                                       CtxAlgId::GCM_AES_256,
                                                       CtxAlgId::ECB_AES_256_PKCS7,
                                                       CtxAlgId::KEYWRAP_AES_256,
                                                       CtxAlgId::SHE_LOAD_KEY};
    TestIsValidAlgId(aes256, [](auto algId) {
        return IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kAes256, algId);
    });

    const std::vector<ara::crypto::CryptoAlgId> incompatibleAes256{CtxAlgId::CTR_AES_128};
    TestIsValidAlgId(incompatibleAes256, [](auto algId) {
        return !IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kAes256, algId);
    });

    // rsa2048
    const std::vector<ara::crypto::CryptoAlgId> rsa2048{
        CtxAlgId::KEM_RSA_2048,
        CtxAlgId::KEM_RSA_2048_AES_128,
        CtxAlgId::RSASSA_PSS_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048,
        /* CtxAlgId::SIG_RSA_2048,
        CtxAlgId::REC_RSA_2048*/ };
    TestIsValidAlgId(rsa2048, [](auto algId) {
        return IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kRsa2048, algId);
    });

    const std::vector<ara::crypto::CryptoAlgId> incompatibleRsa2048{CtxAlgId::CTR_AES_128};
    TestIsValidAlgId(incompatibleRsa2048, [](auto algId) {
        return !IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kRsa2048, algId);
    });

    // rsa3072
    const std::vector<ara::crypto::CryptoAlgId> rsa3072{
        CtxAlgId::KEM_RSA_3072,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072,
        /*CtxAlgId::SIG_RSA_3072,
        CtxAlgId::REC_RSA_3072*/};
    TestIsValidAlgId(rsa3072, [](auto algId) {
        return IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kRsa3072, algId);
    });

    const std::vector<ara::crypto::CryptoAlgId> incompatibleRsa3072{CtxAlgId::CTR_AES_128};
    TestIsValidAlgId(incompatibleRsa3072, [](auto algId) {
        return !IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kRsa3072, algId);
    });

    // rsa4096
    const std::vector<ara::crypto::CryptoAlgId> rsa4096{
        CtxAlgId::KEM_RSA_4096,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096,
        /*CtxAlgId::SIG_RSA_4096,
        CtxAlgId::REC_RSA_4096*/};
    TestIsValidAlgId(rsa4096, [](auto algId) {
        return IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kRsa4096, algId);
    });

    const std::vector<ara::crypto::CryptoAlgId> incompatibleRsa4096{CtxAlgId::CTR_AES_128};
    TestIsValidAlgId(incompatibleRsa4096, [](auto algId) {
        return !IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kRsa4096, algId);
    });

    // ed25519
    const std::vector<ara::crypto::CryptoAlgId> ed25515{CtxAlgId::EDDSA_ED25519};
    TestIsValidAlgId(ed25515, [](auto algId) {
        return IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kEd25519, algId);
    });

    const std::vector<ara::crypto::CryptoAlgId> incompatibleEd25519{CtxAlgId::CTR_AES_128};
    TestIsValidAlgId(incompatibleEd25519, [](auto algId) {
        return !IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kEd25519, algId);
    });

    // secp256R1
    const std::vector<ara::crypto::CryptoAlgId> secp256R1{CtxAlgId::ECDSA_SECP256R1_SHA_256};
    TestIsValidAlgId(secp256R1, [](auto algId) {
        return IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kSecp256R1, algId);
    });

    const std::vector<ara::crypto::CryptoAlgId> incompatibleSecp256R1{CtxAlgId::CTR_AES_128};
    TestIsValidAlgId(incompatibleSecp256R1, [](auto algId) {
        return !IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kSecp256R1, algId);
    });

    // curve25519
    const std::vector<ara::crypto::CryptoAlgId> curve25519{CtxAlgId::ECDH_256};
    TestIsValidAlgId(curve25519, [](auto algId) {
        return IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kCurve25519, algId);
    });

    const std::vector<ara::crypto::CryptoAlgId> incompatibleCurve25519{CtxAlgId::CTR_AES_128};
    TestIsValidAlgId(incompatibleCurve25519, [](auto algId) {
        return !IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kCurve25519, algId);
    });

    // incompatible key
    ASSERT_FALSE(IsKeyAlgIdCompatibleWithCtxAlgId(KeyAlgId::kKeyAlgIdEnd, CtxAlgId::CTR_AES_128));
}

TEST(AlgIdFuncs, GetHashAlgIdFromAlgId)
{
    const std::vector<ara::crypto::CryptoAlgId> sha1{
        CtxAlgId::RSASSA_PSS_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
    };
    TestIsValidAlgId(sha1,
                     [](auto algId) { return GetHashAlgFromAlgId(algId) == CtxAlgId::SHA_1; });

    const std::vector<ara::crypto::CryptoAlgId> sha224{
        CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048,
    };
    TestIsValidAlgId(sha224,
                     [](auto algId) { return GetHashAlgFromAlgId(algId) == CtxAlgId::SHA_224; });

    const std::vector<ara::crypto::CryptoAlgId> sha256{
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096,
        CtxAlgId::ECDSA_SECP256R1_SHA_256,
    };
    TestIsValidAlgId(sha256,
                     [](auto algId) { return GetHashAlgFromAlgId(algId) == CtxAlgId::SHA_256; });

    const std::vector<ara::crypto::CryptoAlgId> sha384{
        CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048,
    };
    TestIsValidAlgId(sha384,
                     [](auto algId) { return GetHashAlgFromAlgId(algId) == CtxAlgId::SHA_384; });

    const std::vector<ara::crypto::CryptoAlgId> sha512{
        CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048,
        CtxAlgId::EDDSA_ED25519,
    };
    TestIsValidAlgId(sha512,
                     [](auto algId) { return GetHashAlgFromAlgId(algId) == CtxAlgId::SHA_512; });

    // kAlgIdDefault
    const std::vector<ara::crypto::CryptoAlgId> kdefault{
        CtxAlgId::ECB_AES_128_PKCS7,
    };
    TestIsValidAlgId(kdefault,
                     [](auto algId) { return GetHashAlgFromAlgId(algId) == kAlgIdDefault; });
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
