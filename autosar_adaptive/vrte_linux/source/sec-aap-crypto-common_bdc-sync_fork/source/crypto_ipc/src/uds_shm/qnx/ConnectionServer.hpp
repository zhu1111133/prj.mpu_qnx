#ifndef CRYPTO_IPC_SRC_UDSSHM_CONNECTIONSERVER_HPP
#define CRYPTO_IPC_SRC_UDSSHM_CONNECTIONSERVER_HPP

#include "ConnectionImpl.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

class ConnectionServer final : public ConnectionImpl
{
public:
    ConnectionServer(const Syscaller& sys,
                     int listenerCoid,
                     int channelId,
                     std::uint64_t connectionId,
                     IPCHandshakeRequest handshake,
                     PeerCredentials credentials);
    ~ConnectionServer() override;

    ConnectionServer(const ConnectionServer&) = delete;
    ConnectionServer& operator=(const ConnectionServer&) = delete;
    ConnectionServer(ConnectionServer&&) = delete;
    ConnectionServer& operator=(ConnectionServer&&) = delete;

    bool GetPeerCredentials(PeerCredentials& credentials) const override;

    bool Init() override;
    bool Deinit() override;

    bool Send(const void* buf, size_t bufSize) override;
    bool Recv(void* buf, size_t& bufSize) override;

protected:
    int mListenerCoid{-1};

    int mRcvid{-1};

    PeerCredentials mCredentials;

    bool mIsInitDone{false};
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
