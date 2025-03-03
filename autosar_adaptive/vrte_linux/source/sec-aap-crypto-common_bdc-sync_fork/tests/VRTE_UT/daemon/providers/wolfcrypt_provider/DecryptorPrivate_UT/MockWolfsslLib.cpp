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
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
