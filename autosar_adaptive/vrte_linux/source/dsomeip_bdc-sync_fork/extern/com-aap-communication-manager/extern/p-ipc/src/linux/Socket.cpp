/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/linux/Socket.hpp"

#include "pipc/Logger.hpp"
#include "pipc/psx/Psx.hpp"

#include <cstring>

namespace pipc
{
namespace lnx
{
void Socket::close()
{
    if (m_socketFd != -1)
    {
        psx::shutdown(m_socketFd, SHUT_RDWR);
        psx::close(m_socketFd);
        m_socketFd = -1;
    }
}

bool Socket::recv(void* buf, const size_t bufSize, size_t& amountRead)
{
    if (m_socketFd == -1)
    {
        return false;
    }

    do
    {
        ssize_t rc = psx::recv(m_socketFd, buf, bufSize, 0);
        if (rc > 0)
        {
            amountRead = static_cast<size_t>(rc);
            return true;
        }
        else if (rc == 0)
        {
            // LOG_INFO("service closed the Socket");
            return false;
        }
        else if (rc == -1)
        {
            int recvErrno = errno;
            if (recvErrno == EINTR)
            {
                continue;
            }
            else
            {
                PIPC_LOG_ERROR() << "recv returned errno: " << strerror(recvErrno);
                return false;
            }
        }
    } while (true);
    // return true;
}

} // namespace lnx
} // namespace pipc
