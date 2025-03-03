/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTIONSERVER_HPP_
#define AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTIONSERVER_HPP_

#include "ConnectionImpl.hpp"
#include "PollEventList.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
class ConnectionServer : public ConnectionImpl
{
public:
    ConnectionServer(const Syscaller& sys, const Acl& acl, int socketId, std::uint64_t connectionId, int exitFd);
    ~ConnectionServer() override;

    ConnectionServer(const ConnectionServer&) = delete;
    ConnectionServer& operator=(const ConnectionServer&) = delete;
    ConnectionServer(ConnectionServer&&) = delete;
    ConnectionServer& operator=(ConnectionServer&&) = delete;

    core::Result<void> Init() override;

    bool Deinit() override;

    bool GetPeerCredentials(PeerCredentials& credentials) const override;

protected:
    bool waitForIOEvent() override;

private:
    bool handshakeBegin(IPCHandshakeRequest& req) const;

    int m_ExitFd{-1};

    EventList mEvents;
    PeerCredentials mCredentials{};
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif /* AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTIONSERVER_HPP_ */
