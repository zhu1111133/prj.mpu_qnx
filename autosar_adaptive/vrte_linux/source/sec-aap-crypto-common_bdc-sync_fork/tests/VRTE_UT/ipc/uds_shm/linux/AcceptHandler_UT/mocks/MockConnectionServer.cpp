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
                                   int socketId,
                                   std::uint64_t connectionId,
                                   int exitFd):
    ConnectionImpl{sys},
    mEvents{sys}
{
}

ConnectionServer::~ConnectionServer()
{
}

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

bool ConnectionServer::waitForIOEvent()
{
    return ut::MockConnectionServer::mPtr->waitForIOEvent();
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
