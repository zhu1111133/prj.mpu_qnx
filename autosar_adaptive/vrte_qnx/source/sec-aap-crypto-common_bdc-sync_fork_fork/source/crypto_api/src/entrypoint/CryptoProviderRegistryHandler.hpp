/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_SRC_ENTRYPOINT_CRYPTOPROVIDERREGISTRYHANDLER_HPP
#define CRYPTO_API_SRC_ENTRYPOINT_CRYPTOPROVIDERREGISTRYHANDLER_HPP

#include "CryptoHandlerCommon.hpp"

#include "ara/core/instance_specifier.h"

namespace ara
{
namespace crypto
{

class CryptoProviderRegistryHandler : public cryp::CryptoHandlerCommon
{
public:
    /// @brief Constructor.
    using CryptoHandlerCommon::CryptoHandlerCommon;

    /// @brief Send request to daemon to fetch Crypto Provider ID from instance specifier
    /// @return A string encoding of the information above
    core::Result<ipc::crypto_providers::CryptoProviderId>
    GetProviderId(core::StringView iSpecify) const noexcept;
};

} // namespace crypto
} // namespace ara

#endif
