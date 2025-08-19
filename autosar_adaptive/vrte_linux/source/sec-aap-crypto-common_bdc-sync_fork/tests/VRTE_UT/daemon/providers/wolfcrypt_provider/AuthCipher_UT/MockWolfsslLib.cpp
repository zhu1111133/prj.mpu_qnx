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

    int wc_AesGcmSetKey(Aes* aes, const byte* key, word32 len)
    {
        return MockWolfsslLib::mPtr->wc_AesGcmSetKey(aes, key, len);
    }

    int wc_AesGcmEncrypt(Aes* aes,
                         byte* out,
                         const byte* in,
                         word32 sz,
                         const byte* iv,
                         word32 ivSz,
                         byte* authTag,
                         word32 authTagSz,
                         const byte* authIn,
                         word32 authInSz)
    {
        return MockWolfsslLib::mPtr
            ->wc_AesGcmEncrypt(aes, out, in, sz, iv, ivSz, authTag, authTagSz, authIn, authInSz);
    }

    int wc_AesGcmDecrypt(Aes* aes,
                         byte* out,
                         const byte* in,
                         word32 sz,
                         const byte* iv,
                         word32 ivSz,
                         const byte* authTag,
                         word32 authTagSz,
                         const byte* authIn,
                         word32 authInSz)
    {
        return MockWolfsslLib::mPtr
            ->wc_AesGcmDecrypt(aes, out, in, sz, iv, ivSz, authTag, authTagSz, authIn, authInSz);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
