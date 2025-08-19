#include <gtest/gtest.h>

#include <unordered_map>

#include "AlgId.hpp"
#include "ara/crypto/common/base_id_types.h"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/util/Conversions.hpp"
#include "wolfssl/wolfcrypt/hash.h"
#include "wolfssl/wolfcrypt/rsa.h"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{

using namespace svc::crypto;

TEST(DaemonWolfsslUtil, Globals)
{
    auto& g = providers::wolfcrypt_provider::Globals::Get();

    ASSERT_TRUE(!g.GeneratorUID().IsNil());

    ASSERT_EQ(g.Version(), 0);

    ASSERT_EQ(g.NextVersion(), 1);

    const auto couid = g.NextCOUID();
    ASSERT_FALSE(couid.IsNil());

    g.SetVersion(std::numeric_limits<std::uint64_t>::max());
    ASSERT_EQ(g.NextVersion(), 0);
}

TEST(DaemonWolfsslUtil, ConversionsGetHashType)
{
    const std::unordered_map<wc_HashType, std::vector<CryptoAlgId>> inputs{
        {
            wc_HashType::WC_HASH_TYPE_SHA,
            {
                CtxAlgId::SHA_1,
                CtxAlgId::PBKDF2_SHA_1,
                CtxAlgId::PBKDF2,
                CtxAlgId::HKDF_SHA_1,
                CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048,
                CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048,
                CtxAlgId::RSASSA_PSS_RSA_2048,
            },
        },
        {
            wc_HashType::WC_HASH_TYPE_SHA224,
            {
                CtxAlgId::SHA_224,
                CtxAlgId::PBKDF2_SHA_224,
                CtxAlgId::HKDF_SHA_224,
                CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048,
                CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048,
            },
        },
        {
            wc_HashType::WC_HASH_TYPE_SHA256,
            {
                CtxAlgId::SHA_256,
                CtxAlgId::PBKDF2_SHA_256,
                CtxAlgId::HKDF_SHA_256,
                CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048,
                CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072,
                CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096,
                CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072,
                CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096,
            },
        },
        {
            wc_HashType::WC_HASH_TYPE_SHA384,
            {
                CtxAlgId::SHA_384,
                CtxAlgId::PBKDF2_SHA_384,
                CtxAlgId::HKDF_SHA_384,
                CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048,
                CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048,
            },
        },
        {
            wc_HashType::WC_HASH_TYPE_SHA512,
            {
                CtxAlgId::SHA_512,
                CtxAlgId::PBKDF2_SHA_512,
                CtxAlgId::HKDF_SHA_512,
                CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048,
                CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048,
            },
        },
        {
            wc_HashType::WC_HASH_TYPE_MD5,
            {
                CtxAlgId::PBKDF2_MD5,
            },
        },
        {
            wc_HashType::WC_HASH_TYPE_SHA3_224,
            {
                CtxAlgId::HKDF_SHA3_224,
            },
        },
        {
            wc_HashType::WC_HASH_TYPE_SHA3_256,
            {
                CtxAlgId::HKDF_SHA3_256,
            },
        },
        {
            wc_HashType::WC_HASH_TYPE_SHA3_384,
            {
                CtxAlgId::HKDF_SHA3_384,
            },
        },
        {
            wc_HashType::WC_HASH_TYPE_SHA3_512,
            {
                CtxAlgId::HKDF_SHA3_512,
            },
        },
        {
            wc_HashType::WC_HASH_TYPE_NONE,
            {
                KeyAlgId::kAes128,
            },
        },
    };

    for (const auto& input: inputs)
    {
        for (auto alg: input.second)
            ASSERT_EQ(input.first, providers::wolfcrypt_provider::util::GetHashType(alg));
    }
}

TEST(DaemonWolfsslUtil, ConversionsGetMaskGeneration)
{
    const std::unordered_map<int, std::vector<CryptoAlgId>> inputs{
        {
            WC_MGF1SHA1,
            {
                CtxAlgId::SHA_1,
                CtxAlgId::PBKDF2_SHA_1,
                CtxAlgId::PBKDF2,
                CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048,
                CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048,
                CtxAlgId::RSASSA_PSS_RSA_2048,
            },
        },
        {
            WC_MGF1SHA224,
            {
                CtxAlgId::SHA_224,
                CtxAlgId::PBKDF2_SHA_224,
                CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048,
                CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048,
            },
        },
        {
            WC_MGF1SHA256,
            {
                CtxAlgId::SHA_256,
                CtxAlgId::PBKDF2_SHA_256,
                CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048,
                CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072,
                CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096,
                CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072,
                CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096,
            },
        },
        {
            WC_MGF1SHA384,
            {
                CtxAlgId::SHA_384,
                CtxAlgId::PBKDF2_SHA_384,
                CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048,
                CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048,
            },
        },
        {
            WC_MGF1SHA512,
            {
                CtxAlgId::SHA_512,
                CtxAlgId::PBKDF2_SHA_512,
                CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048,
                CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048,
            },
        },
        {
            WC_MGF1NONE,
            {
                KeyAlgId::kAes128,
            },
        },
    };

    for (const auto& input: inputs)
    {
        for (auto alg: input.second)
            ASSERT_EQ(input.first, providers::wolfcrypt_provider::util::GetMaskGeneration(alg));
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
