/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/linux/UdsConnection.hpp"

#include "pipc/Logger.hpp"
#include "pipc/psx/Psx.hpp"

#include <errno.h>
#include <fcntl.h>
#include <sys/un.h>

namespace pipc
{
namespace lnx
{
ReturnCode UdsConnection::connect(const char* socketPath)
{
    if (m_socketFd != -1)
    {
        return ReturnCode::kAlreadyInUse;
    }

    m_socketFd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (m_socketFd == -1)
    {
        auto error = errno;
        PIPC_LOG_DEBUG() << "UdsConnection::connect posix error in socket: SO_PASSCRED: " << strerror(error)
                         << std::endl;
        return ErrnoToReturnCode(error);
    }

    int addSocketCred = 1;
    if (setsockopt(m_socketFd, SOL_SOCKET, SO_PASSCRED, &addSocketCred, sizeof(addSocketCred)) == -1)
    {
        auto error = errno;
        close();
        PIPC_LOG_DEBUG() << "UdsConnection::connect posix error in setsockopt: " << strerror(error) << std::endl;
        return ErrnoToReturnCode(error);
    }

    struct sockaddr_un udsSockAddr;
    memset(&udsSockAddr, 0, sizeof(udsSockAddr));
    udsSockAddr.sun_family = static_cast<decltype(udsSockAddr.sun_family)>(AF_UNIX);

    if (sizeof(udsSockAddr.sun_path) <= strlen(socketPath))
    {
        close();
        PIPC_LOG_DEBUG() << "UdsConnection::connect posix error in socket: Socket path is too long" << std::endl;
        return ReturnCode::kGeneralError;
    }

    strcpy(udsSockAddr.sun_path, socketPath);

    if (::connect(m_socketFd, reinterpret_cast<struct sockaddr*>(&udsSockAddr), sizeof(udsSockAddr)) == -1)
    {
        auto error = errno;
        PIPC_LOG_DEBUG() << "UdsConnection::connect posix error in connect: " << strerror(error) << std::endl;
        close();
        return ErrnoToReturnCode(error);
    }

    PIPC_LOG_VERBOSE() << "UdsConnection::connect success" << std::endl;
    return ReturnCode::kOk;
}

ReturnCode UdsConnection::connect(int fileDescriptor)
{
    if (m_socketFd != -1)
    {
        return ReturnCode::kAlreadyInUse;
    }

    if (fileDescriptor == -1)
    {
        return ReturnCode::kInvalidInput;
    }

    m_socketFd = fileDescriptor;
    return ReturnCode::kOk;
}

ReturnCode UdsConnection::send(const void* buf, const size_t bufSize)
{
    if (m_socketFd == -1)
    {
        return ReturnCode::kNotConnected;
    }

    ssize_t nwrite = psx::send(m_socketFd, buf, bufSize, MSG_NOSIGNAL);
    if (nwrite == -1)
    {
        auto error = errno;
        PIPC_LOG_DEBUG() << "UdsConnection::send posix error in send: " << strerror(error) << std::endl;
        return ErrnoToReturnCode(error);
    }
    else if (nwrite != static_cast<ssize_t>(bufSize))
    {
        PIPC_LOG_DEBUG() << "UdsConnection::send posix error in send: Incomplete buffer was sent" << std::endl;
        return ReturnCode::kGeneralError;
    }

    return ReturnCode::kOk;
}

ReturnCode UdsConnection::getPeerCredentials(UdsPeerCredentials& udsCredentials)
{
    if (m_socketFd == -1)
    {
        return ReturnCode::kNotConnected;
    }

    struct ucred cred;
    socklen_t credSize = sizeof(cred);
    if (getsockopt(m_socketFd, SOL_SOCKET, SO_PEERCRED, &cred, &credSize) == -1)
    {
        auto error = errno;
        PIPC_LOG_DEBUG() << "UdsConnection::getPeerCredentials posix error in getsockopt: " << strerror(error) << std::endl;
        return ErrnoToReturnCode(error);
    }

    udsCredentials.pid = cred.pid;
    udsCredentials.gid = cred.gid;
    udsCredentials.uid = cred.uid;

    return ReturnCode::kOk;
}

ReturnCode UdsConnection::ErrnoToReturnCode(int error)
{
    PIPC_LOG_VERBOSE() << "Converting posix error no. " << error << std::endl;
    switch (error)
    {
    case EPERM:
    case EACCES:
        return ReturnCode::kPermissionDenied;
    case ECONNREFUSED:
        return ReturnCode::kNotAvailable;
    default:
        return ReturnCode::kGeneralError;
    }
}

} // namespace lnx
} // namespace pipc
