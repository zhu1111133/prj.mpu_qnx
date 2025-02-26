/// @copyright 2022 DENSO CORPORATION. All rights reserved.

// GENERATED FILE, DO NOT EDIT!

#include "AlgIdMapping.hpp"

#include <algorithm>

#include "ara/core/array.h"

#include "AlgId.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

namespace
{

struct Entry
{
    const char* Name{nullptr};
    CryptoAlgId Value{0UL};
};

const core::Array<Entry, static_cast<size_t>(CtxAlgId::kCtxAlgIdEnd) - 2U> kMapping{
    // clang-format off
    {
    {"AES-128", KeyAlgId::kAes128},
    {"AES-192", KeyAlgId::kAes192},
    {"AES-256", KeyAlgId::kAes256},
    {"RSA-2048", KeyAlgId::kRsa2048},
    {"RSA-3072", KeyAlgId::kRsa3072},
    {"RSA-4096", KeyAlgId::kRsa4096},
    {"ED25519", KeyAlgId::kEd25519},
    {"SECP256R1", KeyAlgId::kSecp256R1},
    {"CURVE25519", KeyAlgId::kCurve25519},
    {"ECB/AES-128/PKCS7", CtxAlgId::ECB_AES_128_PKCS7},
    {"ECB/AES-192/PKCS7", CtxAlgId::ECB_AES_192_PKCS7},
    {"ECB/AES-256/PKCS7", CtxAlgId::ECB_AES_256_PKCS7},
    {"CBC/AES-128/PKCS7", CtxAlgId::CBC_AES_128_PKCS7},
    {"CBC/AES-192/PKCS7", CtxAlgId::CBC_AES_192_PKCS7},
    {"CBC/AES-256/PKCS7", CtxAlgId::CBC_AES_256_PKCS7},
    {"CTR/AES-128", CtxAlgId::CTR_AES_128},
    {"CTR/AES-192", CtxAlgId::CTR_AES_192},
    {"CTR/AES-256", CtxAlgId::CTR_AES_256},
    {"GMAC/AES-128", CtxAlgId::GMAC_AES_128},
    {"GMAC/AES-192", CtxAlgId::GMAC_AES_192},
    {"GMAC/AES-256", CtxAlgId::GMAC_AES_256},
    {"CMAC/AES-128", CtxAlgId::CMAC_AES_128},
    {"CMAC/AES-192", CtxAlgId::CMAC_AES_192},
    {"CMAC/AES-256", CtxAlgId::CMAC_AES_256},
    {"HMAC/SHA-1", CtxAlgId::HMAC_SHA_1},
    {"HMAC/SHA-256", CtxAlgId::HMAC_SHA_256},
    {"HMAC/SHA-384", CtxAlgId::HMAC_SHA_384},
    {"HMAC/SHA-512", CtxAlgId::HMAC_SHA_512},
    {"GCM/AES-128", CtxAlgId::GCM_AES_128},
    {"GCM/AES-192", CtxAlgId::GCM_AES_192},
    {"GCM/AES-256", CtxAlgId::GCM_AES_256},
    {"RSASSA/PSS,RSA-2048", CtxAlgId::RSASSA_PSS_RSA_2048},
    {"RSASSA/PSS,SHA-1,RSA-2048", CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048},
    {"RSASSA/PSS,SHA-224,RSA-2048", CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048},
    {"RSASSA/PSS,SHA-256,RSA-2048", CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048},
    {"RSASSA/PSS,SHA-384,RSA-2048", CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048},
    {"RSASSA/PSS,SHA-512,RSA-2048", CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048},
    {"RSASSA/PKCS1-v1_5,RSA-2048", CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048},
    {"RSASSA/PKCS1-v1_5,SHA-1,RSA-2048", CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048},
    {"RSASSA/PKCS1-v1_5,SHA-224,RSA-2048", CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048},
    {"RSASSA/PKCS1-v1_5,SHA-256,RSA-2048", CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048},
    {"RSASSA/PKCS1-v1_5,SHA-384,RSA-2048", CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048},
    {"RSASSA/PKCS1-v1_5,SHA-512,RSA-2048", CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048},
    {"RSASSA/PSS,SHA-256,RSA-3072", CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072},
    {"RSASSA/PKCS1-v1_5,SHA-256,RSA-3072", CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072},
    {"RSASSA/PSS,SHA-256,RSA-4096", CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096},
    {"RSASSA/PKCS1-v1_5,SHA-256,RSA-4096", CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096},
    {"EDDSA/ED25519", CtxAlgId::EDDSA_ED25519},
    {"ECDSA/SECP256R1/SHA-256", CtxAlgId::ECDSA_SECP256R1_SHA_256},
    {"RNG/LOCAL", CtxAlgId::RNG_LOCAL},
    {"RNG/GLOBAL", CtxAlgId::RNG_GLOBAL},
    {"SHA-1", CtxAlgId::SHA_1},
    {"SHA-224", CtxAlgId::SHA_224},
    {"SHA-256", CtxAlgId::SHA_256},
    {"SHA-384", CtxAlgId::SHA_384},
    {"SHA-512", CtxAlgId::SHA_512},
    {"PBKDF2", CtxAlgId::PBKDF2},
    {"PBKDF2,SHA-1", CtxAlgId::PBKDF2_SHA_1},
    {"PBKDF2,SHA-224", CtxAlgId::PBKDF2_SHA_224},
    {"PBKDF2,SHA-256", CtxAlgId::PBKDF2_SHA_256},
    {"PBKDF2,SHA-384", CtxAlgId::PBKDF2_SHA_384},
    {"PBKDF2,SHA-512", CtxAlgId::PBKDF2_SHA_512},
    {"PBKDF2,MD5", CtxAlgId::PBKDF2_MD5},
    {"AES-MP", CtxAlgId::AES_MP},
    {"HKDF,SHA-1", CtxAlgId::HKDF_SHA_1},
    {"HKDF,SHA-224", CtxAlgId::HKDF_SHA_224},
    {"HKDF,SHA-256", CtxAlgId::HKDF_SHA_256},
    {"HKDF,SHA-384", CtxAlgId::HKDF_SHA_384},
    {"HKDF,SHA-512", CtxAlgId::HKDF_SHA_512},
    {"HKDF,SHA3-224", CtxAlgId::HKDF_SHA3_224},
    {"HKDF,SHA3-256", CtxAlgId::HKDF_SHA3_256},
    {"HKDF,SHA3-384", CtxAlgId::HKDF_SHA3_384},
    {"HKDF,SHA3-512", CtxAlgId::HKDF_SHA3_512},
    {"KEYWRAP/AES-128", CtxAlgId::KEYWRAP_AES_128},
    {"KEYWRAP/AES-192", CtxAlgId::KEYWRAP_AES_192},
    {"KEYWRAP/AES-256", CtxAlgId::KEYWRAP_AES_256},
    {"SHE/LOAD-KEY", CtxAlgId::SHE_LOAD_KEY},
    {"ECDH-256", CtxAlgId::ECDH_256},
    {"KEM/RSA-2048", CtxAlgId::KEM_RSA_2048},
    {"KEM/RSA-3072", CtxAlgId::KEM_RSA_3072},
    {"KEM/RSA-4096", CtxAlgId::KEM_RSA_4096},
    {"KEM/RSA-2048,AES-128", CtxAlgId::KEM_RSA_2048_AES_128},
    {"KEM/RSA-2048,AES-192", CtxAlgId::KEM_RSA_2048_AES_192},
    {"KEM/RSA-2048,AES-256", CtxAlgId::KEM_RSA_2048_AES_256},
    {"KEM/RSA-2048,AES-128,KDF2,SHA-256", CtxAlgId::KEM_RSA_2048_AES_128_KDF2_SHA_256},
    {"KEM/RSA-2048,AES-192,KDF2,SHA-256", CtxAlgId::KEM_RSA_2048_AES_192_KDF2_SHA_256},
    {"KEM/RSA-2048,AES-256,KDF2,SHA-256", CtxAlgId::KEM_RSA_2048_AES_256_KDF2_SHA_256},
    {"ENC/RSA-2048", CtxAlgId::ENC_RSA_2048},
    {"ENC/RSA-2048/PKCS1-v1_5", CtxAlgId::ENC_RSA_2048_PKCS1_v1_5},
    {"DEC/RSA-2048", CtxAlgId::DEC_RSA_2048},
    {"DEC/RSA-2048/PKCS1-v1_5", CtxAlgId::DEC_RSA_2048_PKCS1_v1_5},
    }
    // clang-format on
};

} // namespace

CryptoAlgId AlgIdFromName(core::StringView primitiveName)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto* it = std::find_if(kMapping.begin(), kMapping.end(), [primitiveName](Entry e) -> bool {
            return core::StringView{e.Name} == primitiveName;
        });
    if (it == kMapping.end())
    {
        return kAlgIdUndefined;
    }
    return it->Value;
}

core::StringView AlgNameFromId(CryptoAlgId algId)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto* it = std::find_if(kMapping.begin(), kMapping.end(), [algId](Entry e) -> bool {
        return e.Value == algId;
    });
    if (it == kMapping.end())
    {
        return {};
    }
    return it->Name;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
