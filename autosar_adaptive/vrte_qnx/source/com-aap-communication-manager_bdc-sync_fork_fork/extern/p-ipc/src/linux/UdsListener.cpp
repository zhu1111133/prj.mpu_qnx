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

#include "pipc/linux/UdsListener.hpp"

#include "pipc/psx/Psx.hpp"

#include <sys/un.h>
#include <unistd.h>

namespace pipc
{
namespace lnx
{
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a file-static variable, should be kept here for better readability and maintenance.
static const int LISTEN_BACKLOG{20};
// clang-format on

bool UdsListener::createSocket(const char* socketPath, mode_t mode)
{
    if (m_socketFd != -1)
    {
        // Print error
        return false;
    }

    m_socketFd = psx::socket(AF_LOCAL, SOCK_STREAM, 0);
    if (m_socketFd == -1)
    {
        // LOG_ERROR("socket: %s", strerror(errno));
        return false;
    }

    struct sockaddr_un udsSockAddr;
    memset(&udsSockAddr, 0, sizeof(udsSockAddr));

    udsSockAddr.sun_family = static_cast<decltype(udsSockAddr.sun_family)>(AF_UNIX);

    if (sizeof(udsSockAddr.sun_path) <= strlen(socketPath))
    {
        close();
        // LOG_ERROR("Socket Path is too long!");
        return false;
    }
    strcpy(udsSockAddr.sun_path, socketPath);

    psx::unlink(socketPath);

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
    if (psx::bind(m_socketFd,
                  reinterpret_cast<struct sockaddr*>(&udsSockAddr),
                  static_cast<socklen_t>(sizeof(udsSockAddr)))
        == -1)
    {
        // LOG_ERROR("bind: %s", strerror(errno));
        close();
        return false;
    }

    if (chmod(socketPath, mode) == -1)
    {
        // LOG_ERROR("socket: %s", strerror(errno));
        close();
        return false;
    }

    if (psx::listen(m_socketFd, LISTEN_BACKLOG) == -1)
    {
        // LOG_ERROR("listen: %s", strerror(errno));
        close();
        return false;
    }

    return true;
}
// clang-format off
/* RULECHECKER_comment(1, 1, check_member_function_missing_const, "posix call alters the state of the object", true_no_defect) */
// clang-format on
int UdsListener::acceptClient()
{
    if (m_socketFd == -1)
    {
        // Print error
        return false;
    }

    return psx::accept(m_socketFd, nullptr, nullptr);
}
} // namespace lnx
} // namespace pipc
