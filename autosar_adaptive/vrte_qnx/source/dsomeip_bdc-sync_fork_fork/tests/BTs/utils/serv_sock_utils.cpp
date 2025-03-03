/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "serv_sock_utils.h"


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

ServSock::ServSock(const char* ip, uint16_t port, std::chrono::milliseconds poll_rate) noexcept
    : poll_rate{poll_rate}
{
    this->serSD = socket(AF_INET, SOCK_STREAM, 0);
    
    if (this->serSD < 0)
    {
        exit(display_errno(__LINE__, true));
    }

    int reuse = 1; // enable reuse option for master socket

    if(setsockopt(this->serSD, SOL_SOCKET, SO_REUSEADDR, (char*) & reuse, static_cast<socklen_t>(sizeof(reuse))) < 0)
    {
        exit(display_errno(__LINE__, true));
    }

    if(setsockopt(this->serSD, SOL_SOCKET, SO_REUSEPORT, (char*) & reuse, static_cast<socklen_t>(sizeof(reuse))) < 0)
    {
        exit(display_errno(__LINE__, true));
    }

    serAddr.sin_family      = AF_INET;
    serAddr.sin_addr.s_addr = inet_addr(ip);
    serAddr.sin_port        = htons(port);

    if (bind(this->serSD, (struct sockaddr*)&serAddr, sizeof(serAddr)) == -1)
    {
        exit(display_errno(__LINE__, true));
    }
    
    if (listen(this->serSD, 1) == -1)
    {
        exit(display_errno(__LINE__, true));
    }

    socklen_t clientAddrLen = static_cast<socklen_t>(sizeof(clientAddress));

    do
    {
    this->cliSD = accept(this->serSD, (struct sockaddr*)&clientAddress, &clientAddrLen);
    if (this->cliSD== -1)
    {
        (void)display_errno(__LINE__, true);
    }

    Logger::GetInstance().LogInfo() << "Still waiting for new connections...";

    std::this_thread::sleep_for(std::chrono::milliseconds(this->poll_rate));

    }
    while(this->cliSD == -1);
}

ServSock::ServSock(ServSock&& other) noexcept
    : serSD(-1), poll_rate(std::chrono::milliseconds{0}), serAddr({})
{
    *this = std::move(other);
}

ServSock& ServSock::operator=(ServSock&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }

    if(cliSD >= 0 && close(cliSD) < 0)
    {
        exit(display_errno(__LINE__, true));
    }

    if (serSD >= 0 && close(serSD) < 0)
    {
        exit(display_errno(__LINE__, true));
    }

    serSD = std::exchange(other.serSD, -1);
    poll_rate  = std::exchange(other.poll_rate, std::chrono::milliseconds{0});
    serAddr    = std::move(other.serAddr);
    memset(&other.serAddr, 0, sizeof other.serAddr);

    return *this;
}

ServSock::~ServSock() noexcept
{
    if (serSD > 0)
    {
        (void)shutdown(serSD, SHUT_RDWR);
        (void)close(serSD);
    }
}

void ServSock::send_message(const char* msg) const
{
    if (send(cliSD, msg, strlen(msg), 0) < 0)
    {
        (void)display_errno(__LINE__, true);
    }
}

void ServSock::send_message(const void* msg, size_t length) const
{
    if (send(cliSD, msg, length, 0) < 0)
    {
        (void)display_errno(__LINE__, true);
    }
}

int ServSock::get_message(char* msg, size_t length) const
{
    ssize_t size = -1;
    if ((size = recv(cliSD, msg, length, 0)) < 0)
    {
        (void)display_errno(__LINE__, true);
    }
    return static_cast<int>(size);
}

std::chrono::milliseconds ServSock::get_poll_rate() const noexcept
{
    return poll_rate;
}

int ServSock::get_message_timeout(char* msg, size_t length, const unsigned int timeout)
{
    fd_set set;
    FD_ZERO(&set);
    FD_SET(this->cliSD, &set);
    if(this->cliSD <= 0)
    {
        return -2;
    }
    struct timeval timeoutLocal;
    timeoutLocal.tv_usec = timeout * 1000;
    int rv = select(cliSD + 1, &set, nullptr, nullptr, &timeoutLocal);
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

bool ServSock::get_connection_status(char * IP, uint16_t port) const {
    struct sockaddr_in peerAddress;
    socklen_t peerAddressLength = sizeof(peerAddress);

    // Get the remote endpoint information
    if (getpeername(this->cliSD, (struct sockaddr*)&peerAddress, &peerAddressLength) == -1) {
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

void ServSock::set_non_blocking(const std::chrono::milliseconds& timeout_ms)
{
    struct timeval timeout;
    #ifdef __QNX__
        timeout.tv_usec = (static_cast<int>(timeout_ms.count()) % 1000) * 1000;
    #else // linux
        timeout.tv_usec = reinterpret_cast<__suseconds_t>(timeout_ms.count() % 1000) * 1000;
    #endif // end __QNX__

    if(setsockopt(this->cliSD, SOL_SOCKET, SO_RCVTIMEO, &timeout, static_cast<socklen_t>(sizeof(timeout))) < 0)
    {
        exit(display_errno(__LINE__, true));
    }
}

void ServSock::set_blocking()
{
    struct timeval timeout;

    #ifdef __QNX__
        timeout.tv_usec = static_cast<suseconds_t>(0);
    #else // linux
        timeout.tv_usec = static_cast<__suseconds_t>(0);
    #endif // __QNX__

    // setting timeout back to 0 makes socket blocking again
    if(setsockopt(this->cliSD, SOL_SOCKET, SO_RCVTIMEO, &timeout, static_cast<socklen_t>(sizeof(timeout))) < 0)
    {
        exit(display_errno(__LINE__, true));
    }
}

int8_t ServSock::get_buffer_status(char * msg) const
{
    memset(msg, 0, MAX_MESSAGE_LENGTH);
    return static_cast<int8_t>(recv(this->cliSD, msg, MAX_MESSAGE_LENGTH, MSG_PEEK)); // use MSG_PEEK only to consult information and not to consume it
}

ara::log::LogStream& operator <<(ara::log::LogStream& ostream, const std::unique_ptr<ServSock>& servSock)
{
    ostream << "CONTROL_CHANNEL OBJECT { < ";
    if(!servSock)
    {
        ostream << " NOT CREATED! > }";
        ostream.Flush();
        ara::log::Sync();
        return ostream;
    }

    sockaddr_in clientAddress;

    clientAddress = servSock->get_clientAddress();


    // Extract IP address and port
    char* ipAddress = inet_ntoa(clientAddress.sin_addr);
    int port = ntohs(clientAddress.sin_port);
    
    ostream << "< at " << servSock.get() << " >; ";
    
    bool connected = servSock->get_connection_status(ipAddress, static_cast<uint16_t>(port)); // get connection to peer status

    if(connected)
        ostream << "< CONNECTED TO " << ipAddress << ":" << port << " >; "; 
    else
        ostream << "< NOT CONNECTED TO " << ipAddress << ":" << port << " >; ";

    char msg[MAX_MESSAGE_LENGTH];

    int8_t bufferSize = servSock->get_buffer_status(msg);
    
    if(bufferSize > 0)
        ostream << " < COMMUNICATION BUFFER: NOT EMPTY; CONTAINING " << bufferSize << " bytes! Data: '" << msg << "' > }";
    else
        ostream << " < COMMUNICATION BUFFER: EMPTY > }";

    ostream.Flush(); // flush the stream
    ara::log::Sync(); // call ara::log::sync
    return ostream; // return the stream
}



} // namespace sock_utils
