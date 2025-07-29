/// @copyright (c) 2024 ETAS GmbH . All rights reserved.
/// @file

#ifndef TLS_INC_PUBLIC_TLSENDPOINT_HPP
#define TLS_INC_PUBLIC_TLSENDPOINT_HPP

#include "TlsErrorHandler.hpp"
#include "TlsSecureEndpoint.hpp"
#include "TlsSocket.hpp"
#include "TlsTypes.hpp"
#include "ara/core/optional.h"
#include "ara/core/result.h"
#include "tlsciphersuitemanager/CipherSuiteConfig.hpp"
#include <functional>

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
class TlsEndpoint
{
public:
    using Uptr = std::unique_ptr<TlsEndpoint>;

    /// @brief Callback function type for registering a Read callback
    using ReadCallbackHandle = std::function<
        ara::core::Result<std::int32_t>(std::uint32_t, ReadWriteMemRegion&, TlsSocket::Sptr)>;

    /// @brief Callback function type for resgistering a Write callback
    using WriteCallbackHandle =
        std::function<ara::core::Result<std::int32_t>(const ReadOnlyMemRegion, TlsSocket::Sptr)>;

    /// @brief Callback function type for resgistering a status callback
    using ConnectionStatusCallback = std::function<void(ConnectionStatus, TlsSocket::Sptr)>;

    /// @brief Enable or disable the client authentication (mTLS)
    /// @param enable Enable or disable client authentication
    /// @return Success
    /// @note This function should be called before creating ciphersuite configuration
    /// to ensure proper validation of the cipher suite configuration is done prior
    /// creating a valid cipherSuite Configuration. If enabled later, it may result in
    /// unexpected behaviour due to faulty cipher suite configuration.
    virtual ara::core::Result<void> SetClientAuthentication(bool enable) = 0;

    /// @brief Return the Client authentication status
    /// @return status
    virtual ara::core::Result<bool> IsClientAuthenticationEnabled() noexcept = 0;

    // virtual ara::core::Result<void> SetClientAuthenticationMode() = 0;

    /// @brief Create a cipher suite configurator with the provided cipher suite ID
    /// @param suiteID Cipher suite ID (IANA)
    /// @return Unique pointer to the cipher suite configurator object
    virtual ara::core::Result<tlsciphersuitemanager::CipherSuiteConfig::Uptr>
    CreateCipherSuiteConfig(CipherSuiteID suiteID) noexcept = 0;

    /// @brief Create a cipher suite configurator with the provided cipher suite label
    /// @param cipherSuiteLabel Cipher suite label string (IANA)
    /// @return Unique pointer to the cipher suite configurator object
    virtual ara::core::Result<tlsciphersuitemanager::CipherSuiteConfig::Uptr>
    CreateCipherSuiteConfig(CipherSuiteLabel cipherSuiteLabel) noexcept = 0;

    /// @brief Sets the cipher suites to use in the communication according to the priority
    ///        Call can be called again to modify the priority and cipher suite.
    ///        If there are duplicate configId, the first occurance is used to set the  priority.
    /// @param configIds list of cipher suite with priority (0 as the highest priority)
    /// @return List for valid cipher suiteIds according to priority
    /// @retval kSetCipherListFailure No valid cipher suite is set
    virtual ara::core::Result<ara::core::Vector<CipherSuiteID>>
    SetCipherSuites(ara::core::Vector<CipherSuiteConfigId> configIds) = 0;

    /// @brief Sets the cipher suites to use in the communication according to the priority
    ///        Call can be called again to modify the priority and cipher suite
    ///        If there are suiteId, the first occurance is used to set the  priority.
    /// @param suiteIds list of cipher suite with priority (0 as the highest priority)
    /// @return List for valid cipher suiteIds according to priority
    /// @retval kSetCipherListFailure No valid cipher suite is set
    virtual ara::core::Result<ara::core::Vector<CipherSuiteID>>
    SetCipherSuites(ara::core::Vector<CipherSuiteID> suiteIds) = 0;

    /// @brief Sets the cipher suites to use in the communication according to the priority
    ///        Call can be called again to modify the priority and cipher suite.
    ///        If there are duplicate suiteLabels, the first occurance is used to set the  priority.
    /// @param suiteLabels list of cipher suite labels (IANA) with priority (0 as the highest
    /// priority)
    /// @return List for valid cipher suiteIds according to priority
    /// @retval kSetCipherListFailure No valid cipher suite is set
    virtual ara::core::Result<ara::core::Vector<CipherSuiteID>>
    SetCipherSuites(ara::core::Vector<CipherSuiteLabel> suiteLabels) = 0;

    /// @brief Sets the endpoint with all available ciphersuites configured with its given priority.
    /// If priority is not set during creation, it will be decided based on the order of creation as
    /// the priority
    /// @return List for valid cipher suiteIds according to priority
    /// @retval kSetCipherListFailure No valid cipher suite is configured
    virtual ara::core::Result<ara::core::Vector<CipherSuiteID>> SetCipherSuites() noexcept = 0;

    /// @brief Clears the set cipher suite configuration with priority. Will use the default suites
    ///        All cipher suite information will be lost. If not called explicity, all the
    ///        cipher suites created with the endpoint will be cleared when the endpoint is deleted.
    /// @return Success
    virtual ara::core::Result<void> ClearCipherSuites() = 0;

    /// @brief Set the default key exchange applicable for all the cpher suites
    /// @param algIds
    /// @return
    // virtual ara::core::Result<void> SetKeyExchangeAlgorithms(ara::core::Vector<ara::core::String>
    // algIds) = 0;

    /// @brief Creates a secured endpoint after doing a successful Handshake
    /// @return TLS secure end point object
    virtual ara::core::Result<tlsendpoint::TlsSecureEndpoint::Sptr>
    CreateSecureEndPoint(TlsSocket::Sptr f_socket = nullptr) = 0;

    /// @brief Sets the polling rate for new data during handshake and shutdown
    /// @param timeout Interval, in milliseconds, between data polls
    /// @return Success or error
    virtual ara::core::Result<void> SetPollRate(uint16_t interval) = 0;

    /// @brief Sets the socket information about the connection
    /// @param socket Information about the underlying transport layer
    /// @return Success or error
    virtual ara::core::Result<void> SetConnectionContext(TlsSocket::Sptr socket) = 0;

    /// @brief Sets a IO read callback for reading from the underlying transport layer
    ///         Will default to BSD socket read if this is not set
    /// @param ioReadCb Read callback function
    /// @param readSockCtx User socket descriptor to be provided in the callback
    /// @return return success or error code
    virtual ara::core::Result<void> SetIOReadCallback(ReadCallbackHandle ioReadCb) = 0;

    /// @brief Sets a IO Write callback for writing to the underlying transport layer
    ///         Will default to BSD socket write if this is not set
    /// @param ioReadCb Write callback function
    /// @param writeSockCtx User socket descriptor to be provided in the callback
    /// @return Success
    virtual ara::core::Result<void> SetIOWriteCallback(WriteCallbackHandle ioWriteCb) = 0;

    /// @brief Sets a connection status callback. This gets invoked when there is change is
    /// connection state
    /// @param conStatusCb
    /// @return Success
    virtual ara::core::Result<void>
    SetConnectionStatusCallback(ConnectionStatusCallback conStatusCb) = 0;

    /// @brief Selectively clears all cipher suites based on SuiteID
    /// @return Success or Error code
    virtual ara::core::Result<void> ClearCipherSuiteBySuiteId(CipherSuiteID suiteId) = 0;

    /// @brief Selectively clears all cipher suites based on Suite Label
    /// @return Success or Error code
    virtual ara::core::Result<void> ClearCipherSuiteBySuiteLabel(CipherSuiteLabel suiteLabel) = 0;

    /// @brief Selectively clears one cipher suite based on Config Id
    /// @return Success or Error code
    virtual ara::core::Result<void> ClearCipherSuiteByConfigId(CipherSuiteConfigId configId) = 0;

    virtual ~TlsEndpoint() = default;
};

} // namespace tlsendpoint
} // namespace tls
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif
