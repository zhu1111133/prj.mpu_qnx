#include "datastore/HashFunc.hpp"

#include "SafeMemFunctions.hpp"

namespace svc
{
namespace crypto
{
namespace datastore
{
namespace hashfunc
{

void DataWrapper::Set(const Data& data)
{
    std::unique_lock<std::mutex> l(mMutex);
    mData = data;
}

void DataWrapper::SetDigest(const std::vector<std::uint8_t>& digest)
{
    std::unique_lock<std::mutex> l(mMutex);
    mData.Digest = digest;
}

Data DataWrapper::Get() const
{
    std::unique_lock<std::mutex> l(mMutex);
    return mData;
}

bool DataWrapper::GetDigest(std::uint8_t* digest, size_t& digestSize) const
{
    std::unique_lock<std::mutex> l(mMutex);
    if (mData.Digest.empty())
    {
        return false;
    }
    const ara::core::Span<uint8_t> buf{digest, digestSize};
    auto copyRes = ara::crypto::util::safemem::Copy(buf, mData.Digest, mData.Digest.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy");
        return false;
    }
    digestSize = mData.Digest.size();
    return true;
}

} // namespace hashfunc
} // namespace datastore
} // namespace crypto
} // namespace svc
