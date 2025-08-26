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
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
