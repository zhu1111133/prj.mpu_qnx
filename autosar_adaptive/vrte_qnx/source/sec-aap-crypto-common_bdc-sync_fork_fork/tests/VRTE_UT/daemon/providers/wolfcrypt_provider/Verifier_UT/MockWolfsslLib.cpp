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

    int wc_ecc_init(ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_init(key);
    }

    int wc_ecc_free(ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_free(key);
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

    int wc_Hash(enum wc_HashType hash_type,
                const byte* data,
                word32 data_len,
                byte* hash,
                word32 hash_len)
    {
        return MockWolfsslLib::mPtr->wc_Hash(hash_type, data, data_len, hash, hash_len);
    }

    int wc_HashGetDigestSize(enum wc_HashType hash_type)
    {
        return MockWolfsslLib::mPtr->wc_HashGetDigestSize(hash_type);
    }

    int wc_SignatureGetSize(enum wc_SignatureType sig_type, const void* key, word32 key_len)
    {
        return MockWolfsslLib::mPtr->wc_SignatureGetSize(sig_type, key, key_len);
    }

    int wc_RsaPublicKeyDecode(const byte* input, word32* inOutIdx, RsaKey* key, word32 len)
    {
        return MockWolfsslLib::mPtr->wc_RsaPublicKeyDecode(input, inOutIdx, key, len);
    }

    int wc_SignatureVerify(enum wc_HashType hash_type,
                           enum wc_SignatureType sig_type,
                           const byte* data,
                           word32 data_len,
                           const byte* sig,
                           word32 sig_len,
                           const void* key,
                           word32 key_len)
    {
        return MockWolfsslLib::mPtr
            ->wc_SignatureVerify(hash_type, sig_type, data, data_len, sig, sig_len, key, key_len);
    }

    int wc_ed25519_import_public(const byte* in, word32 inLen, ed25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ed25519_import_public(in, inLen, key);
    }

    int wc_ed25519_verify_msg(const byte* sig,
                              word32 sigLen,
                              const byte* msg,
                              word32 msgLen,
                              int* res,
                              ed25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ed25519_verify_msg(sig, sigLen, msg, msgLen, res, key);
    }

    int wc_RsaPSS_VerifyCheckInline(byte* in,
                                    word32 inLen,
                                    byte** out,
                                    const byte* digest,
                                    word32 digestLen,
                                    enum wc_HashType hash,
                                    int mgf,
                                    RsaKey* key)
    {
        return MockWolfsslLib::mPtr
            ->wc_RsaPSS_VerifyCheckInline(in, inLen, out, digest, digestLen, hash, mgf, key);
    }

    int wc_ecc_import_raw(ecc_key* key,
                          const char* qx,
                          const char* qy,
                          const char* d,
                          const char* curveName)
    {
        return MockWolfsslLib::mPtr->wc_ecc_import_raw(key, qx, qy, d, curveName);
    }

    int wc_ecc_import_x963(const byte* in, word32 inLen, ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_import_x963(in, inLen, key);
    }

    int wc_ed25519ph_verify_hash(const byte* sig,
                                 word32 sigLen,
                                 const byte* msg,
                                 word32 msgLen,
                                 int* stat,
                                 ed25519_key* key,
                                 const byte* context,
                                 byte contextLen)
    {
        return MockWolfsslLib::mPtr
            ->wc_ed25519ph_verify_hash(sig, sigLen, msg, msgLen, stat, key, context, contextLen);
    }

    int wc_SignatureVerifyHash(enum wc_HashType hash_type,
                               enum wc_SignatureType sig_type,
                               const byte* hash_data,
                               word32 hash_len,
                               const byte* sig,
                               word32 sig_len,
                               const void* key,
                               word32 key_len)
    {
        return MockWolfsslLib::mPtr->wc_SignatureVerifyHash(hash_type,
                                                            sig_type,
                                                            hash_data,
                                                            hash_len,
                                                            sig,
                                                            sig_len,
                                                            key,
                                                            key_len);
    }

    int wc_HashGetOID(enum wc_HashType hash_type)
    {
        return MockWolfsslLib::mPtr->wc_HashGetOID(hash_type);
    }

    word32 wc_EncodeSignature(byte* out, const byte* digest, word32 digSz, int hashOID)
    {
        return MockWolfsslLib::mPtr->wc_EncodeSignature(out, digest, digSz, hashOID);
    }

    int wc_ecc_verify_hash_ex(mp_int* r,
                              mp_int* s,
                              const byte* hash,
                              word32 hashlen,
                              int* stat,
                              ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_verify_hash_ex(r, s, hash, hashlen, stat, key);
    }

    int mp_init(mp_int* a)
    {
        return MockWolfsslLib::mPtr->mp_init(a);
    }

    void mp_clear(mp_int* a)
    {
        return MockWolfsslLib::mPtr->mp_clear(a);
    }

    int mp_read_unsigned_bin(mp_int* a, const byte* in, word32 inSz)
    {
        return MockWolfsslLib::mPtr->mp_read_unsigned_bin(a, in, inSz);
    }

    int wc_ecc_import_unsigned(ecc_key* key,
                               const byte* qx,
                               const byte* qy,
                               const byte* d,
                               int curve_id)
    {
        return MockWolfsslLib::mPtr->wc_ecc_import_unsigned(key, qx, qy, d, curve_id);
    }

    int wc_ecc_get_curve_id_from_name(const char* curveName)
    {
        return MockWolfsslLib::mPtr->wc_ecc_get_curve_id_from_name(curveName);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
