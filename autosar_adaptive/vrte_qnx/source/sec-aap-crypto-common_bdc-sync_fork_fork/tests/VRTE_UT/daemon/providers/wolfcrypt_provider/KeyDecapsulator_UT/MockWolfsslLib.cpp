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

    int wc_RsaSetRNG(RsaKey* key, WC_RNG* rng)
    {
        return MockWolfsslLib::mPtr->wc_RsaSetRNG(key, rng);
    }

    int wc_RsaPrivateDecrypt(const byte* in, word32 inLen, byte* out, word32 outLen, RsaKey* key)
    {
        return MockWolfsslLib::mPtr->wc_RsaPrivateDecrypt(in, inLen, out, outLen, key);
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
