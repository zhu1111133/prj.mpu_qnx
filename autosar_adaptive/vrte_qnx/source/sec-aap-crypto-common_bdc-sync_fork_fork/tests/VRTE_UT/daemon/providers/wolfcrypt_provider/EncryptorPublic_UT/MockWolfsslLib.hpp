#ifndef DAEMON_MOCKS_PROVIDERS_WOLFSSL_ENCRYPTORPUBLIC_UT_MOCKWOLFSSLLIB_HPP
#define DAEMON_MOCKS_PROVIDERS_WOLFSSL_ENCRYPTORPUBLIC_UT_MOCKWOLFSSLLIB_HPP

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
                wc_RsaPublicKeyDecode,
                (const byte* input, word32* inOutIdx, RsaKey* key, word32 len));
    MOCK_METHOD(int,
                wc_RsaPublicEncrypt,
                (const byte* in, word32 inLen, byte* out, word32 outLen, RsaKey* key, WC_RNG* rng));
    MOCK_METHOD(int,
                wc_RsaFunction,
                (const byte* in,
                 word32 inLen,
                 byte* out,
                 word32* outLen,
                 int type,
                 RsaKey* key,
                 WC_RNG* rng));
    MOCK_METHOD(int, mp_init, (mp_int * a));
    MOCK_METHOD(void, mp_clear, (mp_int * a));
    MOCK_METHOD(int, mp_read_unsigned_bin, (mp_int * a, const byte* in, word32 inSz));
    MOCK_METHOD(int, mp_cmp, (const mp_int* a, const mp_int* b));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
