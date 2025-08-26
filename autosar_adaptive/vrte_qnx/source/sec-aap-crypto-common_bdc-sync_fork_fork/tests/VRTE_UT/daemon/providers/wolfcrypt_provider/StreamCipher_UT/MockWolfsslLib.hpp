#ifndef DAEMON_MOCKS_PROVIDERS_WOLFSSL_STREAMCIPHER_UT_MOCKWOLFSSLLIB_HPP
#define DAEMON_MOCKS_PROVIDERS_WOLFSSL_STREAMCIPHER_UT_MOCKWOLFSSLLIB_HPP

// keep this the first include
#include <wolfssl/options.h>

#include <gmock/gmock.h>

#include <wolfssl/wolfcrypt/aes.h>
#include <wolfssl/wolfcrypt/error-crypt.h>
#include <wolfssl/wolfcrypt/hmac.h>
#include <wolfssl/wolfcrypt/integer.h>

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
                wc_AesSetKeyDirect,
                (Aes * aes, const byte* key, word32 len, const byte* iv, int dir));
    MOCK_METHOD(int,
                wc_AesSetKey,
                (Aes * aes, const byte* userKey, word32 keylen, const byte* iv, int dir));

    MOCK_METHOD(int, wc_AesCtrEncrypt, (Aes * aes, byte* out, const byte* in, word32 sz));
    MOCK_METHOD(int, wc_AesCbcEncrypt, (Aes * aes, byte* out, const byte* in, word32 sz));
    MOCK_METHOD(int, wc_AesCbcDecrypt, (Aes * aes, byte* out, const byte* in, word32 sz));

    MOCK_METHOD(int, mp_init, (mp_int * a));
    MOCK_METHOD(int, mp_unsigned_bin_size, (const mp_int* a));
    MOCK_METHOD(int, mp_add, (const mp_int* a, const mp_int* b, mp_int* r));
    MOCK_METHOD(int, mp_sub, (const mp_int* a, const mp_int* b, mp_int* r));
    MOCK_METHOD(int, mp_set_int, (mp_int * a, unsigned long b));
    MOCK_METHOD(void, mp_clear, (mp_int * a));
    MOCK_METHOD(int, mp_read_unsigned_bin, (mp_int * a, const byte* in, word32 inSz));
    MOCK_METHOD(int, mp_to_unsigned_bin, (const mp_int* a, byte* out));
    MOCK_METHOD(int, mp_copy, (const mp_int* a, mp_int* r));

    MOCK_METHOD(int, wc_HmacSetKey, (Hmac * hmac, int type, const byte* key, word32 keySz));
    MOCK_METHOD(int, wc_HmacUpdate, (Hmac * hmac, const byte* in, word32 sz));
    MOCK_METHOD(int, wc_HmacFinal, (Hmac * hmac, byte* out));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
