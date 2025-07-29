#ifndef DAEMON_MOCKS_PROVIDERS_WOLFSSL_DECRYPTORPRIVATE_UT_MOCKWOLFSSLLIB_HPP
#define DAEMON_MOCKS_PROVIDERS_WOLFSSL_DECRYPTORPRIVATE_UT_MOCKWOLFSSLLIB_HPP

// keep this the first include
#include <wolfssl/options.h>

#include <gmock/gmock.h>

#include <wolfssl/wolfcrypt/error-crypt.h>
#include <wolfssl/wolfcrypt/rsa.h>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;

class MockWolfsslLib
{
public:
    static MockWolfsslLib* mPtr;

    MockWolfsslLib();
    virtual ~MockWolfsslLib();

    MOCK_METHOD(const char*, wc_GetErrorString, (int error));

    MOCK_METHOD(int, wc_InitRng, (WC_RNG * rng));
    MOCK_METHOD(int, wc_FreeRng, (WC_RNG * rng));

    MOCK_METHOD(int, wc_InitRsaKey, (RsaKey * key, void* heap));
    MOCK_METHOD(int, wc_FreeRsaKey, (RsaKey * key));
    MOCK_METHOD(int,
                wc_RsaPrivateKeyDecode,
                (const byte* input, word32* inOutIdx, RsaKey* key, word32 inSz));
    MOCK_METHOD(int, wc_RsaSetRNG, (RsaKey * key, WC_RNG* rng));
    MOCK_METHOD(int,
                wc_RsaPrivateDecrypt,
                (const byte* in, word32 inLen, byte* out, word32 outLen, RsaKey* key));
    MOCK_METHOD(int,
                wc_RsaFunction,
                (const byte* in,
                 word32 inLen,
                 byte* out,
                 word32* outLen,
                 int type,
                 RsaKey* key,
                 WC_RNG* rng));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
