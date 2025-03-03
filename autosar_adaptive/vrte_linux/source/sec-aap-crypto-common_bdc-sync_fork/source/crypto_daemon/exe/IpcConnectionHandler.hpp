#ifndef CRYPTO_DAEMON_IPCCONNECTIONHANDLER_HPP
#define CRYPTO_DAEMON_IPCCONNECTIONHANDLER_HPP

#include "Connection.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
/// @brief Handles a ipc::Connection sent by the @Service
class IpcConnectionHandler final
{
public:
    /// @brief Handles a ipc::Connection sent by the @Service
    /// @param[in] conn ipc Connection
    static void HandleConnection(ipc::Connection::Uptr&& conn);
};

} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
