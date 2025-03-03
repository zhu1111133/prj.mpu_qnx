/// @copyright 2021 DENSO CORPORATION. All rights reserved.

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
// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ConnectionServer::ConnectionServer(const Syscaller& sys,
                                   const Acl& acl,
                                   int socketId,
                                   std::uint64_t connectionId,
                                   int exitFd):
    ConnectionImpl{sys, acl},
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

    constexpr char exitMsg{'s'};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = mSys.Send(m_ExitFd, &exitMsg, sizeof(exitMsg), MSG_NOSIGNAL);
    if (rc == -1)
    {
        LOG_ERROR << "send:" << strerror(errno);
    }

    static_cast<void>(mSys.Close(m_ExitFd));
}

core::Result<void> ConnectionServer::Init()
{
    IPCHandshakeRequest req{};
    if (!handshakeBegin(req))
    {
        return core::Result<void>::FromError(CryptoErrc::kResourceFault);
    }

    struct ucred cred;
    socklen_t len{static_cast<socklen_t>(sizeof(cred))};
    if (mSys.Getsockopt(m_socketFd, SOL_SOCKET, SO_PEERCRED, &cred, &len) == -1)
    {
        LOG_ERROR << "getsockopt:" << strerror(errno);
        return core::Result<void>::FromError(CryptoErrc::kResourceFault);
    }
    mCredentials.Uid = cred.uid;
    mCredentials.Gid = cred.gid;

    bool status{false};
    std::tie(m_shm, status) = shm::Create(mSys,
                                          mAcl,
                                          m_ConnectionId,
                                          sizeof(CryptoDataType),
                                          mCredentials.Gid,
                                          mCredentials.Uid);
    if (!status)
    {
        return core::Result<void>::FromError(CryptoErrc::kResourceFault);
    }

    m_CtxId = req.ctxId;
    m_ServiceProvider = req.serviceProvider;
    mAlgId = req.algId;

    LOG_INFO << "new client: fd=" << m_socketFd << ", id=" << m_ConnectionId
             << ", exit=" << m_ExitFd;

    return {};
}

bool ConnectionServer::handshakeBegin(IPCHandshakeRequest& req) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto nread = mSys.Recv(m_socketFd, &req, sizeof(req), 0);
    if (nread == 0)
    {
        LOG_INFO << "client closed the connection socketid=" << m_socketFd;
        return false;
    }
    if (nread == -1)
    {
        LOG_ERROR << "send:" << strerror(errno);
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
    int tmpSocketFd{m_socketFd};
    m_socketFd = -1;

    if (!shm::Destroy(mSys, m_shm))
    {
        return false;
    }

    LOG_INFO << "client done:" << tmpSocketFd << m_ConnectionId << m_ExitFd;

    return true;
}

bool ConnectionServer::GetPeerCredentials(PeerCredentials& credentials) const
{
    credentials = mCredentials;
    return true;
}

bool ConnectionServer::waitForIOEvent()
{
    int rc{mSys.Poll(mEvents.data(), mEvents.size(), -1)};
    if (rc < 0)
    {
        LOG_ERROR << "poll:" << strerror(errno);
        return false;
    }

    // clang-format off
    // RULECHECKER_comment(2, 1, check_bitop_type, "on QNX, POLLIN is a macro with value (POLLRDNORM | POLLRDBAND), see #36457", false)
    // clang-format on
    if (mEvents.hasEvent(0U, POLLIN))
    {
        std::array<char, 32> buf{};
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto rc_recv = mSys.Recv(m_ExitFd, buf.data(), buf.size(), 0);
        if (rc_recv == -1)
        {
            LOG_ERROR << "recv:" << strerror(errno);
        }

        return false;
    }

    return true;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
