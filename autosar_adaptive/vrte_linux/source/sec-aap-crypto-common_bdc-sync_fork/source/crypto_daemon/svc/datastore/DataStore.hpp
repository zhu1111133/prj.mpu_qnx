#ifndef CRYPTO_SERVICE_SVC_DATASTORE_DATASTORE_HPP_
#define CRYPTO_SERVICE_SVC_DATASTORE_DATASTORE_HPP_

#include <mutex>
#include <unordered_map>

#include "HashFunc.hpp"
#include "Kdf.hpp"
#include "KeyWrapper.hpp"

namespace svc
{
namespace crypto
{
namespace datastore
{
template<typename T>
class DataStore
{
public:
    void Add(std::uint64_t id)
    {
        std::unique_lock<std::mutex> l(mMutex);
        mData[id] = std::make_shared<T>();
    }

    void Remove(std::uint64_t id)
    {
        std::unique_lock<std::mutex> l(mMutex);
        static_cast<void>(mData.erase(id));
    }

    std::shared_ptr<T> Get(std::uint64_t id)
    {
        std::unique_lock<std::mutex> l(mMutex);
        auto it = mData.find(id);
        if (it == mData.end())
        {
            return {};
        }
        return it->second;
    }

private:
    std::mutex mMutex{};
    std::unordered_map<std::uint64_t, std::shared_ptr<T>> mData{};
};

class Instance
{
public:
    DataStore<kdf::DataWrapper> Kdf{};
    DataStore<hashfunc::DataWrapper> HashFunc{};
    DataStore<keywrapper::DataWrapper> KeyWrapper{};
};

Instance& GetInstance();

} // namespace datastore

} // namespace crypto
} // namespace svc
#endif
