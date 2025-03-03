/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_INC_UTIL_ALGIDFUNCS_HPP
#define CRYPTO_API_INC_UTIL_ALGIDFUNCS_HPP

#include <limits>

#include "AlgId.hpp"
#include "base_id_types.h"

namespace ara
{
namespace crypto
{
/// @brief Verifies if the algorithm ID is for a symmetric key
constexpr bool IsSymmetricKeyAlgId(CryptoAlgId id)
{
    return ((id == KeyAlgId::kAes128) || (id == KeyAlgId::kAes192) || (id == KeyAlgId::kAes256));
}

/// @brief Verifies if the algorithm ID is for a private key
constexpr bool IsPrivateKeyAlgId(CryptoAlgId id)
{
    return ((id == KeyAlgId::kRsa2048) || (id == KeyAlgId::kRsa3072) ||
            (id == KeyAlgId::kRsa4096) || (id == KeyAlgId::kEd25519) ||
            (id == KeyAlgId::kSecp256R1) || (id == KeyAlgId::kCurve25519));
}

/// @brief Verifies if the algorithm ID is an asymmetric cryptography algorithm
constexpr bool IsRsaKeyAlgId(CryptoAlgId id)
{
    return ((id == KeyAlgId::kRsa2048) || (id == KeyAlgId::kRsa3072) || (id == KeyAlgId::kRsa4096));
}

/// @brief Verifies if the algorithm ID is signature valid
constexpr bool IsValidSignatureAlgId(CryptoAlgId id)
{
    return (IsDigitalSignatureCtxAlgId(id) || IsMessageAuthenticationCodeCtxAlgId(id) ||
            IsMessageRecoveryCtxAlgId(id) || IsSignatureEncodingCtxAlgId(id));
}

/// @brief Returns the crypto object type based on the context cryptography algorithm
// clang-format off
// RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
// clang-format on
constexpr CryptoObjectType CryptoObjectTypeFromCtxAlgId(CryptoAlgId algId)
{
    CryptoObjectType ret{CryptoObjectType::kUndefined};
    switch (algId)
    {
    case CtxAlgId::ECB_AES_128_PKCS7:
    case CtxAlgId::ECB_AES_192_PKCS7:
    case CtxAlgId::ECB_AES_256_PKCS7:
    case CtxAlgId::CBC_AES_128_PKCS7:
    case CtxAlgId::CBC_AES_192_PKCS7:
    case CtxAlgId::CBC_AES_256_PKCS7:
    case CtxAlgId::CTR_AES_128:
    case CtxAlgId::CTR_AES_192:
    case CtxAlgId::CTR_AES_256:
    case CtxAlgId::GMAC_AES_128:
    case CtxAlgId::GMAC_AES_192:
    case CtxAlgId::GMAC_AES_256:
    case CtxAlgId::GCM_AES_128:
    case CtxAlgId::GCM_AES_192:
    case CtxAlgId::GCM_AES_256:
    case CtxAlgId::CMAC_AES_128:
    case CtxAlgId::CMAC_AES_192:
    case CtxAlgId::CMAC_AES_256:
    case CtxAlgId::KEYWRAP_AES_128:
    case CtxAlgId::KEYWRAP_AES_192:
    case CtxAlgId::KEYWRAP_AES_256:
    case CtxAlgId::PBKDF2:
    case CtxAlgId::AES_MP:
    {
        ret = CryptoObjectType::kSymmetricKey;
        break;
    }
    case CtxAlgId::RSASSA_PSS_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096:
    case CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048:
    case CtxAlgId::KEM_RSA_2048:
    case CtxAlgId::KEM_RSA_3072:
    case CtxAlgId::KEM_RSA_4096:
    // case CtxAlgId::SIG_RSA_2048:
    // case CtxAlgId::SIG_RSA_3072:
    // case CtxAlgId::SIG_RSA_4096:
    // case CtxAlgId::REC_RSA_2048:
    // case CtxAlgId::REC_RSA_3072:
    // case CtxAlgId::REC_RSA_4096:
    case CtxAlgId::ECDH_256:
    case CtxAlgId::EDDSA_ED25519:
    {
        ret = CryptoObjectType::kPrivateKey;
        break;
    }
    default:
    {
        ret = CryptoObjectType::kUndefined;
        break;
    }
    }
    return ret;
}

/// @brief Returns the crypto object type based on the key cryptography algorithm
constexpr CryptoObjectType CryptoObjectTypeFromKeyAlgId(CryptoAlgId algId)
{
    CryptoObjectType ret{CryptoObjectType::kUndefined};
    switch (algId)
    {
    case KeyAlgId::kAes128:
    case KeyAlgId::kAes192:
    case KeyAlgId::kAes256:
    {
        ret = CryptoObjectType::kSymmetricKey;
        break;
    }
    case KeyAlgId::kRsa2048:
    case KeyAlgId::kRsa3072:
    case KeyAlgId::kRsa4096:
    case KeyAlgId::kEd25519:
    case KeyAlgId::kSecp256R1:
    case KeyAlgId::kCurve25519:
    {
        ret = CryptoObjectType::kPrivateKey;
        break;
    }
    default:
    {
        ret = CryptoObjectType::kUndefined;
        break;
    }
    }
    return ret;
}

constexpr CryptoObjectType CryptoObjectTypeFromAlgId(CryptoAlgId algId)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto result = CryptoObjectTypeFromKeyAlgId(algId);
    if (result != CryptoObjectType::kUndefined)
    {
        return result;
    }
    return CryptoObjectTypeFromCtxAlgId(algId);
}

/// @brief Returns the key size based on the cryptography algorithm
// valid for Symmetric and Private keys, for Public keys a new function is needed
// clang-format off
// RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
// clang-format on
constexpr std::size_t KeySizeFromAlgId(CryptoAlgId algId)
{
    std::size_t ret{0U};
    switch (algId)
    {
    case KeyAlgId::kAes128:
    case CtxAlgId::ECB_AES_128_PKCS7:
    case CtxAlgId::CBC_AES_128_PKCS7:
    case CtxAlgId::CTR_AES_128:
    case CtxAlgId::ECDH_256:
    case CtxAlgId::KEM_RSA_2048:
    case CtxAlgId::CMAC_AES_128:
    case CtxAlgId::GMAC_AES_128:
    case CtxAlgId::GCM_AES_128:
    case CtxAlgId::KEYWRAP_AES_128:
    case CtxAlgId::PBKDF2:
    {
        ret = 16U;
        break;
    }
    case KeyAlgId::kAes192:
    case CtxAlgId::ECB_AES_192_PKCS7:
    case CtxAlgId::CBC_AES_192_PKCS7:
    case CtxAlgId::CTR_AES_192:
    case CtxAlgId::CMAC_AES_192:
    case CtxAlgId::GMAC_AES_192:
    case CtxAlgId::GCM_AES_192:
    case CtxAlgId::KEYWRAP_AES_192:
    {
        ret = 24U;
        break;
    }
    case KeyAlgId::kAes256:
    case KeyAlgId::kEd25519:
    case KeyAlgId::kSecp256R1:
    case KeyAlgId::kCurve25519:
    case CtxAlgId::ECB_AES_256_PKCS7:
    case CtxAlgId::CBC_AES_256_PKCS7:
    case CtxAlgId::CTR_AES_256:
    case CtxAlgId::CMAC_AES_256:
    case CtxAlgId::GMAC_AES_256:
    case CtxAlgId::GCM_AES_256:
    case CtxAlgId::KEYWRAP_AES_256:
    case CtxAlgId::EDDSA_ED25519:
    case CtxAlgId::ECDSA_SECP256R1_SHA_256:
    {
        ret = 32U;
        break;
    }
    case KeyAlgId::kRsa2048:
    case CtxAlgId::RSASSA_PSS_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048:
    case CtxAlgId::ENC_RSA_2048_PKCS1_v1_5:
    case CtxAlgId::DEC_RSA_2048_PKCS1_v1_5:
    case CtxAlgId::ENC_RSA_2048:
    case CtxAlgId::DEC_RSA_2048:
        // case CtxAlgId::REC_RSA_2048:
        {
            ret = 256U;
            break;
        }
    case KeyAlgId::kRsa3072:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072:
        // case CtxAlgId::REC_RSA_3072:
        {
            ret = 384U;
            break;
        }
    case KeyAlgId::kRsa4096:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096:
        // case CtxAlgId::REC_RSA_4096:
        {
            ret = 512U;
            break;
        }
    default:
    {
        ret = 0U;
        break;
    }
    }
    return ret;
}

/// @brief Returns the digest size based on the cryptography algorithm
// clang-format off
// RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
// clang-format on
constexpr std::size_t DigestSizeFromAlgId(CryptoAlgId algId)
{
    std::size_t ret{0U};
    switch (algId)
    {
    case CtxAlgId::CMAC_AES_128:
    case CtxAlgId::GMAC_AES_128:
    case CtxAlgId::CMAC_AES_192:
    case CtxAlgId::GMAC_AES_192:
    case CtxAlgId::CMAC_AES_256:
    case CtxAlgId::GMAC_AES_256:
    case CtxAlgId::GCM_AES_128:
    case CtxAlgId::GCM_AES_192:
    case CtxAlgId::GCM_AES_256:
    {
        ret = 16U;
        break;
    }
    case CtxAlgId::SHA_1:
    case CtxAlgId::RSASSA_PSS_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048:
    case CtxAlgId::HMAC_SHA_1:
    {
        ret = 20U;
        break;
    }
    case CtxAlgId::SHA_224:
    case CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048:
    {
        ret = 28U;
        break;
    }
    case CtxAlgId::SHA_256:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096:
    case CtxAlgId::ECDSA_SECP256R1_SHA_256:
    case CtxAlgId::HMAC_SHA_256:
    {
        ret = 32U;
        break;
    }
    case CtxAlgId::SHA_384:
    case CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048:
    case CtxAlgId::HMAC_SHA_384:
    {
        ret = 48U;
        break;
    }
    case CtxAlgId::SHA_512:
    case CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048:
    case CtxAlgId::EDDSA_ED25519:
    case CtxAlgId::HMAC_SHA_512:
    {
        ret = 64U;
        break;
    }
    default:
    {
        ret = 0U;
        break;
    }
    }
    return ret;
}

/// @brief Returns the IV size based on the cryptography algorithm
// clang-format off
// RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
// clang-format on
constexpr std::size_t IvSizeFromAlgId(ara::crypto::CryptoAlgId algId)
{
    std::size_t ret{0U};
    switch (algId)
    {
    case CtxAlgId::SHA_1:
    case CtxAlgId::SHA_224:
    case CtxAlgId::SHA_256:
    case CtxAlgId::SHA_384:
    case CtxAlgId::SHA_512:
    case CtxAlgId::CMAC_AES_128:
    case CtxAlgId::CMAC_AES_192:
    case CtxAlgId::CMAC_AES_256:
    case CtxAlgId::HMAC_SHA_1:
    case CtxAlgId::HMAC_SHA_256:
    case CtxAlgId::HMAC_SHA_384:
    case CtxAlgId::HMAC_SHA_512:
    {
        ret = 0U;
        break;
    }
    case CtxAlgId::GMAC_AES_128:
    case CtxAlgId::GMAC_AES_192:
    case CtxAlgId::GMAC_AES_256:
    {
        ret = 12U;
        break;
    }
    default:
    {
        ret = std::numeric_limits<size_t>::max();
        break;
    }
    }
    return ret;
}

/// @brief Returns the signature size based on the cryptography algorithm
// based on IsValidSignatureAlgId
// clang-format off
// RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
// clang-format on
constexpr std::size_t SignatureSizeFromAlgId(CryptoAlgId algId)
{
    std::size_t ret{0U};
    switch (algId)
    {
    case CtxAlgId::GMAC_AES_128:
    case CtxAlgId::CMAC_AES_128:
    {
        ret = 16U;
        break;
    }
    case CtxAlgId::GMAC_AES_192:
    case CtxAlgId::CMAC_AES_192:
    {
        ret = 24U;
        break;
    }
    case CtxAlgId::GMAC_AES_256:
    case CtxAlgId::CMAC_AES_256:
    {
        ret = 32U;
        break;
    }
    // case CtxAlgId::SIG_RSA_2048:
    // case CtxAlgId::REC_RSA_2048:
    case CtxAlgId::RSASSA_PSS_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048:
    {
        ret = 256U;
        break;
    }
    // case CtxAlgId::SIG_RSA_3072:
    // case CtxAlgId::REC_RSA_3072:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072:
    {
        ret = 384U;
        break;
    }
    // case CtxAlgId::SIG_RSA_4096:
    // case CtxAlgId::REC_RSA_4096:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096:
    {
        ret = 512U;
        break;
    }
    case CtxAlgId::EDDSA_ED25519:
    case CtxAlgId::ECDSA_SECP256R1_SHA_256:
    {
        ret = 64U;
        break;
    }
    default:
    {
        ret = 0U;
        break;
    }
    }
    return ret;
}

/// @brief Returns the seed size based on the cryptography algorithm
// clang-format off
// RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
// clang-format on
constexpr std::size_t SeedSizeFromAlgId(CryptoAlgId algId)
{
    if (IsValidKeyAlgId(algId))
    {
        return KeySizeFromAlgId(algId);
    }
    if (IsHashingCtxAlgId(algId))
    {
        return DigestSizeFromAlgId(algId);
    }
    if (IsValidSignatureAlgId(algId))
    {
        return SignatureSizeFromAlgId(algId);
    }
    std::size_t ret{0U};
    switch (algId)
    {
    case CtxAlgId::ECB_AES_128_PKCS7:
    case CtxAlgId::CBC_AES_128_PKCS7:
    case CtxAlgId::CTR_AES_128:
    case CtxAlgId::GCM_AES_128:
    case CtxAlgId::KEYWRAP_AES_128:
    {
        ret = 16U;
        break;
    }
    case CtxAlgId::ECB_AES_192_PKCS7:
    case CtxAlgId::CBC_AES_192_PKCS7:
    case CtxAlgId::CTR_AES_192:
    case CtxAlgId::GCM_AES_192:
    case CtxAlgId::KEYWRAP_AES_192:
    {
        ret = 24U;
        break;
    }
    case CtxAlgId::ECB_AES_256_PKCS7:
    case CtxAlgId::CBC_AES_256_PKCS7:
    case CtxAlgId::CTR_AES_256:
    case CtxAlgId::GCM_AES_256:
    case CtxAlgId::KEYWRAP_AES_256:
    {
        ret = 32U;
        break;
    }
    default:
    {
        ret = 0U;
        break;
    }
    }
    return ret;
}

/// @brief Verifies the compatibility between signature algId and hash algId
// clang-format off
// RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
// clang-format on
constexpr bool IsSignAlgIdCompatibleWithHashAlgId(CryptoAlgId signAlgId, CryptoAlgId hashAlgId)
{
    bool ret{false};
    switch (signAlgId)
    {
    case CtxAlgId::RSASSA_PSS_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048:
    {
        ret = (hashAlgId == CtxAlgId::SHA_1);
        break;
    }
    case CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048:
    {
        ret = (hashAlgId == CtxAlgId::SHA_224);
        break;
    }
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096:
    {
        ret = (hashAlgId == CtxAlgId::SHA_256);
        break;
    }
    case CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048:
    {
        ret = (hashAlgId == CtxAlgId::SHA_384);
        break;
    }
    case CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048:
    {
        ret = (hashAlgId == CtxAlgId::SHA_512);
        break;
    }
    case CtxAlgId::EDDSA_ED25519:
    {
        ret = (hashAlgId == CtxAlgId::SHA_512);
        break;
    }
    case CtxAlgId::ECDSA_SECP256R1_SHA_256:
    {
        ret = (hashAlgId == CtxAlgId::SHA_256);
        break;
    }
    default:
        ret = false;
        break;
    }
    return ret;
}

/// @brief Verifies the compatibility between context algId and symmetric key size of 128 bits algId
constexpr bool IsContextCompatibleWithAes128Key(CryptoAlgId algId)
{
    return ((algId == CtxAlgId::CTR_AES_128) || (algId == CtxAlgId::CBC_AES_128_PKCS7) ||
            (algId == CtxAlgId::GMAC_AES_128) || (algId == CtxAlgId::CMAC_AES_128) ||
            (algId == CtxAlgId::GCM_AES_128) || (algId == CtxAlgId::ECB_AES_128_PKCS7) ||
            (algId == CtxAlgId::KEYWRAP_AES_128) || (algId == CtxAlgId::SHE_LOAD_KEY) ||
            (algId == CtxAlgId::HMAC_SHA_1) || (algId == CtxAlgId::HMAC_SHA_256) ||
            (algId == CtxAlgId::HMAC_SHA_384) || (algId == CtxAlgId::HMAC_SHA_512));
}

/// @brief Verifies the compatibility between context algId and symmetric key size of 192 bits algId
constexpr bool IsContextCompatibleWithAes192Key(CryptoAlgId algId)
{
    return ((algId == CtxAlgId::CTR_AES_192) || (algId == CtxAlgId::CBC_AES_192_PKCS7) ||
            (algId == CtxAlgId::GMAC_AES_192) || (algId == CtxAlgId::CMAC_AES_192) ||
            (algId == CtxAlgId::GCM_AES_192) || (algId == CtxAlgId::ECB_AES_192_PKCS7) ||
            (algId == CtxAlgId::KEYWRAP_AES_192) || (algId == CtxAlgId::SHE_LOAD_KEY) ||
            (algId == CtxAlgId::HMAC_SHA_1) || (algId == CtxAlgId::HMAC_SHA_256) ||
            (algId == CtxAlgId::HMAC_SHA_384) || (algId == CtxAlgId::HMAC_SHA_512));
}

/// @brief Verifies the compatibility between context algId and symmetric key size of 256 bits algId
constexpr bool IsContextCompatibleWithAes256Key(CryptoAlgId algId)
{
    return ((algId == CtxAlgId::CTR_AES_256) || (algId == CtxAlgId::CBC_AES_256_PKCS7) ||
            (algId == CtxAlgId::GMAC_AES_256) || (algId == CtxAlgId::CMAC_AES_256) ||
            (algId == CtxAlgId::GCM_AES_256) || (algId == CtxAlgId::ECB_AES_256_PKCS7) ||
            (algId == CtxAlgId::KEYWRAP_AES_256) || (algId == CtxAlgId::SHE_LOAD_KEY) ||
            (algId == CtxAlgId::HMAC_SHA_1) || (algId == CtxAlgId::HMAC_SHA_256) ||
            (algId == CtxAlgId::HMAC_SHA_384) || (algId == CtxAlgId::HMAC_SHA_512));
}

/// @brief Verifies the compatibility between context algId and the 2048 bit RSA key (used for
/// asymmetric cryptography) algId
constexpr bool IsContextCompatibleWithRsa2048Key(CryptoAlgId algId)
{
    return ((algId == CtxAlgId::KEM_RSA_2048) || (algId == CtxAlgId::KEM_RSA_2048_AES_128) ||
            (algId == CtxAlgId::RSASSA_PSS_RSA_2048) ||
            (algId == CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048) ||
            (algId == CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048) ||
            (algId == CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048) ||
            (algId == CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048) ||
            (algId == CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048) ||
            (algId == CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048) ||
            (algId == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048) ||
            (algId == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048) ||
            (algId == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048) ||
            (algId == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048) ||
            (algId == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048) /*||
            (algId == CtxAlgId::SIG_RSA_2048) || (algId == CtxAlgId::REC_RSA_2048)*/ );
}

/// @brief Verifies the compatibility between context algId and the 3072 bit RSA key (used for
/// asymmetric cryptography) algId
constexpr bool IsContextCompatibleWithRsa3072Key(CryptoAlgId algId)
{
    return ((algId == CtxAlgId::KEM_RSA_3072) || (algId == CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072) ||
            (algId == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072) /*||
            (algId == CtxAlgId::SIG_RSA_3072) || (algId == CtxAlgId::REC_RSA_3072)*/);
}

/// @brief Verifies the compatibility between context algId and the 4096 bit RSA key (used for
/// asymmetric cryptography) algId
constexpr bool IsContextCompatibleWithRsa4096Key(CryptoAlgId algId)
{
    return ((algId == CtxAlgId::KEM_RSA_4096) || (algId == CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096) ||
            (algId == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096) /*||
            (algId == CtxAlgId::SIG_RSA_4096) || (algId == CtxAlgId::REC_RSA_4096)*/);
}

/// @brief Verifies the compatibility between context algId and the digital signature algorithm
/// Ed25519
constexpr bool IsContextCompatibleWitEd25519Key(CryptoAlgId algId)
{
    return (algId == CtxAlgId::EDDSA_ED25519);
}

/// @brief Verifies the compatibility between context algId and ecdsa spec256r1 key algId
constexpr bool IsContextCompatibleWithSecp256R1Key(CryptoAlgId algId)
{
    return (algId == CtxAlgId::ECDSA_SECP256R1_SHA_256);
}

/// @brief Verifies the compatibility between context algId and Curve25519 key algId
constexpr bool IsContextCompatibleWithCurve25519Key(CryptoAlgId algId)
{
    return (algId == CtxAlgId::ECDH_256);
}

/// @brief Verifies the compatibility between context algId and key algId
constexpr bool IsKeyAlgIdCompatibleWithCtxAlgId(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId)
{
    if (keyAlgId == KeyAlgId::kAes128)
    {
        return IsContextCompatibleWithAes128Key(ctxAlgId);
    }
    if (keyAlgId == KeyAlgId::kAes192)
    {
        return IsContextCompatibleWithAes192Key(ctxAlgId);
    }
    if (keyAlgId == KeyAlgId::kAes256)
    {
        return IsContextCompatibleWithAes256Key(ctxAlgId);
    }
    if (keyAlgId == KeyAlgId::kRsa2048)
    {
        return IsContextCompatibleWithRsa2048Key(ctxAlgId);
    }
    if (keyAlgId == KeyAlgId::kRsa3072)
    {
        return IsContextCompatibleWithRsa3072Key(ctxAlgId);
    }
    if (keyAlgId == KeyAlgId::kRsa4096)
    {
        return IsContextCompatibleWithRsa4096Key(ctxAlgId);
    }
    if (keyAlgId == KeyAlgId::kEd25519)
    {
        return IsContextCompatibleWitEd25519Key(ctxAlgId);
    }
    if (keyAlgId == KeyAlgId::kSecp256R1)
    {
        return IsContextCompatibleWithSecp256R1Key(ctxAlgId);
    }
    if (keyAlgId == KeyAlgId::kCurve25519)
    {
        return IsContextCompatibleWithCurve25519Key(ctxAlgId);
    }
    return false;
}

/// @brief Returns the right hash algId for every context algId
// clang-format off
// RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
// clang-format on
inline CryptoAlgId GetHashAlgFromAlgId(CryptoAlgId algId)
{
    CryptoAlgId ret{ara::crypto::kAlgIdDefault};
    switch (algId)
    {
    case CtxAlgId::RSASSA_PSS_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048:
    {
        ret = CtxAlgId::SHA_1;
        break;
    }
    case CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048:
    {
        ret = CtxAlgId::SHA_224;
        break;
    }
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096:
    case CtxAlgId::ECDSA_SECP256R1_SHA_256:
    {
        ret = CtxAlgId::SHA_256;
        break;
    }
    case CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048:
    {
        ret = CtxAlgId::SHA_384;
        break;
    }
    case CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048:
    {
        ret = CtxAlgId::SHA_512;
        break;
    }
    case CtxAlgId::EDDSA_ED25519:
    {
        ret = CtxAlgId::SHA_512;
        break;
    }
    default:
    {
        ret = ara::crypto::kAlgIdDefault;
        break;
    }
    }
    return ret;
}

constexpr bool IsKeyDerivationFunctionAESMP(CryptoAlgId id)
{
    return (id == CtxAlgId::AES_MP);
}

constexpr bool IsKeyDerivationFunctionPBKDF2(CryptoAlgId id)
{
    return (id == CtxAlgId::PBKDF2) || (id == CtxAlgId::PBKDF2_SHA_1) ||
           (id == CtxAlgId::PBKDF2_SHA_224) || (id == CtxAlgId::PBKDF2_SHA_256) ||
           (id == CtxAlgId::PBKDF2_SHA_384) || (id == CtxAlgId::PBKDF2_SHA_512) ||
           (id == CtxAlgId::PBKDF2_MD5);
}

constexpr bool IsKeyDerivationFunctionHKDF(CryptoAlgId id)
{
    return (id == CtxAlgId::HKDF_SHA_1) || (id == CtxAlgId::HKDF_SHA_224) ||
           (id == CtxAlgId::HKDF_SHA_256) || (id == CtxAlgId::HKDF_SHA_384) ||
           (id == CtxAlgId::HKDF_SHA_512) || (id == CtxAlgId::HKDF_SHA3_224) ||
           (id == CtxAlgId::HKDF_SHA3_256) || (id == CtxAlgId::HKDF_SHA3_384) ||
           (id == CtxAlgId::HKDF_SHA3_512);
}

} // namespace crypto
} // namespace ara

#endif
