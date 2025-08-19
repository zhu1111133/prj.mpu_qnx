/// @copyright (c) 2024 ETAS GmbH . All rights reserved.
/// @file

#ifndef TLS_INC_PUBLIC_TLSSECUREENDPOINT_HPP
#define TLS_INC_PUBLIC_TLSSECUREENDPOINT_HPP

#include "TlsTypes.hpp"
#include "ara/core/optional.h"
#include "ara/core/result.h"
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
class TlsSecureEndpoint
{
public:
    using Sptr = std::shared_ptr<TlsSecureEndpoint>;

    /// @brief Sends the application data securely to the peer
    /// @param[in] in User data to be a transmitted
    /// @return Number of byte transmitted
    /// @retval TlsReturnCode:kSendBufferError when input buffer is too large (> UINT32)
    /// @retval TlsReturnCode:kSendFailure when send failed
    virtual ara::core::Result<std::uint32_t> Send(const ReadOnlyMemRegion in) = 0;

    /// @brief Receive the data send by the peer
    /// @param[in] size Size of the data to be read
    /// @param[out] out Buffer to output the data
    /// @return Number of bytes of data actually read
    /// @retval TlsReturnCode:kReceiveBufferError when out buffer is smaller than size to
    /// recieve
    /// @retval TlsReturnCode:kReceiveFailure when receive failed
    virtual ara::core::Result<std::uint32_t> Receive(std::uint32_t size,
                                                     ReadWriteMemRegion& out) = 0;

    /// @brief Closes the secured connection depending on if quiet shutdown is requested
    /// or not
    /// @param[in] isQuietShutDown Flag to indicate if quiet shutdown is requested
    /// @return Ok on success
    virtual ara::core::Result<void> CloseSecureConnection(bool isQuietShutDown) = 0;

    /// @brief Closes the secured connection depending on if quiet shutdown is enabled
    /// or not
    /// @return Ok on success
    virtual ara::core::Result<void> CloseSecureConnection() = 0;

    /// @brief Sets the number of retries before returning error when closing the connection
    /// @param[in] retries The maximum number of retries
    /// @return Ok on success
    virtual ara::core::Result<void> SetRetries(uint8_t retries) = 0;

    /// @brief Returns the status of the connection
    /// @return Connection status
    virtual ara::core::Result<ConnectionStatus> GetConnectionStatus() = 0;

    /// @brief Returns the negotitated cipher suite after handshake
    /// @return CipherSuiteId
    virtual ara::core::Result<CipherSuiteID> GetNegotiatedCipherSuiteId() = 0;

    /// @brief Sets the default shutdown behaviour
    /// @param enable Enable or disable quiet shutdown
    /// @return
    virtual ara::core::Result<void> SetQuietShutdown(bool enable) = 0;

    /// @brief Returns the status if client was successfully authenticated
    /// @return True, if client is authenticated
    /// @note For a Server, true means if client authentication was successful. But at client side,
    /// this means client has shared the certificate with the server. But it cannot be guaranteed
    /// that server has infact validated the client certificate.
    virtual ara::core::Result<bool> IsClientAuthenticationSuccessful() = 0;

    virtual ~TlsSecureEndpoint() = default;
};

} // namespace tlsendpoint
} // namespace tls
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif
