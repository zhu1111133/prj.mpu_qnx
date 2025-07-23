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

    int wc_RNG_GenerateBlock(WC_RNG* rng, byte* out, word32 sz)
    {
        return MockWolfsslLib::mPtr->wc_RNG_GenerateBlock(rng, out, sz);
    }

    int wc_InitRsaKey(RsaKey* key, void* heap)
    {
        return MockWolfsslLib::mPtr->wc_InitRsaKey(key, heap);
    }

    int wc_FreeRsaKey(RsaKey* key)
    {
        return MockWolfsslLib::mPtr->wc_FreeRsaKey(key);
    }

    int wc_RsaFunction(const byte* in,
                       word32 inLen,
                       byte* out,
                       word32* outLen,
                       int type,
                       RsaKey* key,
                       WC_RNG* rng)
    {
        return MockWolfsslLib::mPtr->wc_RsaFunction(in, inLen, out, outLen, type, key, rng);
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

    int mp_init(mp_int* a)
    {
        return MockWolfsslLib::mPtr->mp_init(a);
    }

    int mp_read_unsigned_bin(mp_int* a, const byte* in, word32 inSz)
    {
        return MockWolfsslLib::mPtr->mp_read_unsigned_bin(a, in, inSz);
    }

    int mp_to_unsigned_bin(const mp_int* a, byte* out)
    {
        return MockWolfsslLib::mPtr->mp_to_unsigned_bin(a, out);
    }

    void mp_clear(mp_int* a)
    {
        return MockWolfsslLib::mPtr->mp_clear(a);
    }

    int mp_mod(const mp_int* a, const mp_int* m, mp_int* r)
    {
        return MockWolfsslLib::mPtr->mp_mod(a, m, r);
    }

    int wc_RsaPublicKeyDecode(const byte* input, word32* inOutIdx, RsaKey* key, word32 len)
    {
        return MockWolfsslLib::mPtr->wc_RsaPublicKeyDecode(input, inOutIdx, key, len);
    }

    int wc_RsaPublicEncrypt(const byte* in,
                            word32 inLen,
                            byte* out,
                            word32 outLen,
                            RsaKey* key,
                            WC_RNG* rng)
    {
        return MockWolfsslLib::mPtr->wc_RsaPublicEncrypt(in, inLen, out, outLen, key, rng);
    }

    int mp_to_unsigned_bin_len(const mp_int* a, byte* out, int outSz)
    {
        return MockWolfsslLib::mPtr->mp_to_unsigned_bin_len(a, out, outSz);
    }

    int mp_cmp(const mp_int* a, const mp_int* b)
    {
        return MockWolfsslLib::mPtr->mp_cmp(a, b);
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
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
