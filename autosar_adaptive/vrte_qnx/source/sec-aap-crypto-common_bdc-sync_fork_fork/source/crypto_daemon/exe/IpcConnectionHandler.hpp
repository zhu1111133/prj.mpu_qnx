/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_IPCCONNECTIONHANDLER_HPP
#define CRYPTO_DAEMON_IPCCONNECTIONHANDLER_HPP

#include <mutex>
#include <unordered_map>

#include "Connection.hpp"
#include "handlers/Handler.hpp"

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
    /// Handles the init for an ipc::Connection sent by the @Service
    /// @param[in] conn ipc Connection
    /// @return error code
    static CryptoErrc HandleInit(const ipc::Connection& conn);

    /// @brief Handles an ipc::Connection sent by the @Service
    /// @param[in] conn ipc Connection
    static void HandleConnection(ipc::Connection::Uptr&& conn);

private:
    static std::mutex mHandlersMutex;
    static std::unordered_map<uint64_t, svc::crypto::handlers::Handler::Uptr> mHandlers;
};

} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
