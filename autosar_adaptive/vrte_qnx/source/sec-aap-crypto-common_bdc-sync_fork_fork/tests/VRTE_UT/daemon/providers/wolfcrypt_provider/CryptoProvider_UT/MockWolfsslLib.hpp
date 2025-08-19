#ifndef DAEMON_MOCKS_PROVIDERS_WOLFSSL_CRYPTOPROVIDER_UT_MOCKWOLFSSLLIB_HPP
#define DAEMON_MOCKS_PROVIDERS_WOLFSSL_CRYPTOPROVIDER_UT_MOCKWOLFSSLLIB_HPP

// keep this the first include
#include <wolfssl/options.h>

#include <gmock/gmock.h>

#include <wolfssl/wolfcrypt/aes.h>
#include <wolfssl/wolfcrypt/cmac.h>
#include <wolfssl/wolfcrypt/curve25519.h>
#include <wolfssl/wolfcrypt/ecc.h>
#include <wolfssl/wolfcrypt/ed25519.h>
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
                wc_AesSetKey,
                (Aes * aes, const byte* userKey, word32 keylen, const byte* iv, int dir));
    MOCK_METHOD(int, wc_AesEncryptDirect, (Aes * aes, byte* out, const byte* in));
    MOCK_METHOD(int, wc_AesDecryptDirect, (Aes * aes, byte* out, const byte* in));
    MOCK_METHOD(int,
                wc_AesSetKeyDirect,
                (Aes * aes, const byte* key, word32 len, const byte* iv, int dir));

    MOCK_METHOD(int, wc_HashInit, (wc_HashAlg*, wc_HashType), ());
    MOCK_METHOD(int, wc_HashUpdate, (wc_HashAlg*, wc_HashType, const byte*, word32), ());
    MOCK_METHOD(int, wc_HashGetDigestSize, (wc_HashType), ());
    MOCK_METHOD(int, wc_HashFinal, (wc_HashAlg*, wc_HashType, byte*), ());
    MOCK_METHOD(int, wc_HashFree, (wc_HashAlg*, wc_HashType), ());

    MOCK_METHOD(int, wc_AesCtrEncrypt, (Aes * aes, byte* out, const byte* in, word32 sz));
    MOCK_METHOD(int, wc_AesCbcEncrypt, (Aes * aes, byte* out, const byte* in, word32 sz));
    MOCK_METHOD(int, wc_AesCbcDecrypt, (Aes * aes, byte* out, const byte* in, word32 sz));

    MOCK_METHOD(int, mp_init, (mp_int * a));
    MOCK_METHOD(int, mp_unsigned_bin_size, (const mp_int* a));
    MOCK_METHOD(int, mp_add, (const mp_int* a, const mp_int* b, mp_int* c));
    MOCK_METHOD(int, mp_sub, (const mp_int* a, const mp_int* b, mp_int* c));
    MOCK_METHOD(int, mp_set_int, (mp_int * a, unsigned long b));
    MOCK_METHOD(void, mp_clear, (mp_int * a));
    MOCK_METHOD(int, mp_read_unsigned_bin, (mp_int * a, const byte* in, word32 inSz));
    MOCK_METHOD(int, mp_to_unsigned_bin, (const mp_int* a, byte* out));
    MOCK_METHOD(int, mp_copy, (const mp_int* a, mp_int* b));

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
    MOCK_METHOD(int, wc_RNG_GenerateBlock, (WC_RNG * rng, byte* out, word32 sz));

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

    MOCK_METHOD(int, wc_CmacUpdate, (Cmac * cmac, const byte* in, word32 inSz));
    MOCK_METHOD(int, wc_CmacFinal, (Cmac * cmac, byte* out, word32* outSz));
    MOCK_METHOD(int,
                wc_InitCmac,
                (Cmac * cmac, const byte* key, word32 keySz, int type, void* unused));

    MOCK_METHOD(int,
                wc_GmacUpdate,
                (Gmac * gmac,
                 const byte* iv,
                 word32 ivSz,
                 const byte* authIn,
                 word32 authInSz,
                 byte* authTag,
                 word32 authTagSz));
    MOCK_METHOD(int, wc_GmacSetKey, (Gmac * gmac, const byte* key, word32 len));

    MOCK_METHOD(
        int,
        wc_ecc_export_private_raw,
        (ecc_key * key, byte* qx, word32* qxLen, byte* qy, word32* qyLen, byte* d, word32* dLen));
    MOCK_METHOD(int, wc_ecc_init, (ecc_key * key));
    MOCK_METHOD(int, wc_ecc_free, (ecc_key * key));
    MOCK_METHOD(int, wc_ecc_check_key, (ecc_key * key));
    MOCK_METHOD(int, wc_ecc_make_key, (WC_RNG * rng, int keysize, ecc_key* key));
    MOCK_METHOD(int, wc_ecc_make_key_ex, (WC_RNG * rng, int keysize, ecc_key* key, int curve_id));
    MOCK_METHOD(int, wc_ecc_export_private_only, (ecc_key * key, byte* out, word32* outLen));
    MOCK_METHOD(int, wc_ecc_export_x963, (ecc_key * key, byte* out, word32* outLen));

    MOCK_METHOD(int, wc_ed25519_init, (ed25519_key * key));
    MOCK_METHOD(void, wc_ed25519_free, (ed25519_key * key));
    MOCK_METHOD(int, wc_ed25519_export_public, (ed25519_key * key, byte* out, word32* outLen));
    MOCK_METHOD(int, wc_ed25519_export_private, (ed25519_key * key, byte* out, word32* outLen));
    MOCK_METHOD(int, wc_ed25519_make_key, (WC_RNG * rng, int keySz, ed25519_key* key));

    MOCK_METHOD(int, wc_InitRsaKey, (RsaKey * key, void* heap));
    MOCK_METHOD(int, wc_RsaKeyToDer, (RsaKey * key, byte* output, word32 inLen));
    MOCK_METHOD(int, wc_MakeRsaKey, (RsaKey * key, int size, long e, WC_RNG* rng));
    MOCK_METHOD(int, wc_FreeRsaKey, (RsaKey * key));
    MOCK_METHOD(int,
                wc_RsaPrivateKeyDecode,
                (const byte* input, word32* inOutIdx, RsaKey* key, word32 inSz));

    MOCK_METHOD(int,
                wc_curve25519_export_private_raw_ex,
                (curve25519_key * key, byte* out, word32* outLen, int endian));
    MOCK_METHOD(int, wc_curve25519_make_key, (WC_RNG * rng, int keysize, curve25519_key* key));
    MOCK_METHOD(int,
                wc_curve25519_export_public_ex,
                (curve25519_key * key, byte* out, word32* outLen, int endian));
    MOCK_METHOD(int, wc_curve25519_init, (curve25519_key * key));
    MOCK_METHOD(void, wc_curve25519_free, (curve25519_key * key));

    MOCK_METHOD(int, wc_RsaPublicKeyDerSize, (RsaKey * key, int with_header));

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

    MOCK_METHOD(int, wc_HmacSetKey, (Hmac * hmac, int type, const byte* key, word32 keySz));
    MOCK_METHOD(int, wc_HmacUpdate, (Hmac * hmac, const byte* in, word32 sz));
    MOCK_METHOD(int, wc_HmacFinal, (Hmac * hmac, byte* out));

    MOCK_METHOD(int,
                wc_curve25519_import_public_ex,
                (const byte* in, word32 inLen, curve25519_key* key, int endian));

    MOCK_METHOD(int, wc_ed25519_import_public, (const byte* in, word32 inLen, ed25519_key* key));

    MOCK_METHOD(
        int,
        wc_ecc_import_raw,
        (ecc_key * key, const char* qx, const char* qy, const char* d, const char* curveName));

    MOCK_METHOD(int,
                wc_RsaPublicKeyDecode,
                (const byte* input, word32* inOutIdx, RsaKey* key, word32 inSz));

    MOCK_METHOD(int,
                wc_RsaKeyToPublicDer_ex,
                (RsaKey * key, byte* output, word32 inLen, int with_header));

    MOCK_METHOD(int,
                wc_ecc_import_unsigned,
                (ecc_key * key, const byte* qx, const byte* qy, const byte* d, int curve_id));

    MOCK_METHOD(int, wc_ecc_get_curve_id_from_name, (const char* curveName));

    MOCK_METHOD(int,
            wc_RsaFlattenPublicKey,
                (RsaKey* key, byte* e, word32* eSz, byte* n, word32* nSz));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
