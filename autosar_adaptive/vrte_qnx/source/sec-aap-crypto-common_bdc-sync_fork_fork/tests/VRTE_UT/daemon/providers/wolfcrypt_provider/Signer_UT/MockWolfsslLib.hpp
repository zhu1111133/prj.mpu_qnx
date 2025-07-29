#ifndef DAEMON_MOCKS_PROVIDERS_WOLFSSL_SIGNER_UT_MOCKWOLFSSLLIB_HPP
#define DAEMON_MOCKS_PROVIDERS_WOLFSSL_SIGNER_UT_MOCKWOLFSSLLIB_HPP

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
                wc_RsaPrivateKeyDecode,
                (const byte* input, word32* inOutIdx, RsaKey* key, word32 inSz));
    MOCK_METHOD(int, wc_RsaEncryptSize, (const RsaKey* key));

    MOCK_METHOD(int, wc_ed25519_init, (ed25519_key * key));
    MOCK_METHOD(void, wc_ed25519_free, (ed25519_key * key));
    MOCK_METHOD(int,
                wc_ed25519_import_private_key,
                (const byte* priv, word32 privSz, const byte* pub, word32 pubSz, ed25519_key* key));
    MOCK_METHOD(int,
                wc_ed25519_sign_msg,
                (const byte* in, word32 inLen, byte* out, word32* outLen, ed25519_key* key));

    MOCK_METHOD(int, wc_ecc_init, (ecc_key * key));
    MOCK_METHOD(int, wc_ecc_free, (ecc_key * key));
    MOCK_METHOD(int,
                wc_ecc_import_private_key_ex,
                (const byte* priv,
                 word32 privSz,
                 const byte* pub,
                 word32 pubSz,
                 ecc_key* key,
                 int curve_id));
    MOCK_METHOD(int,
                wc_ecc_import_private_key,
                (const byte* priv, word32 privSz, const byte* pub, word32 pubSz, ecc_key* key));

    MOCK_METHOD(int,
                wc_SignatureGetSize,
                (enum wc_SignatureType sig_type, const void* key, word32 key_len));

    MOCK_METHOD(int,
                wc_SignatureGenerate,
                (enum wc_HashType hash_type,
                 enum wc_SignatureType sig_type,
                 const byte* data,
                 word32 data_len,
                 byte* sig,
                 word32* sig_len,
                 const void* key,
                 word32 key_len,
                 WC_RNG* rng));

    MOCK_METHOD(int,
                wc_RsaPSS_Sign,
                (const byte* in,
                 word32 inLen,
                 byte* out,
                 word32 outLen,
                 enum wc_HashType hash,
                 int mgf,
                 RsaKey* key,
                 WC_RNG* rng));

    MOCK_METHOD(int, wc_HashGetDigestSize, (wc_HashType), ());
    MOCK_METHOD(int,
                wc_Hash,
                (enum wc_HashType hash_type,
                 const byte* data,
                 word32 data_len,
                 byte* hash,
                 word32 hash_len));

    MOCK_METHOD(int,
                wc_SignatureGenerateHash,
                (enum wc_HashType hash_type,
                 enum wc_SignatureType sig_type,
                 const byte* hash_data,
                 word32 hash_len,
                 byte* sig,
                 word32* sig_len,
                 const void* key,
                 word32 key_len,
                 WC_RNG* rng));

    MOCK_METHOD(int,
                wc_ed25519ph_sign_hash,
                (const byte* hash,
                 word32 hashLen,
                 byte* out,
                 word32* outLen,
                 ed25519_key* key,
                 const byte* context,
                 byte contextLen));

    MOCK_METHOD(int, wc_HashGetOID, (enum wc_HashType hash_type));

    MOCK_METHOD(word32,
                wc_EncodeSignature,
                (byte * out, const byte* digest, word32 digSz, int hashOID));

    MOCK_METHOD(int,
                wc_ecc_sign_hash_ex,
                (const byte* in, word32 inlen, WC_RNG* rng, ecc_key* key, mp_int* r, mp_int* s));

    MOCK_METHOD(int, mp_init, (mp_int * a));
    MOCK_METHOD(int, mp_unsigned_bin_size, (const mp_int* a));
    MOCK_METHOD(void, mp_clear, (mp_int * a));
    MOCK_METHOD(int, mp_to_unsigned_bin_len, (const mp_int* a, byte* out, int outSz));

    MOCK_METHOD(int, wc_HmacSetKey, (Hmac * hmac, int type, const byte* key, word32 keySz));
    MOCK_METHOD(int, wc_HmacUpdate, (Hmac * hmac, const byte* in, word32 sz));
    MOCK_METHOD(int, wc_HmacFinal, (Hmac * hmac, byte* out));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
