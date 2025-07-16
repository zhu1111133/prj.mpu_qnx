#ifndef DAEMON_MOCKS_PROVIDERS_WOLFSSL_MSGRECOVERY_UT_MOCKWOLFSSLLIB_HPP
#define DAEMON_MOCKS_PROVIDERS_WOLFSSL_MSGRECOVERY_UT_MOCKWOLFSSLLIB_HPP

// keep this the first include
#include <wolfssl/options.h>

#include <gmock/gmock.h>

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

    MOCK_METHOD(int, wc_InitRsaKey, (RsaKey * key, void* heap));
    MOCK_METHOD(int,
                wc_RsaPublicKeyDecode,
                (const byte* input, word32* inOutIdx, RsaKey* key, word32 len));
    MOCK_METHOD(int, wc_FreeRsaKey, (RsaKey * key));
    MOCK_METHOD(int,
                wc_RsaSSL_Verify,
                (const byte* in, word32 inLen, byte* out, word32 outLen, RsaKey* key));

    MOCK_METHOD(int, wc_HmacSetKey, (Hmac * hmac, int type, const byte* key, word32 keySz));
    MOCK_METHOD(int, wc_HmacUpdate, (Hmac * hmac, const byte* in, word32 sz));
    MOCK_METHOD(int, wc_HmacFinal, (Hmac * hmac, byte* out));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
