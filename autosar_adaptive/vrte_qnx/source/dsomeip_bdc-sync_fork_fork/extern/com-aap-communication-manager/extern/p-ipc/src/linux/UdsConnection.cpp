//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "pipc/linux/UdsConnection.hpp"

#include "pipc/logger/Logger.hpp"
#include "pipc/psx/Psx.hpp"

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

    m_socketFd = psx::socket(AF_UNIX, SOCK_STREAM, 0);
    if (m_socketFd == -1)
    {
        int error = errno;
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "UdsConnection::connect posix error in socket: SO_PASSCRED: " << strerror(error);
        // clang-format on
        return ErrnoToReturnCode(error);
    }

    int addSocketCred = 1;
    if (psx::setsockopt(m_socketFd,
                        SOL_SOCKET,
                        SO_PASSCRED,
                        &addSocketCred,
                        static_cast<socklen_t>(sizeof(addSocketCred)))
        == -1)
    {
        int error = errno;
        close();
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "UdsConnection::connect posix error in setsockopt: " << strerror(error) ;
        // clang-format on
        return ErrnoToReturnCode(error);
    }

    struct sockaddr_un udsSockAddr;
    memset(&udsSockAddr, 0, sizeof(udsSockAddr));
    udsSockAddr.sun_family = static_cast<decltype(udsSockAddr.sun_family)>(AF_UNIX);

    if (sizeof(udsSockAddr.sun_path) <= strlen(socketPath))
    {
        close();
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "UdsConnection::connect posix error in socket: Socket path is too long" ;
        // clang-format on
        return ReturnCode::kGeneralError;
    }

    strcpy(udsSockAddr.sun_path, socketPath);

    /*
    Rationale for RULECHECKER_comment check_reinterpret_cast below:
    The object "udsSockAddr" is of type "Unix socket address(struct sockaddr_un)" and has a memory size of 110 bytes
    (prefix: sa_family_t(2 bytes) + char array(108 bytes)). The "generic socket type (struct sockaddr)" has a size of 16
    bytes (prefix: sa_family_t(2 bytes) + char array(14 bytes)). The "generic socket type (struct sockaddr)" is required
    for the library function "bind", which binds an address to a file descriptor. The object "&udsSocketAddr" of type
    "struct sockaddr_un*" is re-interpreted as generic type "struct sockaddr*". The length information remains in the
    "prefix", whereby the number of bytes larger than 14 bytes are not lost. The reinterpret_cast is well defined.
    */
    // clang-format off
    /* RULECHECKER_comment(3, 1, check_reinterpret_cast, "A more specific Unix socket address is reinterpreted as a generic socket address. See rationale.", true) */
    // clang-format on
    if (psx::connect(m_socketFd,
                     reinterpret_cast<struct sockaddr*>(&udsSockAddr),
                     static_cast<socklen_t>(sizeof(udsSockAddr)))
        == -1)
    {
        int error = errno;
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "UdsConnection::connect posix error in connect: " << strerror(error) ;
        // clang-format on
        close();
        return ErrnoToReturnCode(error);
    }

    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_VERBOSE() << "UdsConnection::connect success" ;
    // clang-format on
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
// clang-format off
/* RULECHECKER_comment(1, 1, check_member_function_missing_const, "posix call alters the state of the object", true_no_defect) */
// clang-format on
ReturnCode UdsConnection::send(const void* buf, const size_t bufSize)
{
    if (m_socketFd == -1)
    {
        return ReturnCode::kNotConnected;
    }

    ssize_t nwrite = psx::send(m_socketFd, buf, bufSize, MSG_NOSIGNAL);
    if (nwrite == -1)
    {
        int error = errno;
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "UdsConnection::send posix error in send: " << strerror(error) ;
        // clang-format on
        return ErrnoToReturnCode(error);
    }
    else if (nwrite != static_cast<ssize_t>(bufSize))
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "UdsConnection::send posix error in send: Incomplete buffer was sent" ;
        // clang-format on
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
    socklen_t credSize = static_cast<socklen_t>(sizeof(cred));
    if (psx::getsockopt(m_socketFd, SOL_SOCKET, SO_PEERCRED, &cred, &credSize) == -1)
    {
        int error = errno;
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "UdsConnection::getPeerCredentials posix error in getsockopt: " << strerror(error);
        // clang-format on
        return ErrnoToReturnCode(error);
    }

    udsCredentials.pid = cred.pid;
    udsCredentials.gid = cred.gid;
    udsCredentials.uid = cred.uid;
    pid_               = cred.pid;

    return ReturnCode::kOk;
}

pid_t UdsConnection::getPid() const
{
    return pid_;
}

ReturnCode UdsConnection::ErrnoToReturnCode(int error)
{
    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_VERBOSE() << "Converting posix error no. " << error ;
    // clang-format on
    ReturnCode returnCode = ReturnCode::kGeneralError;
    switch (error)
    {
    case EPERM:
    case EACCES:
        returnCode = ReturnCode::kPermissionDenied;
        break;
    case ECONNREFUSED:
        returnCode = ReturnCode::kNotAvailable;
        break;
    default:
        break;
    }
    return returnCode;
}

} // namespace lnx
} // namespace pipc
