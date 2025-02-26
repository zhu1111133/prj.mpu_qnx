/*
 * ConnectionServer.cpp
 *
 *  Created on: Jan 29, 2021
 *      Author: silvi
 */

#include "ConnectionServer.hpp"

#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

ConnectionServer::ConnectionServer(const Syscaller& sys,
                                   int socketId,
                                   std::uint64_t connectionId,
                                   int exitFd):
    ConnectionImpl{sys},
    m_ExitFd{exitFd},
    mEvents{sys, false}
{
    m_socketFd = socketId;
    m_ConnectionId = connectionId;

    // Register both m_ExitFd and m_socketFd but here we only read from m_ExitFd
    // read from m_socketFd is done in base class
    mEvents.add(m_ExitFd);
    mEvents.add(m_socketFd);
}

ConnectionServer::~ConnectionServer()
{
    static_cast<void>(Deinit());

    constexpr char exitMsg = 's';
    auto rc = mSys.Send(m_ExitFd, &exitMsg, sizeof(exitMsg), MSG_NOSIGNAL);
    if (rc == -1)
    {
        CLOG_ERROR("send: %s", strerror(errno));
    }

    static_cast<void>(mSys.Close(m_ExitFd));
}

bool ConnectionServer::Init()
{
    IPCHandshakeRequest req;
    if (!handshakeBegin(req))
    {
        return false;
    }

    struct ucred cred;
    auto len = static_cast<socklen_t>(sizeof(cred));
    if (mSys.Getsockopt(m_socketFd, SOL_SOCKET, SO_PEERCRED, &cred, &len) == -1)
    {
        CLOG_ERROR("getsockopt: %s", strerror(errno));
        return false;
    }
    mCredentials.Uid = cred.uid;
    mCredentials.Gid = cred.gid;

    const auto shmName = shm::CreateShmFilename(m_ConnectionId);

    bool status = false;
    std::tie(m_shm, status) = shm::Create(mSys, shmName, sizeof(CryptoDataType), mCredentials.Gid);
    if (!status)
    {
        return false;
    }

    m_CtxId = req.ctxId;
    m_ServiceProvider = req.serviceProvider;
    mAlgId = req.algId;

    CLOG_INFO("new client: fd=%d, id=%ld, exit=%d", m_socketFd, m_ConnectionId, m_ExitFd);

    return true;
}

bool ConnectionServer::handshakeBegin(IPCHandshakeRequest& req) const
{
    auto nread = mSys.Recv(m_socketFd, &req, sizeof(req), 0);
    if (nread == 0)
    {
        CLOG_INFO("client closed the connection socketid=%d", m_socketFd);
        return false;
    }
    if (nread == -1)
    {
        CLOG_ERROR("send: %s", strerror(errno));
        return false;
    }
    return true;
}

bool ConnectionServer::Deinit()
{
    if (m_socketFd != -1)
    {
        static_cast<void>(mSys.Close(m_socketFd));
    }
    int tmpSocketFd = m_socketFd;
    m_socketFd = -1;

    if (!shm::Destroy(mSys, m_shm))
    {
        return false;
    }

    CLOG_INFO("client done: %d %ld %d", tmpSocketFd, m_ConnectionId, m_ExitFd);

    return true;
}

bool ConnectionServer::GetPeerCredentials(PeerCredentials& credentials) const
{
    credentials = mCredentials;
    return true;
}

bool ConnectionServer::waitForIOEvent()
{
    int rc = mSys.Poll(mEvents.data(), mEvents.size(), -1);
    if (rc < 0)
    {
        CLOG_ERROR("poll: %s", strerror(errno));
        return false;
    }

    // clang-format off
    // RULECHECKER_comment(2, 1, check_bitop_type, "on QNX, POLLIN is a macro with value (POLLRDNORM | POLLRDBAND)", false)
    // clang-format on
    if (mEvents.hasEvent(0U, POLLIN))
    {
        std::array<char, 32> buf{};
        auto rc = mSys.Recv(m_ExitFd, buf.data(), buf.size(), 0);
        if (rc == -1)
        {
            CLOG_ERROR("recv: %s", strerror(errno));
        }

        return false;
    }

    return true;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
