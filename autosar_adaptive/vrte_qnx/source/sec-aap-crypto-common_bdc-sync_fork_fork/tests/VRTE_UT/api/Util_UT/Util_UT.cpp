/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>
#include <unordered_map>

#include "AdaptiveCryptoUtils.hpp"
#include "AlgIdFuncs.hpp"

#include "UT_Utils.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
using namespace api::utils;

TEST(AdaptiveCryptoUtils, getKeyTypeFromCtxAlgId)
{
    const std::unordered_map<CryptoObjectType, std::vector<CryptoAlgId>> inputs{
        {
            CryptoObjectType::kSymmetricKey,
            {
                CtxAlgId::ECB_AES_128_PKCS7,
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
                CtxAlgId::AES_MP,
            },
        },
        {
            CryptoObjectType::kPrivateKey,
            {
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
                CtxAlgId::KEM_RSA_4096,
                /*
                CtxAlgId::SIG_RSA_2048,
                CtxAlgId::SIG_RSA_3072,
                CtxAlgId::SIG_RSA_4096,
                CtxAlgId::REC_RSA_2048,
                CtxAlgId::REC_RSA_3072,
                CtxAlgId::REC_RSA_4096,
                */
                CtxAlgId::ECDH_256,
                CtxAlgId::EDDSA_ED25519,
            },
        },
        {
            CryptoObjectType::kUndefined,
            {
                CtxAlgId::kCtxAlgIdStart,
            },
        },
    };
    for (const auto& input: inputs)
    {
        for (auto alg: input.second)
            ASSERT_EQ(CryptoObjectTypeFromCtxAlgId(alg), input.first);
    }
}

TEST(AdaptiveCryptoUtils, getKeyTypeFromKeyAlgId)
{
    const std::unordered_map<CryptoObjectType, std::vector<CryptoAlgId>> inputs{
        {
            CryptoObjectType::kSymmetricKey,
            {
                KeyAlgId::kAes128,
                KeyAlgId::kAes192,
                KeyAlgId::kAes256,
            },
        },
        {
            CryptoObjectType::kPrivateKey,
            {
                KeyAlgId::kRsa2048,
                KeyAlgId::kRsa3072,
                KeyAlgId::kRsa4096,
            },
        },
        {
            CryptoObjectType::kUndefined,
            {
                CtxAlgId::kCtxAlgIdStart,
            },
        },
    };
    for (const auto& input: inputs)
    {
        for (auto alg: input.second)
            ASSERT_EQ(CryptoObjectTypeFromKeyAlgId(alg), input.first);
    }
}

TEST(AdaptiveCryptoUtils, getKeySizeFromAlgId)

{   const size_t SYMM_KEY_SIZE_16{16U};

    const std::unordered_map<size_t, std::vector<CryptoAlgId>> inputs{
        {
            SYMM_KEY_SIZE_16,
            {
                KeyAlgId::kAes128,
                CtxAlgId::ECB_AES_128_PKCS7,
                CtxAlgId::CBC_AES_128_PKCS7,
                CtxAlgId::CTR_AES_128,
                CtxAlgId::ECDH_256,
                CtxAlgId::CMAC_AES_128,
                CtxAlgId::GMAC_AES_128,
                CtxAlgId::GCM_AES_128,
                CtxAlgId::KEYWRAP_AES_128,
                CtxAlgId::PBKDF2,
            },
        },
        {
            SYMM_KEY_SIZE_24,
            {
                KeyAlgId::kAes192,
                CtxAlgId::ECB_AES_192_PKCS7,
                CtxAlgId::CBC_AES_192_PKCS7,
                CtxAlgId::CTR_AES_192,
                CtxAlgId::CMAC_AES_192,
                CtxAlgId::GMAC_AES_192,
                CtxAlgId::GCM_AES_192,
                CtxAlgId::KEYWRAP_AES_192,
            },
        },
        {
            SYMM_KEY_SIZE_32,
            {
                KeyAlgId::kAes256,
                CtxAlgId::ECB_AES_256_PKCS7,
                CtxAlgId::CBC_AES_256_PKCS7,
                CtxAlgId::CTR_AES_256,
                CtxAlgId::CMAC_AES_256,
                CtxAlgId::GMAC_AES_256,
                CtxAlgId::GCM_AES_256,
                CtxAlgId::KEYWRAP_AES_256,
            },
        },
        {
            0,
            {
                CtxAlgId::kCtxAlgIdStart,
            },
        },

    };
    for (const auto& input: inputs)
    {
        for (auto alg: input.second)
            ASSERT_EQ(KeySizeFromAlgId(alg), input.first);
    }
}

TEST(AdaptiveCryptoUtils, DigestSizeFromAlgId)
{
    const std::unordered_map<CryptoAlgId, size_t> inputs{
        {CtxAlgId::SHA_1, 20},
        {CtxAlgId::SHA_224, 28},
        {CtxAlgId::SHA_256, 32},
        {CtxAlgId::SHA_384, 48},
        {CtxAlgId::SHA_512, 64},
        {CtxAlgId::kCtxAlgIdStart, 0},
    };
    for (const auto& input: inputs)
    {
        ASSERT_EQ(DigestSizeFromAlgId(input.first), input.second);
    }
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
