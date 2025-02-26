/// @copyright 2023 DENSO CORPORATION. All rights reserved.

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
                                   const Acl& acl,
                                   int listenerCoid,
                                   int channelId,
                                   std::uint64_t connectionId,
                                   IPCHandshakeRequest handshake,
                                   PeerCredentials credentials):
    ConnectionImpl{sys,acl},
    mListenerCoid(listenerCoid),
    mCredentials{credentials}
{
}

ConnectionServer::~ConnectionServer() = default;

core::Result<void> ConnectionServer::Init()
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

void ConnectionServer::ShouldNotifyListener(bool v)
{
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
