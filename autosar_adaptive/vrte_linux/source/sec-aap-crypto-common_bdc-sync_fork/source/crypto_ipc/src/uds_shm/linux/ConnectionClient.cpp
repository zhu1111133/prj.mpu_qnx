/*
 * ConnectionClient.cpp
 *
 *  Created on: Jan 28, 2021
 *      Author: silvi
 */

#include "ConnectionClient.hpp"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#include <string>

#include "CryptoLog.hpp"
#include "IpcCommonTypes.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
ConnectionClient::ConnectionClient(const Syscaller& sys,
                                   CtxID ctxId,
                                   crypto_providers::CryptoProviderId provider,
                                   CryptoAlgId algId):
    ConnectionImpl{sys}
{
    m_CtxId = ctxId;
    m_ServiceProvider = provider;
    mAlgId = algId;
}

ConnectionClient::~ConnectionClient()
{
    static_cast<void>(Deinit());
}

bool ConnectionClient::createSocket()
{
    int sockFd = mSys.Socket(AF_UNIX, SOCK_STREAM, 0);
    if (sockFd < 0)
    {
        CLOG_ERROR("socket: %s", strerror(errno));
        return false;
    }

#ifndef QNX
    int optval = 1;
    if (mSys.Setsockopt(sockFd,
                        SOL_SOCKET,
                        SO_PASSCRED,
                        &optval,
                        static_cast<socklen_t>(sizeof(optval))) == -1)
    {
        static_cast<void>(mSys.Close(sockFd));
        CLOG_ERROR("setsockopt: %s", strerror(errno));
        return false;
    }
#endif

    struct sockaddr_un cryptoSockAddr
    {
    };
    static_cast<void>(memset(&cryptoSockAddr, 0, sizeof(cryptoSockAddr)));
    cryptoSockAddr.sun_family = static_cast<sa_family_t>(AF_UNIX);

    static_assert(sizeof(kCryptoServiceSocket) <= sizeof(cryptoSockAddr.sun_path),
                  "socket path is too big");
    static_cast<void>(strncpy(&cryptoSockAddr.sun_path[0],
                              &kCryptoServiceSocket[0],
                              sizeof(kCryptoServiceSocket)));

    // clang-format off
    // RULECHECKER_comment(3, 1, check_reinterpret_cast, "Required because connect() needs sockaddr*", true)
    // clang-format on
    if (mSys.Connect(sockFd,
                     reinterpret_cast<sockaddr*>(&cryptoSockAddr),
                     static_cast<socklen_t>(sizeof(cryptoSockAddr))) < 0)
    {
        static_cast<void>(mSys.Close(sockFd));
        CLOG_ERROR("connect: %s", strerror(errno));
        return false;
    }

    m_socketFd = sockFd;

    return true;
}

bool ConnectionClient::Init()
{
    if (!createSocket())
    {
        return false;
    }

    if (!performHandshake())
    {
        return false;
    }

    return true;
}

bool ConnectionClient::Deinit()
{
    static_cast<void>(mSys.Close(m_socketFd));
    m_socketFd = -1;

    if (!shm::Close(mSys, m_shm))
    {
        return false;
    }

    return true;
}

bool ConnectionClient::performHandshake()
{
    IPCHandshakeRequest req{m_CtxId, m_ServiceProvider, mAlgId};
    auto nwrite = mSys.Send(m_socketFd, &req, sizeof(req), MSG_NOSIGNAL);
    if (nwrite == -1)
    {
        CLOG_ERROR("send: %s", strerror(errno));
        return false;
    }

    IPCHandshakeResponse rsp;
    auto nread = mSys.Recv(m_socketFd, &rsp, sizeof(rsp), 0);
    if (nread == 0)
    {
        return false;
    }
    if (nread == -1)
    {
        CLOG_ERROR("send: %s", strerror(errno));
        return false;
    }

    if (rsp.returnCode != IPCReturnCode::NO_ERROR)
    {
        CLOG_ERROR("ipc handshake return code nok");
        return false;
    }

    const auto shmName = shm::CreateShmFilename(rsp.connectionId);

    bool status = false;
    std::tie(m_shm, status) = shm::Open(mSys, shmName, sizeof(CryptoDataType));
    if (!status)
    {
        return false;
    }

    m_ConnectionId = rsp.connectionId;

    return true;
}

bool ConnectionClient::waitForIOEvent()
{
    return true;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
