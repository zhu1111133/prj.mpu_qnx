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
};

MockWolfsslLib::~MockWolfsslLib()
{
    mPtr = nullptr;
};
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

    void wc_AesDecryptDirect(Aes* aes, byte* out, const byte* in)
    {
        return MockWolfsslLib::mPtr->wc_AesDecryptDirect(aes, out, in);
    }

    void wc_AesEncryptDirect(Aes* aes, byte* out, const byte* in)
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

    int mp_read_unsigned_bin(mp_int* a, const unsigned char* b, int c)
    {
        return MockWolfsslLib::mPtr->mp_read_unsigned_bin(a, b, c);
    }

    int mp_to_unsigned_bin(mp_int* a, unsigned char* b)
    {
        return MockWolfsslLib::mPtr->mp_to_unsigned_bin(a, b);
    }

    void mp_clear(mp_int* a)
    {
        return MockWolfsslLib::mPtr->mp_clear(a);
    }

    int mp_mod(mp_int* a, mp_int* b, mp_int* c)
    {
        return MockWolfsslLib::mPtr->mp_mod(a, b, c);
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

    int mp_to_unsigned_bin_len(mp_int* a, unsigned char* b, int c)
    {
        return MockWolfsslLib::mPtr->mp_to_unsigned_bin_len(a, b, c);
    }

    int mp_cmp(mp_int* a, mp_int* b)
    {
        return MockWolfsslLib::mPtr->mp_cmp(a, b);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
