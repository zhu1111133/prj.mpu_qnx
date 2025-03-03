/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/linux/UdsListener.hpp"

#include "pipc/psx/Psx.hpp"

#include <sys/un.h>
#include <unistd.h>

namespace pipc
{
namespace lnx
{
static const int LISTEN_BACKLOG{20};

bool UdsListener::createSocket(const char* socketPath, mode_t mode)
{
    if (m_socketFd != -1)
    {
        // Print error
        return false;
    }

    m_socketFd = socket(AF_LOCAL, SOCK_STREAM, 0);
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
        // LOG_ERROR("Socket Path is to long!");
        return false;
    }
    strcpy(udsSockAddr.sun_path, socketPath);

    unlink(socketPath);

    if (bind(m_socketFd, reinterpret_cast<struct sockaddr*>(&udsSockAddr), sizeof(udsSockAddr)) == -1)
    {
        // LOG_ERROR("bind: %s", strerror(errno));
        close();
        return false;
    }

    if (chmod(socketPath, mode) == -1)
    {
        // LOG_ERROR("socket: %s", strerror(errno));
        return false;
    }

    if (listen(m_socketFd, LISTEN_BACKLOG) == -1)
    {
        // LOG_ERROR("listen: %s", strerror(errno));
        close();
        return false;
    }

    return true;
}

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
