#ifndef DAEMON_MOCKS_PROVIDERS_WOLFSSL_AUTHCIPHER_UT_MOCKWOLFSSLLIB_HPP
#define DAEMON_MOCKS_PROVIDERS_WOLFSSL_AUTHCIPHER_UT_MOCKWOLFSSLLIB_HPP

// keep this the first include
#include <wolfssl/options.h>

#include <gmock/gmock.h>

#include <wolfssl/wolfcrypt/aes.h>
#include <wolfssl/wolfcrypt/error-crypt.h>
#include <wolfssl/wolfcrypt/hmac.h>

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

    MOCK_METHOD(int, wc_AesGcmSetKey, (Aes * aes, const byte* key, word32 len));
    MOCK_METHOD(int,
                wc_AesGcmEncrypt,
                (Aes * aes,
                 byte* out,
                 const byte* in,
                 word32 sz,
                 const byte* iv,
                 word32 ivSz,
                 byte* authTag,
                 word32 authTagSz,
                 const byte* authIn,
                 word32 authInSz));
    MOCK_METHOD(int,
                wc_AesGcmDecrypt,
                (Aes * aes,
                 byte* out,
                 const byte* in,
                 word32 sz,
                 const byte* iv,
                 word32 ivSz,
                 const byte* authTag,
                 word32 authTagSz,
                 const byte* authIn,
                 word32 authInSz));

    MOCK_METHOD(int, wc_HmacSetKey, (Hmac * hmac, int type, const byte* key, word32 keySz));
    MOCK_METHOD(int, wc_HmacUpdate, (Hmac * hmac, const byte* in, word32 sz));
    MOCK_METHOD(int, wc_HmacFinal, (Hmac * hmac, byte* out));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
