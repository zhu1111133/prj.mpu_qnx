#ifndef DAEMON_MOCKS_PROVIDERS_WOLFSSL_VERIFIER_UT_MOCKWOLFSSLLIB_HPP
#define DAEMON_MOCKS_PROVIDERS_WOLFSSL_VERIFIER_UT_MOCKWOLFSSLLIB_HPP

// keep this the first include
#include <wolfssl/options.h>

#include <gmock/gmock.h>

#include <wolfssl/wolfcrypt/ecc.h>
#include <wolfssl/wolfcrypt/ed25519.h>
#include <wolfssl/wolfcrypt/error-crypt.h>
#include <wolfssl/wolfcrypt/hash.h>
#include <wolfssl/wolfcrypt/hmac.h>
#include <wolfssl/wolfcrypt/rsa.h>
#include <wolfssl/wolfcrypt/signature.h>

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
                wc_RsaPSS_VerifyCheckInline,
                (byte * in,
                 word32 inLen,
                 byte** out,
                 const byte* digest,
                 word32 digestLen,
                 enum wc_HashType hash,
                 int mgf,
                 RsaKey* key));

    MOCK_METHOD(int, wc_ed25519_init, (ed25519_key * key));
    MOCK_METHOD(void, wc_ed25519_free, (ed25519_key * key));
    MOCK_METHOD(int, wc_ed25519_import_public, (const byte* in, word32 inLen, ed25519_key* key));
    MOCK_METHOD(int,
                wc_ed25519_verify_msg,
                (const byte* sig,
                 word32 sigLen,
                 const byte* msg,
                 word32 msgLen,
                 int* res,
                 ed25519_key* key));

    MOCK_METHOD(int, wc_ecc_init, (ecc_key * key));
    MOCK_METHOD(int, wc_ecc_free, (ecc_key * key));
    MOCK_METHOD(
        int,
        wc_ecc_import_raw,
        (ecc_key * key, const char* qx, const char* qy, const char* d, const char* curveName));
    MOCK_METHOD(int, wc_ecc_import_x963, (const byte* in, word32 inLen, ecc_key* key));

    MOCK_METHOD(int,
                wc_SignatureGetSize,
                (enum wc_SignatureType sig_type, const void* key, word32 key_len));
    MOCK_METHOD(int,
                wc_SignatureVerify,
                (enum wc_HashType hash_type,
                 enum wc_SignatureType sig_type,
                 const byte* data,
                 word32 data_len,
                 const byte* sig,
                 word32 sig_len,
                 const void* key,
                 word32 key_len));

    MOCK_METHOD(int, wc_HashGetDigestSize, (wc_HashType), ());
    MOCK_METHOD(int,
                wc_Hash,
                (enum wc_HashType hash_type,
                 const byte* data,
                 word32 data_len,
                 byte* hash,
                 word32 hash_len));

    MOCK_METHOD(int,
                wc_ed25519ph_verify_hash,
                (const byte* sig,
                 word32 sigLen,
                 const byte* hash,
                 word32 hashLen,
                 int* stat,
                 ed25519_key* key,
                 const byte* context,
                 byte contextLen));

    MOCK_METHOD(int,
                wc_SignatureVerifyHash,
                (enum wc_HashType hash_type,
                 enum wc_SignatureType sig_type,
                 const byte* hash_data,
                 word32 hash_len,
                 const byte* sig,
                 word32 sig_len,
                 const void* key,
                 word32 key_len));

    MOCK_METHOD(int, wc_HashGetOID, (enum wc_HashType hash_type));

    MOCK_METHOD(word32,
                wc_EncodeSignature,
                (byte * out, const byte* digest, word32 digSz, int hashOID));

    MOCK_METHOD(int,
                wc_ecc_verify_hash_ex,
                (mp_int * r, mp_int* s, const byte* hash, word32 hashlen, int* stat, ecc_key* key));

    MOCK_METHOD(int, mp_init, (mp_int * a));
    MOCK_METHOD(void, mp_clear, (mp_int * a));
    MOCK_METHOD(int, mp_read_unsigned_bin, (mp_int * a, const byte* in, word32 inSz));

    MOCK_METHOD(int, wc_HmacSetKey, (Hmac * hmac, int type, const byte* key, word32 keySz));
    MOCK_METHOD(int, wc_HmacUpdate, (Hmac * hmac, const byte* in, word32 sz));
    MOCK_METHOD(int, wc_HmacFinal, (Hmac * hmac, byte* out));

    MOCK_METHOD(int,
                wc_ecc_import_unsigned,
                (ecc_key * key, const byte* qx, const byte* qy, const byte* d, int curve_id));

    MOCK_METHOD(int, wc_ecc_get_curve_id_from_name, (const char* curveName));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
