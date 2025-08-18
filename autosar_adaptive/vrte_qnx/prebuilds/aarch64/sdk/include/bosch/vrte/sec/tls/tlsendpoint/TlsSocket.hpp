/// @copyright (c) 2024 ETAS GmbH . All rights reserved.
/// @file

#ifndef TLS_INC_PUBLIC_TLSSOCKET_HPP
#define TLS_INC_PUBLIC_TLSSOCKET_HPP

#include "TlsErrorHandler.hpp"
#include "TlsTypes.hpp"
#include "ara/core/optional.h"
#include "ara/core/result.h"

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
/// @brief Interface for Specifying the Connection information. This class can be inherited by user
/// specific implementation
class TlsSocket
{
protected:
    /// @brief Holds the connection file descriptor
    std::int32_t mConnectionHandle = -1;

public:
    // using Uptr = std::unique_ptr<TlsSocket>;
    using Sptr = std::shared_ptr<TlsSocket>;

    /// @brief Returns the connection handle (Eg: fd)
    /// @return fd or connection handle
    virtual ara::core::Result<std::int32_t> GetConnectionHandle()
    {
        if (mConnectionHandle == -1)
            return ara::core::Result<std::int32_t>::FromError(TlsReturnCode::kUndefinedSocket);
        else
            return ara::core::Result<std::int32_t>::FromValue(mConnectionHandle);
    }

    /// @brief Sets the connection handle
    /// @param connectionHandle
    /// @return Ok
    virtual ara::core::Result<void> SetConnectionHandle(std::int32_t connectionHandle)
    {
        mConnectionHandle = connectionHandle;
        return {};
    }

    virtual ~TlsSocket() = default;
};

} // namespace tlsendpoint
} // namespace tls
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif
