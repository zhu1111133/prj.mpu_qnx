#ifndef DAEMON_MOCKS_PROVIDERS_KEYWRAPPER_SIGNER_UT_MOCKWOLFSSLLIB_HPP
#define DAEMON_MOCKS_PROVIDERS_KEYWRAPPER_SIGNER_UT_MOCKWOLFSSLLIB_HPP

// keep this the first include
#include <wolfssl/options.h>

#include <gmock/gmock.h>

#include <wolfssl/wolfcrypt/aes.h>
#include <wolfssl/wolfcrypt/error-crypt.h>
#include <wolfssl/wolfcrypt/hmac.h>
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

    MOCK_METHOD(int,
                wc_AesKeyWrap,
                (const byte* key,
                 word32 keySz,
                 const byte* in,
                 word32 inSz,
                 byte* out,
                 word32 outSz,
                 const byte* iv));
    MOCK_METHOD(int,
                wc_AesKeyUnWrap,
                (const byte* key,
                 word32 keySz,
                 const byte* in,
                 word32 inSz,
                 byte* out,
                 word32 outSz,
                 const byte* iv));

    MOCK_METHOD(int, wc_InitRng, (WC_RNG * rng));
    MOCK_METHOD(int, wc_FreeRng, (WC_RNG * rng));

    MOCK_METHOD(int, wc_InitRsaKey, (RsaKey * key, void* heap));
    MOCK_METHOD(int, wc_FreeRsaKey, (RsaKey * key));
    MOCK_METHOD(int,
                wc_RsaPrivateKeyDecode,
                (const byte* input, word32* inOutIdx, RsaKey* key, word32 inSz));
    MOCK_METHOD(int, wc_RsaKeyToPublicDer, (RsaKey * key, byte* output, word32 inLen));

    MOCK_METHOD(int, wc_RsaPublicKeyDerSize, (RsaKey * key, int with_header));

    MOCK_METHOD(int, wc_HmacSetKey, (Hmac * hmac, int type, const byte* key, word32 keySz));
    MOCK_METHOD(int, wc_HmacUpdate, (Hmac * hmac, const byte* in, word32 sz));
    MOCK_METHOD(int, wc_HmacFinal, (Hmac * hmac, byte* out));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
