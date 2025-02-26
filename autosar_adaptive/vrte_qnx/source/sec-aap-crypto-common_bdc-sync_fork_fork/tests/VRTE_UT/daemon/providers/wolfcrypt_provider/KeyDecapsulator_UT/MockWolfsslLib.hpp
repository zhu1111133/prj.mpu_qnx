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

    MOCK_METHOD(int, wc_AesEncryptDirect, (Aes * aes, byte* out, const byte* in));
    MOCK_METHOD(int, wc_AesDecryptDirect, (Aes * aes, byte* out, const byte* in));
    MOCK_METHOD(int,
                wc_AesSetKeyDirect,
                (Aes * aes, const byte* key, word32 len, const byte* iv, int dir));

    MOCK_METHOD(int,
                wc_AesKeyUnWrap,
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
                wc_PBKDF2,
                (byte * output,
                 const byte* passwd,
                 int pLen,
                 const byte* salt,
                 int sLen,
                 int iterations,
                 int kLen,
                 int typeH));

    MOCK_METHOD(int,
                wc_HKDF,
                (int type,
                 const byte* inKey,
                 word32 inKeySz,
                 const byte* salt,
                 word32 saltSz,
                 const byte* info,
                 word32 infoSz,
                 byte* out,
                 word32 outSz));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
