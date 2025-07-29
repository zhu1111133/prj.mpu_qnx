#include "Conversions.hpp"

#include "AlgId.hpp"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/CryptoLog.hpp"
#include "wolfssl/wolfcrypt/aes.h"
#include "wolfssl/wolfcrypt/rsa.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
namespace util
{
wc_HashType GetHashType(std::uint64_t algId)
{
    wc_HashType hashType{wc_HashType::WC_HASH_TYPE_NONE};

    switch (algId)
    {
    case ara::crypto::CtxAlgId::SHA_1:
    case ara::crypto::CtxAlgId::PBKDF2_SHA_1:
    case ara::crypto::CtxAlgId::PBKDF2:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_RSA_2048:
    {
        hashType = wc_HashType::WC_HASH_TYPE_SHA;
        break;
    }
    case ara::crypto::CtxAlgId::SHA_224:
    case ara::crypto::CtxAlgId::PBKDF2_SHA_224:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048:
    {
        hashType = wc_HashType::WC_HASH_TYPE_SHA224;
        break;
    }
    case ara::crypto::CtxAlgId::SHA_256:
    case ara::crypto::CtxAlgId::PBKDF2_SHA_256:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096:
    case ara::crypto::CtxAlgId::ECDSA_SECP256R1_SHA_256:
    {
        hashType = wc_HashType::WC_HASH_TYPE_SHA256;
        break;
    }
    case ara::crypto::CtxAlgId::SHA_384:
    case ara::crypto::CtxAlgId::PBKDF2_SHA_384:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048:
    {
        hashType = wc_HashType::WC_HASH_TYPE_SHA384;
        break;
    }
    case ara::crypto::CtxAlgId::SHA_512:
    case ara::crypto::CtxAlgId::PBKDF2_SHA_512:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048:
    {
        hashType = wc_HashType::WC_HASH_TYPE_SHA512;
        break;
    }
    case ara::crypto::CtxAlgId::PBKDF2_MD5:
    {
        hashType = wc_HashType::WC_HASH_TYPE_MD5;
        break;
    }
    default:
    {
        hashType = wc_HashType::WC_HASH_TYPE_NONE;
        break;
    }
    }
    return hashType;
}

int GetMaskGeneration(std::uint64_t algId)
{
    int WC_MGF1{WC_MGF1NONE};

    switch (algId)
    {
    case ara::crypto::CtxAlgId::SHA_1:
    case ara::crypto::CtxAlgId::PBKDF2_SHA_1:
    case ara::crypto::CtxAlgId::PBKDF2:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_RSA_2048:
    {
        WC_MGF1 = WC_MGF1SHA1;
        break;
    }
    case ara::crypto::CtxAlgId::SHA_224:
    case ara::crypto::CtxAlgId::PBKDF2_SHA_224:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048:
    {
        WC_MGF1 = WC_MGF1SHA224;
        break;
    }
    case ara::crypto::CtxAlgId::SHA_256:
    case ara::crypto::CtxAlgId::PBKDF2_SHA_256:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096:
    {
        WC_MGF1 = WC_MGF1SHA256;
        break;
    }
    case ara::crypto::CtxAlgId::SHA_384:
    case ara::crypto::CtxAlgId::PBKDF2_SHA_384:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048:
    {
        WC_MGF1 = WC_MGF1SHA384;
        break;
    }
    case ara::crypto::CtxAlgId::SHA_512:
    case ara::crypto::CtxAlgId::PBKDF2_SHA_512:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048:
    {
        WC_MGF1 = WC_MGF1SHA512;
        break;
    }
    default:
    {
        WC_MGF1 = WC_MGF1NONE;
        break;
    }
    }
    return WC_MGF1;
}

} // namespace util
} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
