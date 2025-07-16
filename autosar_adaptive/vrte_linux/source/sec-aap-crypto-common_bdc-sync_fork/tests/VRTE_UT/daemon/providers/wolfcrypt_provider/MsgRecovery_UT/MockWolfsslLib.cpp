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

    int wc_InitRsaKey(RsaKey* key, void* heap)
    {
        return MockWolfsslLib::mPtr->wc_InitRsaKey(key, heap);
    }

    int wc_RsaSSL_Verify(const byte* in, word32 inLen, byte* out, word32 outLen, RsaKey* key)
    {
        return MockWolfsslLib::mPtr->wc_RsaSSL_Verify(in, inLen, out, outLen, key);
    }

    int wc_RsaPublicKeyDecode(const byte* input, word32* inOutIdx, RsaKey* key, word32 len)
    {
        return MockWolfsslLib::mPtr->wc_RsaPublicKeyDecode(input, inOutIdx, key, len);
    }

    int wc_FreeRsaKey(RsaKey* key)
    {
        return MockWolfsslLib::mPtr->wc_FreeRsaKey(key);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
