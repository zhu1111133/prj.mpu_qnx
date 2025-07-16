#ifndef DAEMON_MOCKS_PROVIDERS_WOLFSSL_KEYAGREE_UT_MOCKWOLFSSLLIB_HPP
#define DAEMON_MOCKS_PROVIDERS_WOLFSSL_KEYAGREE_UT_MOCKWOLFSSLLIB_HPP

// keep this the first include
#include <wolfssl/options.h>

#include <gmock/gmock.h>

#include <wolfssl/wolfcrypt/aes.h>
#include <wolfssl/wolfcrypt/curve25519.h>
#include <wolfssl/wolfcrypt/ecc.h>
#include <wolfssl/wolfcrypt/error-crypt.h>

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

    MOCK_METHOD(int, wc_ecc_init, (ecc_key * key));
    MOCK_METHOD(int, wc_ecc_free, (ecc_key * key));
    MOCK_METHOD(int, wc_ecc_import_x963, (const byte* in, word32 inLen, ecc_key* key));
    MOCK_METHOD(int,
                wc_ecc_import_private_key,
                (const byte* priv, word32 privSz, const byte* pub, word32 pubSz, ecc_key* key));
    MOCK_METHOD(int,
                wc_ecc_shared_secret,
                (ecc_key * private_key, ecc_key* public_key, byte* out, word32* outlen));

    MOCK_METHOD(int, wc_curve25519_init, (curve25519_key * key));
    MOCK_METHOD(void, wc_curve25519_free, (curve25519_key * key));
    MOCK_METHOD(int,
                wc_curve25519_import_public_ex,
                (const byte* in, word32 inLen, curve25519_key* key, int endian));
    MOCK_METHOD(int,
                wc_curve25519_import_private_ex,
                (const byte* priv, word32 privSz, curve25519_key* key, int endian));
    MOCK_METHOD(int,
                wc_curve25519_shared_secret_ex,
                (curve25519_key * private_key,
                 curve25519_key* public_key,
                 byte* out,
                 word32* outlen,
                 int endian));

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

    MOCK_METHOD(int, wc_AesEncryptDirect, (Aes * aes, byte* out, const byte* in));
    MOCK_METHOD(int, wc_AesDecryptDirect, (Aes * aes, byte* out, const byte* in));
    MOCK_METHOD(int,
                wc_AesSetKeyDirect,
                (Aes * aes, const byte* key, word32 len, const byte* iv, int dir));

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
