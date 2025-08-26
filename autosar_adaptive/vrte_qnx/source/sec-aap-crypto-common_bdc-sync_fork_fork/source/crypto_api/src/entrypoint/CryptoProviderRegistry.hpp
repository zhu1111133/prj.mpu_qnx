/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_SRC_ENTRYPOINT_CRYPTOPROVIDERREGISTRY_HPP
#define CRYPTO_API_SRC_ENTRYPOINT_CRYPTOPROVIDERREGISTRY_HPP

#include <mutex>

#include "Connection.hpp"
#include "CryptoGlobalMemoryPool.hpp"
#include "CryptoProviderRegistryHandler.hpp"
#include "ICryptoProviderRegistry.hpp"
#include "ara/core/map.h"

namespace ara
{
namespace crypto
{

class CryptoProviderRegistry final : public ICryptoProviderRegistry
{
public:
    /// Initialize the registry
    core::Result<void> Init() override;

    void Deinit() override;

    /// Get provider ID for given instance specifier
    core::Result<ipc::crypto_providers::CryptoProviderId>
    GetProviderId(const PmrString& iSpecify) const override;

    /// Max number of mappings stored in cache
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] used in this file; PWI #49860
    static constexpr size_t kMaxCacheLen{20U};

private:
    /// Data stored for each mapping
    struct Mapping
    {
        using Uptr = std::unique_ptr<Mapping>;

        /// CryptoProvider InstanceSpecifier string
        PmrString ispec{GlobalMemoryPool::get().get_memory_resource()};

        /// CryptoProvider ID
        ipc::crypto_providers::CryptoProviderId id{};
    };

    /// syncs access to cache
    mutable std::mutex mMutex{};

    /// current index in mapping cache
    /// goes back to 0 when cache is full
    mutable size_t mIndex{0U};

    /// container which stores cached mappings
    /// stores pointers to Mapping to avoid crashes on deinit
    mutable core::Array<Mapping::Uptr, kMaxCacheLen> mCache{};

    std::unique_ptr<CryptoProviderRegistryHandler> mHandler{};
};

} // namespace crypto
} // namespace ara

#endif
