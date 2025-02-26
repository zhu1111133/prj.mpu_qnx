#ifndef CRYPTO_API_INC_UTIL_ALGIDFUNCS_HPP
#define CRYPTO_API_INC_UTIL_ALGIDFUNCS_HPP

#include "AlgId.hpp"
#include "base_id_types.h"
#include <limits>

namespace ara
{
namespace crypto
{
constexpr bool IsSymmetricKeyAlgId(CryptoAlgId id)
{
    if ((id == KeyAlgId::kAes128) || (id == KeyAlgId::kAes192) || (id == KeyAlgId::kAes256))
    {
        return true;
    }
    else
    {
        return false;
    }
}

constexpr bool IsPrivateKeyAlgId(CryptoAlgId id)
{
    if ((id == KeyAlgId::kRsa2048) || (id == KeyAlgId::kRsa3072) || (id == KeyAlgId::kRsa4096) ||
        (id == KeyAlgId::kEd25519) || (id == KeyAlgId::kSecp256R1) || (id == KeyAlgId::kCurve25519))
    {
        return true;
    }
    else
    {
        return false;
    }
}

constexpr bool IsRsaKeyAlgId(CryptoAlgId id)
{
    if ((id == KeyAlgId::kRsa2048) || (id == KeyAlgId::kRsa3072) || (id == KeyAlgId::kRsa4096))
    {
        return true;
    }
    else
    {
        return false;
    }
}

constexpr bool IsValidSignatureAlgId(CryptoAlgId id)
{
    return (IsDigitalSignatureCtxAlgId(id) || IsMessageAuthenticationCodeCtxAlgId(id) ||
            IsMessageRecoveryCtxAlgId(id) || IsSignatureEncodingCtxAlgId(id));
}

constexpr CryptoObjectType CryptoObjectTypeFromCtxAlgId(CryptoAlgId algId)
{
    CryptoObjectType ret = CryptoObjectType::kUndefined;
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
    case CtxAlgId::SIG_RSA_2048:
    case CtxAlgId::SIG_RSA_3072:
    case CtxAlgId::SIG_RSA_4096:
    case CtxAlgId::REC_RSA_2048:
    case CtxAlgId::REC_RSA_3072:
    case CtxAlgId::REC_RSA_4096:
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

constexpr CryptoObjectType CryptoObjectTypeFromKeyAlgId(CryptoAlgId algId)
{
    CryptoObjectType ret = CryptoObjectType::kUndefined;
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

// valid for Symmetric and Private keys, for Public keys a new function is needed
constexpr std::size_t KeySizeFromAlgId(CryptoAlgId algId)
{
    std::size_t ret = 0U;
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
    case CtxAlgId::REC_RSA_2048:
    {
        ret = 256U;
        break;
    }
    case KeyAlgId::kRsa3072:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072:
    case CtxAlgId::REC_RSA_3072:
    {
        ret = 384U;
        break;
    }
    case KeyAlgId::kRsa4096:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096:
    case CtxAlgId::REC_RSA_4096:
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

constexpr std::size_t DigestSizeFromAlgId(CryptoAlgId algId)
{
    std::size_t ret = 0U;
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
    {
        ret = 32U;
        break;
    }
    case CtxAlgId::SHA_384:
    case CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048:
    {
        ret = 48U;
        break;
    }
    case CtxAlgId::SHA_512:
    case CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048:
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

constexpr std::size_t IvSizeFromAlgId(ara::crypto::CryptoAlgId algId)
{
    std::size_t ret = 0U;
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

// based on IsValidSignatureAlgId
constexpr std::size_t SignatureSizeFromAlgId(CryptoAlgId algId)
{
    std::size_t ret = 0U;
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
    case CtxAlgId::SIG_RSA_2048:
    case CtxAlgId::REC_RSA_2048:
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
    case CtxAlgId::SIG_RSA_3072:
    case CtxAlgId::REC_RSA_3072:
    case CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072:
    case CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072:
    {
        ret = 384U;
        break;
    }
    case CtxAlgId::SIG_RSA_4096:
    case CtxAlgId::REC_RSA_4096:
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

    std::size_t ret = 0U;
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

constexpr bool IsSignAlgIdCompatibleWithHashAlgId(CryptoAlgId signAlgId, CryptoAlgId hashAlgId)
{
    bool ret = false;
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

constexpr bool IsContextCompatibleWithAes128Key(CryptoAlgId algId)
{
    if ((algId == CtxAlgId::CTR_AES_128) || (algId == CtxAlgId::CBC_AES_128_PKCS7) ||
        (algId == CtxAlgId::GMAC_AES_128) || (algId == CtxAlgId::CMAC_AES_128) ||
        (algId == CtxAlgId::GCM_AES_128) || (algId == CtxAlgId::ECB_AES_128_PKCS7) ||
        (algId == CtxAlgId::KEYWRAP_AES_128) || (algId == CtxAlgId::SHE_LOAD_KEY))
    {
        return true;
    }
    else
    {
        return false;
    }
}

constexpr bool IsContextCompatibleWithAes192Key(CryptoAlgId algId)
{
    if ((algId == CtxAlgId::CTR_AES_192) || (algId == CtxAlgId::CBC_AES_192_PKCS7) ||
        (algId == CtxAlgId::GMAC_AES_192) || (algId == CtxAlgId::CMAC_AES_192) ||
        (algId == CtxAlgId::GCM_AES_192) || (algId == CtxAlgId::ECB_AES_192_PKCS7) ||
        (algId == CtxAlgId::KEYWRAP_AES_192) || (algId == CtxAlgId::SHE_LOAD_KEY))
    {
        return true;
    }
    else
    {
        return false;
    }
}

constexpr bool IsContextCompatibleWithAes256Key(CryptoAlgId algId)
{
    if ((algId == CtxAlgId::CTR_AES_256) || (algId == CtxAlgId::CBC_AES_256_PKCS7) ||
        (algId == CtxAlgId::GMAC_AES_256) || (algId == CtxAlgId::CMAC_AES_256) ||
        (algId == CtxAlgId::GCM_AES_256) || (algId == CtxAlgId::ECB_AES_256_PKCS7) ||
        (algId == CtxAlgId::KEYWRAP_AES_256) || (algId == CtxAlgId::SHE_LOAD_KEY))
    {
        return true;
    }
    else
    {
        return false;
    }
}

constexpr bool IsContextCompatibleWithRsa2048Key(CryptoAlgId algId)
{
    if ((algId == CtxAlgId::KEM_RSA_2048) || (algId == CtxAlgId::KEM_RSA_2048_AES_128) ||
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
        (algId == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048) ||
        (algId == CtxAlgId::SIG_RSA_2048) || (algId == CtxAlgId::REC_RSA_2048))
    {
        return true;
    }
    else
    {
        return false;
    }
}

constexpr bool IsContextCompatibleWithRsa3072Key(CryptoAlgId algId)
{
    if ((algId == CtxAlgId::KEM_RSA_3072) || (algId == CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072) ||
        (algId == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072) ||
        (algId == CtxAlgId::SIG_RSA_3072) || (algId == CtxAlgId::REC_RSA_4096))
    {
        return true;
    }
    else
    {
        return false;
    }
}

constexpr bool IsContextCompatibleWithRsa4096Key(CryptoAlgId algId)
{
    if ((algId == CtxAlgId::KEM_RSA_4096) || (algId == CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096) ||
        (algId == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096) ||
        (algId == CtxAlgId::SIG_RSA_4096) || (algId == CtxAlgId::REC_RSA_4096))
    {
        return true;
    }
    else
    {
        return false;
    }
}

constexpr bool IsContextCompatibleWitEd25519Key(CryptoAlgId algId)
{
    if (algId == CtxAlgId::EDDSA_ED25519)
    {
        return true;
    }
    else
    {
        return false;
    }
}

constexpr bool IsContextCompatibleWithSecp256R1Key(CryptoAlgId algId)
{
    if (algId == CtxAlgId::ECDSA_SECP256R1_SHA_256)
    {
        return true;
    }
    else
    {
        return false;
    }
}

constexpr bool IsContextCompatibleWithCurve25519Key(CryptoAlgId algId)
{
    if (algId == CtxAlgId::ECDH_256)
    {
        return true;
    }
    else
    {
        return false;
    }
}

constexpr bool IsKeyAlgIdCompatibleWithCtxAlgId(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId)
{
    if (keyAlgId == KeyAlgId::kAes128)
    {
        return IsContextCompatibleWithAes128Key(ctxAlgId);
    }
    else if (keyAlgId == KeyAlgId::kAes192)
    {
        return IsContextCompatibleWithAes192Key(ctxAlgId);
    }
    else if (keyAlgId == KeyAlgId::kAes256)
    {
        return IsContextCompatibleWithAes256Key(ctxAlgId);
    }
    else if (keyAlgId == KeyAlgId::kRsa2048)
    {
        return IsContextCompatibleWithRsa2048Key(ctxAlgId);
    }
    else if (keyAlgId == KeyAlgId::kRsa3072)
    {
        return IsContextCompatibleWithRsa3072Key(ctxAlgId);
    }
    else if (keyAlgId == KeyAlgId::kRsa4096)
    {
        return IsContextCompatibleWithRsa4096Key(ctxAlgId);
    }
    else if (keyAlgId == KeyAlgId::kEd25519)
    {
        return IsContextCompatibleWitEd25519Key(ctxAlgId);
    }
    else if (keyAlgId == KeyAlgId::kSecp256R1)
    {
        return IsContextCompatibleWithSecp256R1Key(ctxAlgId);
    }
    else if (keyAlgId == KeyAlgId::kCurve25519)
    {
        return IsContextCompatibleWithCurve25519Key(ctxAlgId);
    }
    else
    {
        return false;
    }
}

inline CryptoAlgId GetHashAlgFromAlgId(CryptoAlgId algId)
{
    CryptoAlgId ret = ara::crypto::kAlgIdDefault;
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

} // namespace crypto
} // namespace ara

#endif
