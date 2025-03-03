#include "ConnectionServer.hpp"

#include "MockConnectionServer.hpp"
namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

namespace ut
{
MockConnectionServer* MockConnectionServer::mPtr = nullptr;
}

ConnectionServer::ConnectionServer(const Syscaller& sys,
                                   int listenerCoid,
                                   int channelId,
                                   std::uint64_t connectionId,
                                   IPCHandshakeRequest handshake,
                                   PeerCredentials credentials):
    ConnectionImpl{sys},
    mListenerCoid(listenerCoid),
    mCredentials{credentials}
{
}

ConnectionServer::~ConnectionServer() = default;

bool ConnectionServer::Init()
{
    return ut::MockConnectionServer::mPtr->Init();
}

bool ConnectionServer::Deinit()
{
    return ut::MockConnectionServer::mPtr->Deinit();
}

bool ConnectionServer::GetPeerCredentials(PeerCredentials& credentials) const
{
    return true;
}

bool ConnectionServer::Send(const void* buf, size_t bufSize)
{
    return true;
}

bool ConnectionServer::Recv(void* buf, size_t& bufSize)
{
    return true;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
