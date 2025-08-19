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

constexpr CryptoAlgId kKeyAlgIdStart = 0U;
constexpr CryptoAlgId kAes128 = 1U;
constexpr CryptoAlgId kAes192 = 2U;
constexpr CryptoAlgId kAes256 = 3U;
constexpr CryptoAlgId kRsa2048 = 4U;
constexpr CryptoAlgId kRsa3072 = 5U;
constexpr CryptoAlgId kRsa4096 = 6U;
constexpr CryptoAlgId kEd25519 = 7U;
constexpr CryptoAlgId kSecp256R1 = 8U;
constexpr CryptoAlgId kCurve25519 = 9U;
constexpr CryptoAlgId kKeyAlgIdEnd = 10U;

// clang-format on

} // namespace KeyAlgId

namespace CtxAlgId
{

// CtxAlgId constants start where the KeyAlgId ends to avoid duplicates

// clang-format off

constexpr CryptoAlgId kCtxAlgIdStart = KeyAlgId::kKeyAlgIdEnd;

// BlockCipher
constexpr CryptoAlgId ECB_AES_128_PKCS7 = 11U;
constexpr CryptoAlgId ECB_AES_192_PKCS7 = 12U;
constexpr CryptoAlgId ECB_AES_256_PKCS7 = 13U;

// StreamCipher
constexpr CryptoAlgId CBC_AES_128_PKCS7 = 14U;
constexpr CryptoAlgId CBC_AES_192_PKCS7 = 15U;
constexpr CryptoAlgId CBC_AES_256_PKCS7 = 16U;
constexpr CryptoAlgId CTR_AES_128 = 17U;
constexpr CryptoAlgId CTR_AES_192 = 18U;
constexpr CryptoAlgId CTR_AES_256 = 19U;

// MessageAuthenticationCode
constexpr CryptoAlgId GMAC_AES_128 = 20U;
constexpr CryptoAlgId GMAC_AES_192 = 21U;
constexpr CryptoAlgId GMAC_AES_256 = 22U;
constexpr CryptoAlgId CMAC_AES_128 = 23U;
constexpr CryptoAlgId CMAC_AES_192 = 24U;
constexpr CryptoAlgId CMAC_AES_256 = 25U;

// AuthCipher
constexpr CryptoAlgId GCM_AES_128 = 26U;
constexpr CryptoAlgId GCM_AES_192 = 27U;
constexpr CryptoAlgId GCM_AES_256 = 28U;

// DigitalSignature
constexpr CryptoAlgId RSASSA_PSS_RSA_2048 = 29U;
constexpr CryptoAlgId RSASSA_PSS_SHA_1_RSA_2048 = 30U;
constexpr CryptoAlgId RSASSA_PSS_SHA_224_RSA_2048 = 31U;
constexpr CryptoAlgId RSASSA_PSS_SHA_256_RSA_2048 = 32U;
constexpr CryptoAlgId RSASSA_PSS_SHA_384_RSA_2048 = 33U;
constexpr CryptoAlgId RSASSA_PSS_SHA_512_RSA_2048 = 34U;
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_RSA_2048 = 35U;
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_SHA_1_RSA_2048 = 36U;
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_SHA_224_RSA_2048 = 37U;
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_SHA_256_RSA_2048 = 38U;
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_SHA_384_RSA_2048 = 39U;
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_SHA_512_RSA_2048 = 40U;
constexpr CryptoAlgId RSASSA_PSS_SHA_256_RSA_3072 = 41U;
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_SHA_256_RSA_3072 = 42U;
constexpr CryptoAlgId RSASSA_PSS_SHA_256_RSA_4096 = 43U;
constexpr CryptoAlgId RSASSA_PKCS1_v1_5_SHA_256_RSA_4096 = 44U;
constexpr CryptoAlgId EDDSA_ED25519 = 45U;
constexpr CryptoAlgId ECDSA_SECP256R1_SHA_256 = 46U;

// RandomNumberGenerator
constexpr CryptoAlgId RNG_LOCAL = 47U;
constexpr CryptoAlgId RNG_GLOBAL = 48U;

// Hashing
constexpr CryptoAlgId SHA_1 = 49U;
constexpr CryptoAlgId SHA_224 = 50U;
constexpr CryptoAlgId SHA_256 = 51U;
constexpr CryptoAlgId SHA_384 = 52U;
constexpr CryptoAlgId SHA_512 = 53U;

// KeyDerivationFunction
constexpr CryptoAlgId PBKDF2 = 54U;
constexpr CryptoAlgId PBKDF2_SHA_1 = 55U;
constexpr CryptoAlgId PBKDF2_SHA_224 = 56U;
constexpr CryptoAlgId PBKDF2_SHA_256 = 57U;
constexpr CryptoAlgId PBKDF2_SHA_384 = 58U;
constexpr CryptoAlgId PBKDF2_SHA_512 = 59U;
constexpr CryptoAlgId PBKDF2_MD5 = 60U;
constexpr CryptoAlgId AES_MP = 61U;

// KeyWrapping
constexpr CryptoAlgId KEYWRAP_AES_128 = 62U;
constexpr CryptoAlgId KEYWRAP_AES_192 = 63U;
constexpr CryptoAlgId KEYWRAP_AES_256 = 64U;
constexpr CryptoAlgId SHE_LOAD_KEY = 65U;

// KeyAgreement
constexpr CryptoAlgId ECDH_256 = 66U;

// KeyEncapsulationMechanism
constexpr CryptoAlgId KEM_RSA_2048 = 67U;
constexpr CryptoAlgId KEM_RSA_3072 = 68U;
constexpr CryptoAlgId KEM_RSA_4096 = 69U;
constexpr CryptoAlgId KEM_RSA_2048_AES_128 = 70U;
constexpr CryptoAlgId KEM_RSA_2048_AES_192 = 71U;
constexpr CryptoAlgId KEM_RSA_2048_AES_256 = 72U;
constexpr CryptoAlgId KEM_RSA_2048_AES_128_KDF2_SHA_256 = 73U;
constexpr CryptoAlgId KEM_RSA_2048_AES_192_KDF2_SHA_256 = 74U;
constexpr CryptoAlgId KEM_RSA_2048_AES_256_KDF2_SHA_256 = 75U;

// SignatureEncoding
constexpr CryptoAlgId SIG_RSA_2048 = 76U;
constexpr CryptoAlgId SIG_RSA_3072 = 77U;
constexpr CryptoAlgId SIG_RSA_4096 = 78U;

// MessageRecovery
constexpr CryptoAlgId REC_RSA_2048 = 79U;
constexpr CryptoAlgId REC_RSA_3072 = 80U;
constexpr CryptoAlgId REC_RSA_4096 = 81U;

// AsymmetricEncryption
constexpr CryptoAlgId ENC_RSA_2048 = 82U;
constexpr CryptoAlgId ENC_RSA_2048_PKCS1_v1_5 = 83U;

// AsymmetricDecryption
constexpr CryptoAlgId DEC_RSA_2048 = 84U;
constexpr CryptoAlgId DEC_RSA_2048_PKCS1_v1_5 = 85U;

constexpr CryptoAlgId kCtxAlgIdEnd = 86U;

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
    return false
    
    || (id == CtxAlgId::SIG_RSA_2048)
    
    || (id == CtxAlgId::SIG_RSA_3072)
    
    || (id == CtxAlgId::SIG_RSA_4096)
    ;
}

constexpr bool IsMessageRecoveryCtxAlgId(CryptoAlgId id)
{
    return false
    
    || (id == CtxAlgId::REC_RSA_2048)
    
    || (id == CtxAlgId::REC_RSA_3072)
    
    || (id == CtxAlgId::REC_RSA_4096)
    ;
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

// clang-format off

}  // namespace crypto
}  // namespace ara

#endif
