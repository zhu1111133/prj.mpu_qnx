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

    int wc_RsaKeyToPublicDer(RsaKey* key, byte* output, word32 inLen)
    {
        return MockWolfsslLib::mPtr->wc_RsaKeyToPublicDer(key, output, inLen);
    }

    int wc_RsaPublicKeyDerSize(RsaKey* key, int with_header)
    {
        return MockWolfsslLib::mPtr->wc_RsaPublicKeyDerSize(key, with_header);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
