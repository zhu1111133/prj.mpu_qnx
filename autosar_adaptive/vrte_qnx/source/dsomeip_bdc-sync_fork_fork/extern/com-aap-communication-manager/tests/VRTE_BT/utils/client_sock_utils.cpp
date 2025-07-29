/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "client_sock_utils.h"

#include "ara/log/logger.h"
#include "ara/log/sync.h"
#include "utils/Logger.hpp"

#include <cerrno>
#include <chrono>
#include <cstring>
#include <sys/time.h>
#include <thread>

namespace sock_utils
{
using Logger = com::utils::Logger;

/**
 * @brief Displays the error that occurs.
 *
 */
static int display_errno(int line = -1, bool error = true)
{
    static const uint32_t ERRNO = errno;
    if (error)
    {
        Logger::GetInstance().LogError() << __FILE__ << ":" << line << ": " << strerror(errno);
        ara::log::Sync();
    }
    else
    {
        Logger::GetInstance().LogInfo() << __FILE__ << ":" << line << ": " << strerror(errno);
    }
    return static_cast<int>(ERRNO);
}

ClientSock::ClientSock(const char* ip, uint16_t port, std::chrono::milliseconds poll_rate) noexcept
    : poll_rate{poll_rate}
{
    memset(&serAddr, 0, sizeof serAddr);
    // server socket address
    serAddr.sin_family = AF_INET;
    serAddr.sin_port   = htons(port);
    in_addr_t addr     = inet_addr(ip);

    if (INADDR_NONE == addr)
    {
        Logger::GetInstance().LogError() << __LINE__ << ": Invalid IPv4 address: " << ip;
        ara::log::Sync();
        std::abort();
    }
    serAddr.sin_addr.s_addr = addr;

    Logger::GetInstance().LogInfo() << __LINE__ << ": Attempting to connect...";
    ara::log::Sync();
    do
    {
        // create a socket
        if ((cliSockDes = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        {
            exit(display_errno(__LINE__, true));
        }

        // attempt to connect
        if (connect(cliSockDes, (struct sockaddr*)&serAddr, sizeof serAddr) < 0)
        {
            close(cliSockDes);
            std::this_thread::sleep_for(std::chrono::milliseconds(poll_rate));
            continue;
        }
        break;
    } while (true);
}

ClientSock::ClientSock(ClientSock&& other) noexcept
    : cliSockDes(-1), poll_rate(std::chrono::milliseconds{0}), serAddr({})
{
    *this = std::move(other);
}

ClientSock& ClientSock::operator=(ClientSock&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }

    if (cliSockDes >= 0 && close(cliSockDes) < 0)
    {
        exit(display_errno(__LINE__, true));
    }
    cliSockDes = std::exchange(other.cliSockDes, -1);
    poll_rate  = std::exchange(other.poll_rate, std::chrono::milliseconds{0});
    serAddr    = std::move(other.serAddr);
    memset(&other.serAddr, 0, sizeof other.serAddr);

    return *this;
}

ClientSock::~ClientSock() noexcept
{
    if (cliSockDes > 0)
    {
        (void)shutdown(cliSockDes, SHUT_RDWR);
        (void)close(cliSockDes);
    }
}

void ClientSock::send_message(const char* msg) const
{
    if (send(cliSockDes, msg, strlen(msg), 0) < 0)
    {
        (void)display_errno(__LINE__, true);
    }
}

void ClientSock::send_message(const void* msg, size_t length) const
{
    if (send(cliSockDes, msg, length, 0) < 0)
    {
        (void)display_errno(__LINE__, true);
    }
}

int ClientSock::get_message(char* msg, size_t length) const
{
    ssize_t size = -1;
    if ((size = recv(cliSockDes, msg, length, 0)) < 0)
    {
        (void)display_errno(__LINE__, true);
    }
    return static_cast<int>(size);
}

void ClientSock::set_timeout(const uint32_t& timeout)
{
    struct timeval socketTimeout;
    socketTimeout.tv_sec  = timeout;
    socketTimeout.tv_usec = 0;

    if (setsockopt(cliSockDes, SOL_SOCKET, SO_RCVTIMEO, &socketTimeout, sizeof(socketTimeout)) == -1)
    {
        exit(display_errno(__LINE__, true));
    }

    if (setsockopt(cliSockDes, SOL_SOCKET, SO_SNDTIMEO, &socketTimeout, sizeof(socketTimeout)) == -1)
    {
        exit(display_errno(__LINE__, true));
    }
}

std::chrono::milliseconds ClientSock::get_poll_rate() const noexcept
{
    return poll_rate;
}

} // namespace sock_utils
