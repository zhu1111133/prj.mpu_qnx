/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_SRC_ENTRYPOINT_ICRYPTOPROVIDERREGISTRY_HPP
#define CRYPTO_API_SRC_ENTRYPOINT_ICRYPTOPROVIDERREGISTRY_HPP

#include "CryptoGlobalMemoryPool.hpp"
#include "CryptoProvidersIds.hpp"
#include "ara/core/result.h"

namespace ara
{
namespace crypto
{
class ICryptoProviderRegistry
{
public:
    /// @brief ctor
    ICryptoProviderRegistry() = default;

    /// @brief dtor
    virtual ~ICryptoProviderRegistry() = default;

    /// @brief Initialize the registry
    virtual core::Result<void> Init() = 0;

    /// Initialize the registry
    virtual void Deinit() = 0;

    /// @brief Get provider ID for given instance specifier
    virtual core::Result<ipc::crypto_providers::CryptoProviderId>
    GetProviderId(const PmrString& iSpecify) const = 0;

protected:
    ICryptoProviderRegistry(const ICryptoProviderRegistry&) = default;
    ICryptoProviderRegistry& operator=(const ICryptoProviderRegistry&) = default;
    ICryptoProviderRegistry(ICryptoProviderRegistry&&) = default;
    ICryptoProviderRegistry& operator=(ICryptoProviderRegistry&&) = default;
};

} // namespace crypto
} // namespace ara

#endif
