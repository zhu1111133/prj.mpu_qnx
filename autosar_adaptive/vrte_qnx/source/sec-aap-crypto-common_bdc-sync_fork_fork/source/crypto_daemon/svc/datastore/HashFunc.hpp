/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_DATASTORE_HASHFUNC_HPP_
#define CRYPTO_SERVICE_SVC_DATASTORE_HASHFUNC_HPP_

#include <memory>
#include <mutex>
#include <vector>

#include "CryptoLog.hpp"
#include "SafeMemFunctions.hpp"
#include "ara/crypto/common/mem_region.h"

namespace svc
{
namespace crypto
{
namespace datastore
{
namespace hashfunc
{

struct Data
{
    /// @brief digest vector
    std::vector<std::uint8_t> Digest{};
};

/// @brief wrapping data
class DataWrapper
{
public:
    /// @brief shared pointer of type DataWrapper
    using Sptr = std::shared_ptr<DataWrapper>;

    void Set(const Data& data)
    {
        std::unique_lock<std::mutex> l{mMutex};
        mData = data;
    }

    void SetDigest(ara::crypto::ReadOnlyMemRegion digest)
    {
        std::unique_lock<std::mutex> l{mMutex};
        mData.Digest.assign(digest.cbegin(), digest.cend());
    }

    Data Get() const
    {
        std::unique_lock<std::mutex> l{mMutex};
        return mData;
    }

    bool GetDigest(std::uint8_t* digest, size_t& digestSize) const
    {
        std::unique_lock<std::mutex> l{mMutex};
        const ara::core::Span<uint8_t> buf{digest, digestSize};
        auto copyRes = ara::crypto::util::safemem::Copy(buf, mData.Digest, mData.Digest.size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy";
            return false;
        }
        digestSize = mData.Digest.size();
        return true;
    }

private:
    /// @brief sincronizes access to data
    mutable std::mutex mMutex{};

    /// @brief data variable
    Data mData{};
};

} // namespace hashfunc
} // namespace datastore
} // namespace crypto
} // namespace svc

#endif
