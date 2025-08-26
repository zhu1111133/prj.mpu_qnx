/// @copyright (c) 2024 ETAS GmbH . All rights reserved.#
/// @file

#ifndef TLS_INC_PUBLIC_TLSCONTEXT_HPP
#define TLS_INC_PUBLIC_TLSCONTEXT_HPP

#include "TlsEndpoint.hpp"
#include "TlsTypes.hpp"
#include "ara/core/optional.h"
#include "ara/core/result.h"
#include "tlscertmanager/CertManager.hpp"
#include "tlspskmanager/PskManager.hpp"

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace tls
{
namespace tlsendpoint
{
/// @brief Interface for Tls Context
/// @details APIs are used by the users to setup server, client or certificate/PSK management
class TlsContext
{
public:
    using Uptr = std::unique_ptr<TlsContext>;

    /// @brief Initialize the TLS context and the associated protocol library
    /// @return Ok on Success
    /// @retval TlsReturnCode:kProtocolLibraryError when initialisation has failed
    virtual ara::core::Result<void> Initialize() = 0;

    /// @brief Sets the protocol to use (TLS or DTLS)
    /// @param[in] protocol Protocol type. Default value is Tls
    /// @return Ok on Success
    /// @retval TlsReturnCode:kUnsupported when protocol set is unsupported
    virtual ara::core::Result<void> SetProtocol(Protocol protocol = kTls) = 0;

    /// @brief Sets the protocol version to use. If set, will be chosen as highest version
    /// @param[in] version Version
    /// @return Ok
    virtual ara::core::Result<void> SetProtocolVersion(Version version) = 0;

    /// @brief This will set the minimum protocol version. So min-version to set-version will be
    /// considered
    /// @param[in] version Minimum version
    /// @return Ok
    virtual ara::core::Result<void> SetMinimumProtocolVersion(Version version) = 0;

    /// @brief Create a server endpoint with the selected protocol and version
    /// @return A unique pointer to the sever endpoint
    /// @retval TlsReturnCode:kProtocolLibraryError when initialisation was not done
    /// @retval TlsReturnCode:kUnsupported when protocol chosen is unsupported
    /// @retval TlsReturnCode:kVersionMismatch when version setting are incorrect
    /// @retval TlsReturnCode:kCtxNotInitialized when server context cannot be created
    virtual ara::core::Result<TlsEndpoint::Uptr> CreateServer() = 0;

    /// @brief Create a client endpoint with selected protocol and version
    /// @return A unique pointer to the client endpoint
    /// @retval TlsReturnCode:kProtocolLibraryError when initialisation was not done
    /// @retval TlsReturnCode:kUnsupported when protocol chosen is unsupported
    /// @retval TlsReturnCode:kVersionMismatch when version setting are incorrect
    /// @retval TlsReturnCode:kCtxNotInitialized when client context cannot be created
    virtual ara::core::Result<TlsEndpoint::Uptr> CreateClient() = 0;

    /// @brief Get the instance of the Cert manager to add or remove certificates
    /// @return Shared pointer to the Cert manager
    virtual ara::core::Result<tlscertmanager::CertManager::Sptr> GetCertManager() = 0;

    /// @brief Get the instance of the PSK manager tp add or remove the PSK
    /// @return Shared pointer to the PSK Manager
    // virtual ara::core::Result<PskManager::Sptr> GetPskManager() = 0;

    virtual ~TlsContext() = default;
};

} // namespace tlsendpoint
} // namespace tls
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif
