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

    int mp_cmp(const mp_int* a, const mp_int* b)
    {
        return MockWolfsslLib::mPtr->mp_cmp(a, b);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
