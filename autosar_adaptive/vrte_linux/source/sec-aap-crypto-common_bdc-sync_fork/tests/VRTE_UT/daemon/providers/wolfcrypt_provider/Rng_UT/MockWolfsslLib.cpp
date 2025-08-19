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

    int wc_RNG_GenerateBlock(WC_RNG* rng, byte* out, word32 sz)
    {
        return MockWolfsslLib::mPtr->wc_RNG_GenerateBlock(rng, out, sz);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
