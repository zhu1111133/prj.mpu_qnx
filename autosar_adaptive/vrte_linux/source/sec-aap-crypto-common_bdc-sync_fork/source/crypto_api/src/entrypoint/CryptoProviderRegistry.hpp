#ifndef CRYPTO_API_SRC_ENTRYPOINT_CRYPTOPROVIDERREGISTRY_HPP
#define CRYPTO_API_SRC_ENTRYPOINT_CRYPTOPROVIDERREGISTRY_HPP

#include "ICryptoProviderRegistry.hpp"
#include "ara/core/map.h"

namespace ara
{
namespace crypto
{

class CryptoProviderRegistry final : public ICryptoProviderRegistry
{
public:
    /// @brief ctor
    CryptoProviderRegistry();

    /// @brief Initialize the registry
    core::Result<void> Init() override;

    /// @brief Get provider ID for given instance specifier
    core::Result<ipc::crypto_providers::CryptoProviderId>
    GetProviderId(const core::InstanceSpecifier& iSpecify) const override;

private:
    core::Map<core::InstanceSpecifier, ipc::crypto_providers::CryptoProviderId> mMapping{};
};

} // namespace crypto
} // namespace ara

#endif
