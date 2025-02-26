#ifndef DAEMON_MOCKS_PROVIDERS_WOLFSSL_KEYDECAPSULATOR_UT_MOCKWOLFSSLLIB_HPP
#define DAEMON_MOCKS_PROVIDERS_WOLFSSL_KEYDECAPSULATOR_UT_MOCKWOLFSSLLIB_HPP

// keep this the first include
#include <wolfssl/options.h>

#include <gmock/gmock.h>

#include <wolfssl/wolfcrypt/aes.h>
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

    MOCK_METHOD(void, wc_AesEncryptDirect, (Aes * aes, byte* out, const byte* in));
    MOCK_METHOD(void, wc_AesDecryptDirect, (Aes * aes, byte* out, const byte* in));
    MOCK_METHOD(int,
                wc_AesSetKeyDirect,
                (Aes * aes, const byte* key, word32 len, const byte* iv, int dir));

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
                wc_RsaFunction,
                (const byte* in,
                 word32 inLen,
                 byte* out,
                 word32* outLen,
                 int type,
                 RsaKey* key,
                 WC_RNG* rng));

    MOCK_METHOD(int, wc_InitRng, (WC_RNG * rng));
    MOCK_METHOD(int, wc_FreeRng, (WC_RNG * rng));
    MOCK_METHOD(int, wc_RNG_GenerateBlock, (WC_RNG * rng, byte* out, word32 sz));

    MOCK_METHOD(int, wc_InitRsaKey, (RsaKey * key, void* heap));
    MOCK_METHOD(int, wc_FreeRsaKey, (RsaKey * key));
    MOCK_METHOD(int,
                wc_RsaPublicEncrypt,
                (const byte* in, word32 inLen, byte* out, word32 outLen, RsaKey* key, WC_RNG* rng));

    MOCK_METHOD(int,
                wc_RsaPublicKeyDecode,
                (const byte* input, word32* inOutIdx, RsaKey* key, word32 len));

    MOCK_METHOD(int,
                wc_PBKDF2,
                (byte * output,
                 const byte* passwd,
                 int pLen,
                 const byte* salt,
                 int sLen,
                 int iterations,
                 int kLen,
                 int typeH));

    MOCK_METHOD(int, mp_init, (mp_int * a));
    MOCK_METHOD(void, mp_clear, (mp_int * a));
    MOCK_METHOD(int, mp_read_unsigned_bin, (mp_int * a, const unsigned char* b, int c));
    MOCK_METHOD(int, mp_mod, (mp_int * a, mp_int* b, mp_int* c));
    MOCK_METHOD(int, mp_to_unsigned_bin, (mp_int * a, unsigned char* b));
    MOCK_METHOD(int, mp_to_unsigned_bin_len, (mp_int * a, unsigned char* b, int c));
    MOCK_METHOD(int, mp_cmp, (mp_int * a, mp_int* b));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
