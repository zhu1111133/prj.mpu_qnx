#include "datastore/KeyWrapper.hpp"

#include <cstring>

namespace svc
{
namespace crypto
{
namespace datastore
{
namespace keywrapper
{
void DataWrapper::Set(const Data data)
{
    std::unique_lock<std::mutex> l(mMutex);
    mData = data;
}

void DataWrapper::SetKey(std::uint32_t id)
{
    std::unique_lock<std::mutex> l(mMutex);
    mData.KeyId = id;
}

Data DataWrapper::Get() const
{
    std::unique_lock<std::mutex> l(mMutex);
    return mData;
}

} // namespace keywrapper
} // namespace datastore
} // namespace crypto
} // namespace svc
