#include "MockWolfsslLib.hpp"
#include "wolfssl/wolfcrypt/hmac.h"
#include "wolfssl/wolfcrypt/sp_int.h"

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

    int wc_AesSetKeyDirect(Aes* aes, const byte* key, word32 len, const byte* iv, int dir)
    {
        return MockWolfsslLib::mPtr->wc_AesSetKeyDirect(aes, key, len, iv, dir);
    }

    int wc_AesDecryptDirect(Aes* aes, byte* out, const byte* in)
    {
        return MockWolfsslLib::mPtr->wc_AesDecryptDirect(aes, out, in);
    }

    int wc_AesEncryptDirect(Aes* aes, byte* out, const byte* in)
    {
        return MockWolfsslLib::mPtr->wc_AesEncryptDirect(aes, out, in);
    }

    int wc_HashInit(wc_HashAlg* hash, enum wc_HashType type)
    {
        return MockWolfsslLib::mPtr->wc_HashInit(hash, type);
    }

    int wc_HashUpdate(wc_HashAlg* hash, enum wc_HashType type, const byte* data, word32 dataSz)
    {
        return MockWolfsslLib::mPtr->wc_HashUpdate(hash, type, data, dataSz);
    }

    int wc_HashGetDigestSize(enum wc_HashType hash_type)
    {
        return MockWolfsslLib::mPtr->wc_HashGetDigestSize(hash_type);
    }

    int wc_HashFinal(wc_HashAlg* hash, enum wc_HashType type, byte* out)
    {
        return MockWolfsslLib::mPtr->wc_HashFinal(hash, type, out);
    }

    int wc_HashFree(wc_HashAlg* hash, enum wc_HashType type)
    {
        return MockWolfsslLib::mPtr->wc_HashFree(hash, type);
    }

    int wc_AesCtrEncrypt(Aes* aes, byte* out, const byte* in, word32 sz)
    {
        return MockWolfsslLib::mPtr->wc_AesCtrEncrypt(aes, out, in, sz);
    }

    int wc_AesCbcEncrypt(Aes* aes, byte* out, const byte* in, word32 sz)
    {
        return MockWolfsslLib::mPtr->wc_AesCbcEncrypt(aes, out, in, sz);
    }

    int wc_AesCbcDecrypt(Aes* aes, byte* out, const byte* in, word32 sz)
    {
        return MockWolfsslLib::mPtr->wc_AesCbcDecrypt(aes, out, in, sz);
    }

    int mp_init(mp_int* a)
    {
        return MockWolfsslLib::mPtr->mp_init(a);
    }

    int mp_unsigned_bin_size(const mp_int* a)
    {
        return MockWolfsslLib::mPtr->mp_unsigned_bin_size(a);
    }

    int mp_add(const mp_int* a, const mp_int* b, mp_int* r)
    {
        return MockWolfsslLib::mPtr->mp_add(a, b, r);
    }

    int mp_sub(const mp_int* a, const mp_int* b, mp_int* r)
    {
        return MockWolfsslLib::mPtr->mp_sub(a, b, r);
    }

    int mp_set_int(mp_int* a, unsigned long n)
    {
        return MockWolfsslLib::mPtr->mp_set_int(a, n);
    }

    void mp_clear(mp_int* a)
    {
        return MockWolfsslLib::mPtr->mp_clear(a);
    }

    int mp_copy(const mp_int* a, mp_int* r)
    {
        return MockWolfsslLib::mPtr->mp_copy(a, r);
    }

    int mp_read_unsigned_bin(mp_int* a, const byte* in, word32 inSz)
    {
        return MockWolfsslLib::mPtr->mp_read_unsigned_bin(a, in, inSz);
    }

    int mp_to_unsigned_bin(const mp_int* a, byte* out)
    {
        return MockWolfsslLib::mPtr->mp_to_unsigned_bin(a, out);
    }

    int wc_AesKeyWrap(const byte* key,
                      word32 keySz,
                      const byte* in,
                      word32 inSz,
                      byte* out,
                      word32 outSz,
                      const byte* iv)
    {
        return MockWolfsslLib::mPtr->wc_AesKeyWrap(key, keySz, in, inSz, out, outSz, iv);
    }

    int wc_AesKeyUnWrap(const byte* key,
                        word32 keySz,
                        const byte* in,
                        word32 inSz,
                        byte* out,
                        word32 outSz,
                        const byte* iv)
    {
        return MockWolfsslLib::mPtr->wc_AesKeyUnWrap(key, keySz, in, inSz, out, outSz, iv);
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
        return 0;
    }

    int wc_RNG_GenerateBlock(WC_RNG* rng, byte* b, word32 sz)
    {
        return MockWolfsslLib::mPtr->wc_RNG_GenerateBlock(rng, b, sz);
    }

    int wc_PBKDF2(byte* output,
                  const byte* passwd,
                  int pLen,
                  const byte* salt,
                  int sLen,
                  int iterations,
                  int kLen,
                  int typeH)
    {
        return MockWolfsslLib::mPtr
            ->wc_PBKDF2(output, passwd, pLen, salt, sLen, iterations, kLen, typeH);
    }

    int wc_CmacFinal(Cmac* cmac, byte* out, word32* outSz)
    {
        return MockWolfsslLib::mPtr->wc_CmacFinal(cmac, out, outSz);
    }

    int wc_GmacUpdate(Gmac* gmac,
                      const byte* iv,
                      word32 ivSz,
                      const byte* authIn,
                      word32 authInSz,
                      byte* authTag,
                      word32 authTagSz)
    {
        return MockWolfsslLib::mPtr
            ->wc_GmacUpdate(gmac, iv, ivSz, authIn, authInSz, authTag, authTagSz);
    }

    int wc_GmacSetKey(Gmac* gmac, const byte* key, word32 len)
    {
        return MockWolfsslLib::mPtr->wc_GmacSetKey(gmac, key, len);
    }

    int wc_CmacUpdate(Cmac* cmac, const byte* in, word32 inSz)
    {
        return MockWolfsslLib::mPtr->wc_CmacUpdate(cmac, in, inSz);
    }

    int wc_InitCmac(Cmac* cmac, const byte* key, word32 keySz, int type, void* unused)
    {
        return MockWolfsslLib::mPtr->wc_InitCmac(cmac, key, keySz, type, unused);
    }

    int wc_ecc_export_private_raw(ecc_key* key,
                                  byte* qx,
                                  word32* qxLen,
                                  byte* qy,
                                  word32* qyLen,
                                  byte* d,
                                  word32* dLen)
    {
        return MockWolfsslLib::mPtr->wc_ecc_export_private_raw(key, qx, qxLen, qy, qyLen, d, dLen);
    }

    int wc_ecc_check_key(ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_check_key(key);
    }

    int wc_ecc_make_key(WC_RNG* rng, int keysize, ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_make_key(rng, keysize, key);
    }

    int wc_ecc_make_key_ex(WC_RNG* rng, int keysize, ecc_key* key, int curve_id)
    {
        return MockWolfsslLib::mPtr->wc_ecc_make_key_ex(rng, keysize, key, curve_id);
    }

    int wc_ecc_init(ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_init(key);
    }

    int wc_ed25519_init(ed25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ed25519_init(key);
    }

    int wc_ecc_free(ecc_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ecc_free(key);
    }

    void wc_ed25519_free(ed25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ed25519_free(key);
    }

    int wc_ed25519_export_private(ed25519_key* key, byte* out, word32* outLen)
    {
        return MockWolfsslLib::mPtr->wc_ed25519_export_private(key, out, outLen);
    }

    int
    wc_curve25519_export_private_raw_ex(curve25519_key* key, byte* out, word32* outLen, int endian)
    {
        return MockWolfsslLib::mPtr->wc_curve25519_export_private_raw_ex(key, out, outLen, endian);
    }

    int wc_curve25519_export_public_ex(curve25519_key* key, byte* out, word32* outLen, int endian)
    {
        return MockWolfsslLib::mPtr->wc_curve25519_export_public_ex(key, out, outLen, endian);
    }

    int wc_ed25519_export_public(ed25519_key* key, byte* out, word32* outLen)
    {
        return MockWolfsslLib::mPtr->wc_ed25519_export_public(key, out, outLen);
    }

    int wc_curve25519_make_key(WC_RNG* rng, int keysize, curve25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_curve25519_make_key(rng, keysize, key);
    }

    int wc_ed25519_make_key(WC_RNG* rng, int keysize, ed25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ed25519_make_key(rng, keysize, key);
    }

    int wc_InitRsaKey(RsaKey* key, void* heap)
    {
        return MockWolfsslLib::mPtr->wc_InitRsaKey(key, heap);
    }

    int wc_MakeRsaKey(RsaKey* key, int size, long e, WC_RNG* rng)
    {
        return MockWolfsslLib::mPtr->wc_MakeRsaKey(key, size, e, rng);
    }

    int wc_RsaKeyToDer(RsaKey* key, byte* output, word32 inLen)
    {
        return MockWolfsslLib::mPtr->wc_RsaKeyToDer(key, output, inLen);
    }

    int wc_curve25519_init(curve25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_curve25519_init(key);
    }

    int wc_ecc_export_private_only(ecc_key* key, byte* out, word32* outLen)
    {
        return MockWolfsslLib::mPtr->wc_ecc_export_private_only(key, out, outLen);
    }

    int wc_ecc_export_x963(ecc_key* key, byte* out, word32* outLen)
    {
        return MockWolfsslLib::mPtr->wc_ecc_export_x963(key, out, outLen);
    }

    void wc_curve25519_free(curve25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_curve25519_free(key);
    }

    int wc_FreeRsaKey(RsaKey* key)
    {
        return MockWolfsslLib::mPtr->wc_FreeRsaKey(key);
    }

    int wc_RsaPrivateKeyDecode(const byte* input, word32* inOutIdx, RsaKey* key, word32 inSz)
    {
        return MockWolfsslLib::mPtr->wc_RsaPrivateKeyDecode(input, inOutIdx, key, inSz);
    }

    int wc_AesSetKey(Aes* aes, const byte* userKey, word32 keylen, const byte* iv, int dir)
    {
        return MockWolfsslLib::mPtr->wc_AesSetKey(aes, userKey, keylen, iv, dir);
    }

    int wc_RsaPublicKeyDerSize(RsaKey* key, int with_header)
    {
        return MockWolfsslLib::mPtr->wc_RsaPublicKeyDerSize(key, with_header);
    }

    int wc_HKDF(int type,
                const byte* inKey,
                word32 inKeySz,
                const byte* salt,
                word32 saltSz,
                const byte* info,
                word32 infoSz,
                byte* out,
                word32 outSz)
    {
        return MockWolfsslLib::mPtr
            ->wc_HKDF(type, inKey, inKeySz, salt, saltSz, info, infoSz, out, outSz);
    }

    int wc_HmacSetKey(Hmac* hmac, int type, const byte* key, word32 keySz)
    {
        return MockWolfsslLib::mPtr->wc_HmacSetKey(hmac, type, key, keySz);
    }

    int wc_HmacUpdate(Hmac* hmac, const byte* in, word32 sz)
    {
        return MockWolfsslLib::mPtr->wc_HmacUpdate(hmac, in, sz);
    }

    int wc_HmacFinal(Hmac* hmac, byte* out)
    {
        return MockWolfsslLib::mPtr->wc_HmacFinal(hmac, out);
    }

    int
    wc_curve25519_import_public_ex(const byte* in, word32 inLen, curve25519_key* key, int endian)
    {
        return MockWolfsslLib::mPtr->wc_curve25519_import_public_ex(in, inLen, key, endian);
    }

    int wc_ed25519_import_public(const byte* in, word32 inLen, ed25519_key* key)
    {
        return MockWolfsslLib::mPtr->wc_ed25519_import_public(in, inLen, key);
    }

    int wc_ecc_import_raw(ecc_key* key,
                          const char* qx,
                          const char* qy,
                          const char* d,
                          const char* curveName)
    {
        return MockWolfsslLib::mPtr->wc_ecc_import_raw(key, qx, qy, d, curveName);
    }

    int wc_RsaPublicKeyDecode(const byte* input, word32* inOutIdx, RsaKey* key, word32 inSz)
    {
        return MockWolfsslLib::mPtr->wc_RsaPublicKeyDecode(input, inOutIdx, key, inSz);
    }

    int wc_RsaKeyToPublicDer_ex(RsaKey* key, byte* output, word32 inLen, int with_header)
    {
        return MockWolfsslLib::mPtr->wc_RsaKeyToPublicDer_ex(key, output, inLen, with_header);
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

    int wc_RsaFlattenPublicKey(RsaKey* key, byte* e, word32* eSz, byte* n, word32* nSz)
    {
        return MockWolfsslLib::mPtr->wc_RsaFlattenPublicKey(key, e, eSz, n, nSz);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
