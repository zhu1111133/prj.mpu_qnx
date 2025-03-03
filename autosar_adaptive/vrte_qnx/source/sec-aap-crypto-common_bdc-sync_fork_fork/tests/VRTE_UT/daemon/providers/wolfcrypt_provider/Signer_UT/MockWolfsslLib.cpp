#include "MockWolfsslLib.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
MockWolfsslLib::MockWolfsslLib()
{
    mPtr = this;
    ON_CALL(*this, wc_GetErrorString).WillByDefault(Return("defaultError"));
}

MockWolfsslLib::~MockWolfsslLib()
{
    mPtr = nullptr;
}
MockWolfsslLib* MockWolfsslLib::mPtr = nullptr;

extern "C"
{
    const char* wc_GetErrorString(int error)
    {
        return MockWolfsslLib::mPtr->wc_GetErrorString(error);
    }

    int wc_ed25519_init(ed25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ed25519_init(key);
    }

    void wc_ed25519_free(ed25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ed25519_free(key);
    }

    int wc_ed25519_import_private_key(const byte* priv,
                                      word32 privSz,
                                      const byte* pub,
                                      word32 pubSz,
                                      ed25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ed25519_import_private_key(priv, privSz, pub, pubSz, key);
    }

    int
    wc_ed25519_sign_msg(const byte* in, word32 inLen, byte* out, word32* outLen, ed25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ed25519_sign_msg(in, inLen, out, outLen, key);
    }

    int wc_ecc_init(ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_init(key);
    }

    int wc_ecc_free(ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_free(key);
    }

    int wc_ecc_import_private_key_ex(const byte* priv,
                                     word32 privSz,
                                     const byte* pub,
                                     word32 pubSz,
                                     ecc_key* key,
                                     int curve_id)
    {
        return MockWolfsslLib::mPtr
            ->wc_ecc_import_private_key_ex(priv, privSz, pub, pubSz, key, curve_id);
    }

    int wc_ecc_import_private_key(const byte* priv,
                                  word32 privSz,
                                  const byte* pub,
                                  word32 pubSz,
                                  ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_import_private_key(priv, privSz, pub, pubSz, key);
    }

    int wc_SignatureGetSize(enum wc_SignatureType sig_type, const void* key, word32 key_len)
    {
        return MockWolfsslLib::mPtr->wc_SignatureGetSize(sig_type, key, key_len);
    }

    int wc_SignatureGenerate(enum wc_HashType hash_type,
                             enum wc_SignatureType sig_type,
                             const byte* data,
                             word32 data_len,
                             byte* sig,
                             word32* sig_len,
                             const void* key,
                             word32 key_len,
                             WC_RNG* rng)
    {
        return MockWolfsslLib::mPtr->wc_SignatureGenerate(hash_type,
                                                          sig_type,
                                                          data,
                                                          data_len,
                                                          sig,
                                                          sig_len,
                                                          key,
                                                          key_len,
                                                          rng);
    }

    int wc_RsaPSS_Sign(const byte* in,
                       word32 inLen,
                       byte* out,
                       word32 outLen,
                       enum wc_HashType hash,
                       int mgf,
                       RsaKey* key,
                       WC_RNG* rng)
    {
        return MockWolfsslLib::mPtr->wc_RsaPSS_Sign(in, inLen, out, outLen, hash, mgf, key, rng);
    }

    int wc_HashGetDigestSize(enum wc_HashType hash_type)
    {
        return MockWolfsslLib::mPtr->wc_HashGetDigestSize(hash_type);
    }

    int wc_InitRng(WC_RNG* rng)
    {
        return MockWolfsslLib::mPtr->wc_InitRng(rng);
    }

    int wc_FreeRng(WC_RNG* rng)
    {
        if (MockWolfsslLib::mPtr != nullptr)
        {
            return MockWolfsslLib::mPtr->wc_FreeRng(rng);
        }
        else
        {
            return 0;
        }
    }

    int wc_InitRsaKey(RsaKey* key, void* heap)
    {
        return MockWolfsslLib::mPtr->wc_InitRsaKey(key, heap);
    }

    int wc_FreeRsaKey(RsaKey* key)
    {
        return MockWolfsslLib::mPtr->wc_FreeRsaKey(key);
    }

    int wc_RsaPrivateKeyDecode(const byte* input, word32* inOutIdx, RsaKey* key, word32 inSz)
    {
        return MockWolfsslLib::mPtr->wc_RsaPrivateKeyDecode(input, inOutIdx, key, inSz);
    }

    int wc_Hash(enum wc_HashType hash_type,
                const byte* data,
                word32 data_len,
                byte* hash,
                word32 hash_len)
    {
        return MockWolfsslLib::mPtr->wc_Hash(hash_type, data, data_len, hash, hash_len);
    }

    int wc_RsaEncryptSize(const RsaKey* key)
    {
        return MockWolfsslLib::mPtr->wc_RsaEncryptSize(key);
    }

    int wc_SignatureGenerateHash(enum wc_HashType hash_type,
                                 enum wc_SignatureType sig_type,
                                 const byte* hash_data,
                                 word32 hash_len,
                                 byte* sig,
                                 word32* sig_len,
                                 const void* key,
                                 word32 key_len,
                                 WC_RNG* rng)
    {
        return MockWolfsslLib::mPtr->wc_SignatureGenerateHash(hash_type,
                                                              sig_type,
                                                              hash_data,
                                                              hash_len,
                                                              sig,
                                                              sig_len,
                                                              key,
                                                              key_len,
                                                              rng);
    }

    int wc_ed25519ph_sign_hash(const byte* in,
                               word32 inLen,
                               byte* out,
                               word32* outLen,
                               ed25519_key* key,
                               const byte* context,
                               byte contextLen)
    {
        return MockWolfsslLib::mPtr
            ->wc_ed25519ph_sign_hash(in, inLen, out, outLen, key, context, contextLen);
    }

    int wc_HashGetOID(enum wc_HashType hash_type)
    {
        return MockWolfsslLib::mPtr->wc_HashGetOID(hash_type);
    }

    word32 wc_EncodeSignature(byte* out, const byte* digest, word32 digSz, int hashOID)
    {
        return MockWolfsslLib::mPtr->wc_EncodeSignature(out, digest, digSz, hashOID);
    }

    int wc_ecc_sign_hash_ex(const byte* in,
                            word32 inlen,
                            WC_RNG* rng,
                            ecc_key* key,
                            mp_int* r,
                            mp_int* s)
    {
        return MockWolfsslLib::mPtr->wc_ecc_sign_hash_ex(in, inlen, rng, key, r, s);
    }

    int mp_unsigned_bin_size(const mp_int* a)
    {
        return MockWolfsslLib::mPtr->mp_unsigned_bin_size(a);
    }

    int mp_init(mp_int* a)
    {
        return MockWolfsslLib::mPtr->mp_init(a);
    }

    void mp_clear(mp_int* a)
    {
        return MockWolfsslLib::mPtr->mp_clear(a);
    }

    int mp_to_unsigned_bin_len(const mp_int* a, byte* out, int outSz)
    {
        return MockWolfsslLib::mPtr->mp_to_unsigned_bin_len(a, out, outSz);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
