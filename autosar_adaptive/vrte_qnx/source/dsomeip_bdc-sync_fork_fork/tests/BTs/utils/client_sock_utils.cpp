/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "client_sock_utils.h"

#include "ara/log/logger.h"
#include "ara/log/sync.h"
#include "utils/Logger.hpp"

#include <cerrno>
#include <chrono>
#include <cstring>
#include <iostream>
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

std::chrono::milliseconds ClientSock::get_poll_rate() const noexcept
{
    return poll_rate;
}
int ClientSock::get_message_timeout(char* msg, size_t length, const unsigned int timeout)
{
    fd_set set;
    FD_ZERO(&set);
    FD_SET(this->cliSockDes, &set);
    if(this->cliSockDes <= 0)
    {
        return -2;
    }
    struct timeval timeoutLocal;
    timeoutLocal.tv_usec = timeout * 1000;
    int rv = select(cliSockDes + 1, &set, nullptr, nullptr, &timeoutLocal);
    if(rv > 0)
    {
        return get_message(msg, length);
    }
    else if (rv == 0)
    {
        return -1;
    }
    (void)display_errno(__LINE__, true);
    return -3;
}



bool ClientSock::get_connection_status(char * IP, uint16_t port) const {
    struct sockaddr_in peerAddress;
    socklen_t peerAddressLength = sizeof(peerAddress);

    // Get the remote endpoint information
    if (getpeername(this->cliSockDes, (struct sockaddr*)&peerAddress, &peerAddressLength) == -1) {
        (void)display_errno(__LINE__, true);
        return false; // Error occurred
    }

    // Convert the target IP address to network byte order
    in_addr targetIpAddress;
    if (inet_pton(AF_INET, IP, &targetIpAddress) != 1) {
        (void)display_errno(__LINE__, true);
        return false; // Error occurred
    }

    // Compare the target IP and port with the remote endpoint
    if (peerAddress.sin_addr.s_addr == targetIpAddress.s_addr &&
        peerAddress.sin_port == htons(port)) {
        return true; // Socket is connected to the specified address and port
    }

    return false; // Socket is not connected to the specified address and port
}

void ClientSock::set_non_blocking(const std::chrono::milliseconds& timeout_ms)
{
    struct timeval timeout;
    
    #ifdef __QNX__
        timeout.tv_usec = (static_cast<int>(timeout_ms.count()) % 1000) * 1000;
    #else // on linux
        timeout.tv_usec = reinterpret_cast<__suseconds_t>(timeout_ms.count() % 1000) * 1000;
    #endif // __QNX__

    if(setsockopt(this->cliSockDes, SOL_SOCKET, SO_RCVTIMEO, &timeout, static_cast<socklen_t>(sizeof(timeout))) < 0)
    {
        exit(display_errno(__LINE__, true));
    }
}

void ClientSock::set_blocking()
{
    struct timeval timeout;
    #ifdef __QNX__
        timeout.tv_usec = static_cast<suseconds_t>(0);
    #else // linux
        timeout.tv_usec = static_cast<__suseconds_t>(0);
    #endif // __QNX__

    // setting timeout back to 0 makes socket blocking again
    if(setsockopt(this->cliSockDes, SOL_SOCKET, SO_RCVTIMEO, &timeout, static_cast<socklen_t>(sizeof(timeout))) < 0)
    {
        exit(display_errno(__LINE__, true));
    }
}

int8_t ClientSock::get_buffer_status(char * msg) const
{
    memset(msg, 0, MAX_MESSAGE_LENGTH);
    return static_cast<int8_t>(recv(this->cliSockDes, msg, MAX_MESSAGE_LENGTH, MSG_PEEK)); // use MSG_PEEK only to consult information and not to consume it
}

ara::log::LogStream& operator <<(ara::log::LogStream& ostream, const std::unique_ptr<ClientSock>& clisock)
{
    ostream << "CONTROL_CHANNEL OBJECT { < ";
    if(!clisock)
    {
        ostream << " NOT CREATED! > }";
        ostream.Flush();
        ara::log::Sync();
        return ostream;
    }
    // Extract IP address and port
    char* ipAddress = inet_ntoa(clisock->serAddr.sin_addr);
    int port = ntohs(clisock->serAddr.sin_port);
    
    ostream << "< at " << clisock.get() << " >; ";
    
    bool connected = clisock->get_connection_status(ipAddress, static_cast<uint16_t>(port)); // get connection to peer status

    if(connected)
        ostream << "< CONNECTED TO " << ipAddress << ":" << port << " >; "; 
    else
        ostream << "< NOT CONNECTED TO " << ipAddress << ":" << port << " >; ";

    char msg[MAX_MESSAGE_LENGTH];

    int8_t bufferSize = clisock->get_buffer_status(msg);
    
    if(bufferSize > 0)
        ostream << " < COMMUNICATION BUFFER: NOT EMPTY; CONTAINING " << bufferSize << " bytes! Data: '" << msg << "' > }";
    else
        ostream << " < COMMUNICATION BUFFER: EMPTY > }";

    ostream.Flush(); // flush the stream
    ara::log::Sync(); // call ara::log::sync
    return ostream; // return the stream
}

} // namespace sock_utils
