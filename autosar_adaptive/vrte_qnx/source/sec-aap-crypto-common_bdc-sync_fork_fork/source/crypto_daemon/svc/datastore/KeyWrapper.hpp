/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_DATASTORE_KEYWRAPPER_HPP_
#define CRYPTO_SERVICE_SVC_DATASTORE_KEYWRAPPER_HPP_

#include <memory>
#include <mutex>

namespace svc
{
namespace crypto
{
namespace datastore
{
namespace keywrapper
{
struct Data
{
    /// @brief key id
    std::uint32_t KeyId{0U};
};

/// @brief Class with methods for wrapping data
class DataWrapper
{
public:
    /// @brief shared pointer of type DataWrapper
    using Sptr = std::shared_ptr<DataWrapper>;

    void Set(const Data data)
    {
        std::unique_lock<std::mutex> l{mMutex};
        mData = data;
    }

    void SetKey(std::uint32_t id)
    {
        std::unique_lock<std::mutex> l{mMutex};
        mData.KeyId = id;
    }

    Data Get() const
    {
        std::unique_lock<std::mutex> l{mMutex};
        return mData;
    }

private:
    /// @brief sincronizes access to data
    mutable std::mutex mMutex{};

    /// @brief Data variable
    Data mData{};
};

} // namespace keywrapper
} // namespace datastore
} // namespace crypto
} // namespace svc

#endif
