/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_SRC_ENTRYPOINT_CRYPTOPROVIDERREGISTRYFACTORY_HPP
#define CRYPTO_API_SRC_ENTRYPOINT_CRYPTOPROVIDERREGISTRYFACTORY_HPP

#include "ICryptoProviderRegistry.hpp"

namespace ara
{
namespace crypto
{

class CryptoProviderRegistryFactory
{
public:
    /// @brief Get instance of CryptoProvider registry
    static ICryptoProviderRegistry& GetInstance();
};

} // namespace crypto
} // namespace ara

#endif
