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
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
