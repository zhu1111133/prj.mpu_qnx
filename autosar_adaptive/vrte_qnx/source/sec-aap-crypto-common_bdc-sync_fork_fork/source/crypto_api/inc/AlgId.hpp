/// @copyright 2022 DENSO CORPORATION. All rights reserved.

// GENERATED FILE, DO NOT EDIT!

#ifndef CRYPTO_API_INC_ALGID_HPP
#define CRYPTO_API_INC_ALGID_HPP

#include <cstddef>
#include <cstdint>

#include "ara/crypto/common/base_id_types.h"

namespace ara
{
namespace crypto
{

namespace KeyAlgId
{

// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kKeyAlgIdStart {0U} ;
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kAes128 { 1U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kAes192 { 2U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kAes256 { 3U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kRsa2048 { 4U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kRsa3072 { 5U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kRsa4096 { 6U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kEd25519 { 7U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kSecp256R1 { 8U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kCurve25519 { 9U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kKeyAlgIdEnd { 10U };

// clang-format on

} // namespace KeyAlgId

namespace CtxAlgId
{

// CtxAlgId constants start where the KeyAlgId ends to avoid duplicates

// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kCtxAlgIdStart  {KeyAlgId::kKeyAlgIdEnd};

// BlockCipher
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId ECB_AES_128_PKCS7 { 11U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId ECB_AES_192_PKCS7 { 12U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId ECB_AES_256_PKCS7 { 13U };

// StreamCipher
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId CBC_AES_128_PKCS7 { 14U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId CBC_AES_192_PKCS7 { 15U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId CBC_AES_256_PKCS7 { 16U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId CTR_AES_128 { 17U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId CTR_AES_192 { 18U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId CTR_AES_256 { 19U };

// MessageAuthenticationCode
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId GMAC_AES_128 { 20U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId GMAC_AES_192 { 21U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId GMAC_AES_256 { 22U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId CMAC_AES_128 { 23U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId CMAC_AES_192 { 24U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId CMAC_AES_256 { 25U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId HMAC_SHA_1 { 26U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId HMAC_SHA_256 { 27U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId HMAC_SHA_384 { 28U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId HMAC_SHA_512 { 29U };

// AuthCipher
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId GCM_AES_128 { 30U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId GCM_AES_192 { 31U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId GCM_AES_256 { 32U };

// DigitalSignature
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PSS_RSA_2048 { 33U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PSS_SHA_1_RSA_2048 { 34U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PSS_SHA_224_RSA_2048 { 35U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PSS_SHA_256_RSA_2048 { 36U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PSS_SHA_384_RSA_2048 { 37U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PSS_SHA_512_RSA_2048 { 38U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_RSA_2048 { 39U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_SHA_1_RSA_2048 { 40U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_SHA_224_RSA_2048 { 41U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_SHA_256_RSA_2048 { 42U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_SHA_384_RSA_2048 { 43U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_SHA_512_RSA_2048 { 44U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PSS_SHA_256_RSA_3072 { 45U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_SHA_256_RSA_3072 { 46U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PSS_SHA_256_RSA_4096 { 47U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_SHA_256_RSA_4096 { 48U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId EDDSA_ED25519 { 49U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId ECDSA_SECP256R1_SHA_256 { 50U };

// RandomNumberGenerator
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RNG_LOCAL { 51U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId RNG_GLOBAL { 52U };

// Hashing
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId SHA_1 { 53U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId SHA_224 { 54U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId SHA_256 { 55U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId SHA_384 { 56U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId SHA_512 { 57U };

// KeyDerivationFunction
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId PBKDF2 { 58U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId PBKDF2_SHA_1 { 59U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId PBKDF2_SHA_224 { 60U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId PBKDF2_SHA_256 { 61U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId PBKDF2_SHA_384 { 62U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId PBKDF2_SHA_512 { 63U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId PBKDF2_MD5 { 64U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId AES_MP { 65U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId HKDF_SHA_1 { 66U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId HKDF_SHA_224 { 67U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId HKDF_SHA_256 { 68U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId HKDF_SHA_384 { 69U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId HKDF_SHA_512 { 70U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId HKDF_SHA3_224 { 71U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId HKDF_SHA3_256 { 72U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId HKDF_SHA3_384 { 73U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId HKDF_SHA3_512 { 74U };

// KeyWrapping
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId KEYWRAP_AES_128 { 75U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId KEYWRAP_AES_192 { 76U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId KEYWRAP_AES_256 { 77U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId SHE_LOAD_KEY { 78U };

// KeyAgreement
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId ECDH_256 { 79U };

// KeyEncapsulationMechanism
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId KEM_RSA_2048 { 80U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId KEM_RSA_3072 { 81U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId KEM_RSA_4096 { 82U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId KEM_RSA_2048_AES_128 { 83U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId KEM_RSA_2048_AES_192 { 84U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId KEM_RSA_2048_AES_256 { 85U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId KEM_RSA_2048_AES_128_KDF2_SHA_256 { 86U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId KEM_RSA_2048_AES_192_KDF2_SHA_256 { 87U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId KEM_RSA_2048_AES_256_KDF2_SHA_256 { 88U };

// SignatureEncoding

// MessageRecovery

// AsymmetricEncryption
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId ENC_RSA_2048 { 89U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId ENC_RSA_2048_PKCS1_v1_5 { 90U };

// AsymmetricDecryption
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId DEC_RSA_2048 { 91U };
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId DEC_RSA_2048_PKCS1_v1_5 { 92U };

// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kCtxAlgIdEnd { 93U };

// clang-format on

} // namespace CtxAlgId

constexpr bool IsValidKeyAlgId(CryptoAlgId id)
{
    return ((id > KeyAlgId::kKeyAlgIdStart) && (id < KeyAlgId::kKeyAlgIdEnd));
}

constexpr bool IsValidCtxAlgId(CryptoAlgId id)
{
    return ((id > CtxAlgId::kCtxAlgIdStart) && (id < CtxAlgId::kCtxAlgIdEnd));
}

constexpr bool IsValidAlgId(CryptoAlgId id)
{
    return IsValidKeyAlgId(id) || IsValidCtxAlgId(id);
}

// clang-format off

constexpr bool IsBlockCipherCtxAlgId(CryptoAlgId id)
{
    
    return false
    
    || (id == CtxAlgId::ECB_AES_128_PKCS7)
    
    || (id == CtxAlgId::ECB_AES_192_PKCS7)
    
    || (id == CtxAlgId::ECB_AES_256_PKCS7)
    ;
    
}

constexpr bool IsStreamCipherCtxAlgId(CryptoAlgId id)
{
    
    return false
    
    || (id == CtxAlgId::CBC_AES_128_PKCS7)
    
    || (id == CtxAlgId::CBC_AES_192_PKCS7)
    
    || (id == CtxAlgId::CBC_AES_256_PKCS7)
    
    || (id == CtxAlgId::CTR_AES_128)
    
    || (id == CtxAlgId::CTR_AES_192)
    
    || (id == CtxAlgId::CTR_AES_256)
    ;
    
}

constexpr bool IsMessageAuthenticationCodeCtxAlgId(CryptoAlgId id)
{
    
    return false
    
    || (id == CtxAlgId::GMAC_AES_128)
    
    || (id == CtxAlgId::GMAC_AES_192)
    
    || (id == CtxAlgId::GMAC_AES_256)
    
    || (id == CtxAlgId::CMAC_AES_128)
    
    || (id == CtxAlgId::CMAC_AES_192)
    
    || (id == CtxAlgId::CMAC_AES_256)
    
    || (id == CtxAlgId::HMAC_SHA_1)
    
    || (id == CtxAlgId::HMAC_SHA_256)
    
    || (id == CtxAlgId::HMAC_SHA_384)
    
    || (id == CtxAlgId::HMAC_SHA_512)
    ;
    
}

constexpr bool IsAuthCipherCtxAlgId(CryptoAlgId id)
{
    
    return false
    
    || (id == CtxAlgId::GCM_AES_128)
    
    || (id == CtxAlgId::GCM_AES_192)
    
    || (id == CtxAlgId::GCM_AES_256)
    ;
    
}

constexpr bool IsDigitalSignatureCtxAlgId(CryptoAlgId id)
{
    
    return false
    
    || (id == CtxAlgId::RSASSA_PSS_RSA_2048)
    
    || (id == CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048)
    
    || (id == CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048)
    
    || (id == CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048)
    
    || (id == CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048)
    
    || (id == CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048)
    
    || (id == CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048)
    
    || (id == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048)
    
    || (id == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048)
    
    || (id == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048)
    
    || (id == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048)
    
    || (id == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048)
    
    || (id == CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072)
    
    || (id == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072)
    
    || (id == CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096)
    
    || (id == CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096)
    
    || (id == CtxAlgId::EDDSA_ED25519)
    
    || (id == CtxAlgId::ECDSA_SECP256R1_SHA_256)
    ;
    
}

constexpr bool IsRandomNumberGeneratorCtxAlgId(CryptoAlgId id)
{
    
    return false
    
    || (id == CtxAlgId::RNG_LOCAL)
    
    || (id == CtxAlgId::RNG_GLOBAL)
    ;
    
}

constexpr bool IsHashingCtxAlgId(CryptoAlgId id)
{
    
    return false
    
    || (id == CtxAlgId::SHA_1)
    
    || (id == CtxAlgId::SHA_224)
    
    || (id == CtxAlgId::SHA_256)
    
    || (id == CtxAlgId::SHA_384)
    
    || (id == CtxAlgId::SHA_512)
    ;
    
}

constexpr bool IsKeyDerivationFunctionCtxAlgId(CryptoAlgId id)
{
    
    return false
    
    || (id == CtxAlgId::PBKDF2)
    
    || (id == CtxAlgId::PBKDF2_SHA_1)
    
    || (id == CtxAlgId::PBKDF2_SHA_224)
    
    || (id == CtxAlgId::PBKDF2_SHA_256)
    
    || (id == CtxAlgId::PBKDF2_SHA_384)
    
    || (id == CtxAlgId::PBKDF2_SHA_512)
    
    || (id == CtxAlgId::PBKDF2_MD5)
    
    || (id == CtxAlgId::AES_MP)
    
    || (id == CtxAlgId::HKDF_SHA_1)
    
    || (id == CtxAlgId::HKDF_SHA_224)
    
    || (id == CtxAlgId::HKDF_SHA_256)
    
    || (id == CtxAlgId::HKDF_SHA_384)
    
    || (id == CtxAlgId::HKDF_SHA_512)
    
    || (id == CtxAlgId::HKDF_SHA3_224)
    
    || (id == CtxAlgId::HKDF_SHA3_256)
    
    || (id == CtxAlgId::HKDF_SHA3_384)
    
    || (id == CtxAlgId::HKDF_SHA3_512)
    ;
    
}

constexpr bool IsKeyWrappingCtxAlgId(CryptoAlgId id)
{
    
    return false
    
    || (id == CtxAlgId::KEYWRAP_AES_128)
    
    || (id == CtxAlgId::KEYWRAP_AES_192)
    
    || (id == CtxAlgId::KEYWRAP_AES_256)
    
    || (id == CtxAlgId::SHE_LOAD_KEY)
    ;
    
}

constexpr bool IsKeyAgreementCtxAlgId(CryptoAlgId id)
{
    
    return false
    
    || (id == CtxAlgId::ECDH_256)
    ;
    
}

constexpr bool IsKeyEncapsulationMechanismCtxAlgId(CryptoAlgId id)
{
    
    return false
    
    || (id == CtxAlgId::KEM_RSA_2048)
    
    || (id == CtxAlgId::KEM_RSA_3072)
    
    || (id == CtxAlgId::KEM_RSA_4096)
    
    || (id == CtxAlgId::KEM_RSA_2048_AES_128)
    
    || (id == CtxAlgId::KEM_RSA_2048_AES_192)
    
    || (id == CtxAlgId::KEM_RSA_2048_AES_256)
    
    || (id == CtxAlgId::KEM_RSA_2048_AES_128_KDF2_SHA_256)
    
    || (id == CtxAlgId::KEM_RSA_2048_AES_192_KDF2_SHA_256)
    
    || (id == CtxAlgId::KEM_RSA_2048_AES_256_KDF2_SHA_256)
    ;
    
}

constexpr bool IsSignatureEncodingCtxAlgId(CryptoAlgId id)
{
    
    static_cast<void>(id);
    return false;
    
}

constexpr bool IsMessageRecoveryCtxAlgId(CryptoAlgId id)
{
    
    static_cast<void>(id);
    return false;
    
}

constexpr bool IsAsymmetricEncryptionCtxAlgId(CryptoAlgId id)
{
    
    return false
    
    || (id == CtxAlgId::ENC_RSA_2048)
    
    || (id == CtxAlgId::ENC_RSA_2048_PKCS1_v1_5)
    ;
    
}

constexpr bool IsAsymmetricDecryptionCtxAlgId(CryptoAlgId id)
{
    
    return false
    
    || (id == CtxAlgId::DEC_RSA_2048)
    
    || (id == CtxAlgId::DEC_RSA_2048_PKCS1_v1_5)
    ;
    
}

// clang-format on

} // namespace crypto
} // namespace ara

#endif
