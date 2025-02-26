/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_DATASTORE_KDF_HPP_
#define CRYPTO_SERVICE_SVC_DATASTORE_KDF_HPP_

#include <memory>
#include <mutex>
#include <vector>

#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/mem_region.h"

namespace svc
{
namespace crypto
{
namespace datastore
{
namespace kdf
{
/// @brief Structure for all initialized data
struct Data
{
    ara::crypto::CryptoAlgId algId{ara::crypto::kAlgIdUndefined};
    std::vector<std::uint8_t> salt{};
    std::uint32_t srcKmId{0U};
    ara::crypto::CryptoAlgId targetAlgId{ara::crypto::kAlgIdUndefined};
    std::size_t targetKeySize{0U};
    ara::crypto::AllowedUsageFlags targetAllowedUsage{0U};
    std::uint32_t iterations{0U};
    std::vector<std::uint8_t> ctxLabel{};
};

/// @brief Class with methods for wrapping data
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

    void SetAlgId(std::uint64_t algId)
    {
        std::unique_lock<std::mutex> l{mMutex};
        mData.algId = algId;
    }

    void SetSalt(ara::crypto::ReadOnlyMemRegion salt)
    {
        std::unique_lock<std::mutex> l{mMutex};
        mData.salt.assign(salt.cbegin(), salt.cend());
    }

    void SetSrcKMId(std::uint32_t srcKMId)
    {
        std::unique_lock<std::mutex> l{mMutex};
        mData.srcKmId = srcKMId;
    }

    void SetTargetAlgId(std::uint64_t algId)
    {
        std::unique_lock<std::mutex> l{mMutex};
        mData.targetAlgId = algId;
    }

    void SetTargetKeySize(std::size_t keySize)
    {
        std::unique_lock<std::mutex> l{mMutex};
        mData.targetKeySize = keySize;
    }

    void SetTargetAllowedUsage(ara::crypto::AllowedUsageFlags usage)
    {
        std::unique_lock<std::mutex> l{mMutex};
        mData.targetAllowedUsage = usage;
    }

    void SetIterations(std::uint32_t iterations)
    {
        std::unique_lock<std::mutex> l{mMutex};
        mData.iterations = iterations;
    }

    void SetCtxLabel(ara::crypto::ReadOnlyMemRegion ctxLabel)
    {
        std::unique_lock<std::mutex> l{mMutex};
        mData.ctxLabel.assign(ctxLabel.cbegin(), ctxLabel.cend());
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

} // namespace kdf
} // namespace datastore
} // namespace crypto
} // namespace svc

#endif
