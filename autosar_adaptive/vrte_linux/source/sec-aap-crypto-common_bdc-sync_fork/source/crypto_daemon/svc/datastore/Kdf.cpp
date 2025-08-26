#include "datastore/Kdf.hpp"
#include <array>

namespace svc
{
namespace crypto
{
namespace datastore
{
namespace kdf
{
static const std::array<std::uint8_t, 4> kDefaultSalt {{0x11U, 0x22U, 0x33U, 0x44U}};

void DataWrapper::Set(const Data& data)
{
    std::unique_lock<std::mutex> l(mMutex);
    mData = data;
    if (mData.Salt.empty())
    {
        mData.Salt.assign(kDefaultSalt.data(), kDefaultSalt.data() + kDefaultSalt.size());
    }
}

void DataWrapper::SetSalt(const std::uint8_t* buf, std::size_t len)
{
    std::unique_lock<std::mutex> l(mMutex);
    mData.Salt.assign(buf, buf + len);
}

void DataWrapper::SetSrcKMId(std::uint32_t srcKMId)
{
    std::unique_lock<std::mutex> l(mMutex);
    mData.SrcKmId = srcKMId;
}

void DataWrapper::SetAlgId(std::uint64_t algId)
{
    std::unique_lock<std::mutex> l(mMutex);
    mData.AlgId = algId;
}

void DataWrapper::SetKeySize(std::size_t keySize)
{
    std::unique_lock<std::mutex> l(mMutex);
    mData.KeySize = keySize;
}

void DataWrapper::SetIterations(std::uint32_t iterations)
{
    std::unique_lock<std::mutex> l(mMutex);
    mData.Iterations = iterations;
}

Data DataWrapper::Get() const
{
    std::unique_lock<std::mutex> l(mMutex);
    return mData;
}

} // namespace kdf
} // namespace datastore
} // namespace crypto
} // namespace svc
