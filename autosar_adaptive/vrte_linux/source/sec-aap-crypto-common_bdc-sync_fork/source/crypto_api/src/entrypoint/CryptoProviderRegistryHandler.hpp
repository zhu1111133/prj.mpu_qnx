#ifndef CRYPTO_API_SRC_ENTRYPOINT_CRYPTOPROVIDERREGISTRYHANDLER_HPP
#define CRYPTO_API_SRC_ENTRYPOINT_CRYPTOPROVIDERREGISTRYHANDLER_HPP

#include "CryptoHandlerCommon.hpp"

#include "ara/core/string.h"

namespace ara
{
namespace crypto
{

class CryptoProviderRegistryHandler : public cryp::CryptoHandlerCommon
{
public:
    /// @brief Constructor.
    CryptoProviderRegistryHandler(ipc::Connection::Uptr&& conn) noexcept;

    /// @brief Send request to daemon to fetch providers info(mapping from instance specifier to
    /// provider ID)
    /// @return A string encoding of the information above
    core::Result<core::String> GetProviders() const noexcept;
};

} // namespace crypto
} // namespace ara

#endif
