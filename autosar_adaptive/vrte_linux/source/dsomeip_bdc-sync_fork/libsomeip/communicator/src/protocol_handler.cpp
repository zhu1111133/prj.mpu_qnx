//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#include "protocol_handler.h"

#include <chrono>
#include <sys/time.h>
#include <thread>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
protocol_handler::protocol_handler()
{
}

/**
 * \brief Destructor
 */
protocol_handler::~protocol_handler()
{
}

/**
 * \brief Creates new connected socket
 * \param[in] fd Socket used for communication
 * \param[out] client_addr Socket address information
 * \return file descriptor
 */
int protocol_handler::accept_socket(int fd, struct sockaddr_in& client_addr)
{
    socklen_t size = static_cast<socklen_t>(sizeof(client_addr));
    /* RULECHECKER_comment(1, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
    int peer_fd = accept(fd, reinterpret_cast<struct sockaddr*>(&client_addr), &size);

    if (peer_fd == -1)
    {
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
        auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
        if (ret_error)
        {
            LOG_ERROR("could not accept new clients :" << ret_error << "{ fd:" << fd << "}")
        }
        else
        {
            LOG_ERROR("could not accept new clients :"
                      << "{ fd:" << fd << "}")
        }
    }
    else
    {
        LOG_DEBUG("accepted socket"
                  << "{ fd:" << fd << "client_fd:" << peer_fd << "}")
    }

    return peer_fd;
}

/**
 * \brief Closes the socket
 * \param[in] fd Socket used for communication
 * \return Positive number if success, otherwise negative number
 */
int protocol_handler::close_socket(int fd)
{
    int success = -1;
    if (fd == success)
    {
        success = 0;
    }
    else
    {
        success = close(fd);
    }
    return success;
}

/**
 * \brief Listens to the socket for incoming connection requests
 * \param[in] fd Socket used for communication
 * \return Positive number if success, otherwise negative number
 */
int protocol_handler::listento_socket(int fd)
{
    int success = -1;
    success     = listen(fd, TCP_MAX_PEER_CONNECTION);
    if (success == 0)
    {
        LOG_DEBUG("listened to socket"
                  << "{ fd:" << fd << "}")
    }
    else
    {
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
        auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
        if (ret_error)
        {
            LOG_ERROR("could not listen to socket :" << ret_error << "{ fd:" << fd << "}")
        }
        else
        {
            LOG_ERROR("could not listen to socket :"
                      << "{ fd:" << fd << "}")
        }
    }
    return success;
}

/**
 * \brief Connects to the server endpoints
 * \param[in] fd Socket used for communication
 * \param[in] dst_addr Destination address
 * \param[in] dst_port Destination port
 * \return Positive number if success, otherwise negative number
 */
int protocol_handler::connect_socket(int fd, const ara::core::String& dst_addr, port_t dst_port)
{
    int success = -1;
    struct sockaddr_in addr_info;
    static_cast<void>(memset(&addr_info, 0, sizeof(addr_info)));

    addr_info.sin_family      = static_cast<sa_family_t>(AF_INET);
    addr_info.sin_addr.s_addr = inet_addr(dst_addr.c_str());
    /* RULECHECKER_comment(3, 1, check_underlying_signedness_conversion, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
    /* RULECHECKER_comment(2, 1, check_bitop_recast, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
    /* RULECHECKER_comment(1, 1, check_bitop_type, "External library is bit operations with signed constant.", true) */
    addr_info.sin_port = htons(dst_port);
    /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
    success = connect(fd,
                      reinterpret_cast<const struct sockaddr*>(&addr_info),
                      static_cast<socklen_t>(sizeof(addr_info)));

    if (success == 0)
    {
        LOG_DEBUG("connected to socket"
                  << "{ fd:" << fd << "dst_addr:" << dst_addr << "dst_port:" << dst_port << "}")
    }
    else
    {
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
        auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
        if (ret_error)
        {
            LOG_ERROR("could not connect to socket :" << ret_error << "{ fd:" << fd << "dst_addr:" << dst_addr
                                                      << "dst_port:" << dst_port << "}")
        }
        else
        {
            LOG_ERROR("could not connect to socket :"
                      << "{ fd:" << fd << "dst_addr:" << dst_addr << "dst_port:" << dst_port << "}")
        }
    }
    return success;
}

/**
 * \brief Shutdowns the socket
 * \param[in] fd Socket used for communication
 * \return Positive number if success, otherwise negative number
 */
int protocol_handler::shutdown_socket(int fd)
{
    int success = -1;
    if (fd > 0)
    {
        success = shutdown(fd, SHUT_RDWR);
    }
    return success;
}

/**
 * \brief Creates socket used for communications
 * \param[in] addr Source address
 * \param[in] port Source port
 * \param[in] is_tcp True if protocol is TCP, otherwise False
 * \return socket
 */
int protocol_handler::create_socket(const ara::core::String& addr, int port, bool is_tcp)
{
    int success = -1;
    struct addrinfo addrinfo_in;
    struct addrinfo* addrinfo_out;
    static_cast<void>(memset(&addrinfo_in, 0, sizeof(addrinfo_in)));
    addrinfo_in.ai_family = AF_INET;
    if (is_tcp)
    {
        addrinfo_in.ai_socktype = SOCK_STREAM;
        addrinfo_in.ai_protocol = IPPROTO_TCP;
    }
    else
    {
        addrinfo_in.ai_socktype = SOCK_DGRAM;
        addrinfo_in.ai_protocol = IPPROTO_UDP;
    }
    static_cast<void>(getaddrinfo(addr.c_str(), std::to_string(port).c_str(), &addrinfo_in, &addrinfo_out));
    success = socket(addrinfo_out->ai_family, addrinfo_in.ai_socktype, addrinfo_in.ai_protocol);
    freeaddrinfo(addrinfo_out);

    if (success >= 0)
    {
        LOG_DEBUG("created socket"
                  << "{ fd:" << success << "addr:" << addr << "port:" << port << "}")
    }
    else
    {
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
        auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
        if (ret_error)
        {
            LOG_ERROR("could not create socket :" << ret_error << "{ addr:" << addr << "port:" << port << "}")
        }
        else
        {
            LOG_ERROR("could not create socket :"
                      << "{ addr:" << addr << "port:" << port << "}")
        }
    }
    return success;
}

/**
 * \brief Binds the socket with the provided source ip and port
 * \param[in] fd Socket used for communication
 * \param[in] addr Source address
 * \param[in] port Source port
 * \param[in] multicast True if multicast, otherwise False
 * \param[in] multicast_addr Multicast address
 * \param[in] interface Interface address for multicast transmission
 * \return Positive number if success, otherwise negative number
 */
int protocol_handler::bind_socket(int fd,
                                  const ara::core::String& addr,
                                  port_t port,
                                  bool is_multicast,
                                  const ara::core::String& interface)
{
    int success = -1;
    int option  = 1;
    struct sockaddr_in server_addr;
    static_cast<void>(memset(&server_addr, 0, sizeof(server_addr)));
    server_addr.sin_family      = static_cast<sa_family_t>(AF_INET);
    server_addr.sin_addr.s_addr = inet_addr(addr.c_str());
    /* RULECHECKER_comment(3, 1, check_underlying_signedness_conversion, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
    /* RULECHECKER_comment(2, 1, check_bitop_recast, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
    /* RULECHECKER_comment(1, 1, check_bitop_type, "External library is bit operations with signed constant.", true) */
    server_addr.sin_port = htons(port);
    static_cast<void>(setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &option, static_cast<socklen_t>(sizeof(option))));
    /* RULECHECKER_comment(1, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
    success = bind(fd, reinterpret_cast<struct sockaddr*>(&server_addr), static_cast<socklen_t>(sizeof(server_addr)));
    if (success == 0)
    {
        LOG_DEBUG("binded socket"
                  << "{ fd:" << fd << "addr:" << addr << "port:" << port << "}")

        if (is_multicast)
        {
            struct ip_mreq multicast_info;
#ifdef __AUBIST_AP_OS_DEP_PART_EMCOS__
            multicast_info.imr_multiaddr = inet_addr(addr.c_str());
            multicast_info.imr_interface = inet_addr(interface.c_str());
#else  // __AUBIST_AP_OS_DEP_PART_EMCOS__
            multicast_info.imr_multiaddr.s_addr = inet_addr(addr.c_str());
            multicast_info.imr_interface.s_addr = inet_addr(interface.c_str());
#endif // __AUBIST_AP_OS_DEP_PART_EMCOS__

            /* RULECHECKER_comment(4, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
            if (setsockopt(fd,
                           IPPROTO_IP,
                           IP_ADD_MEMBERSHIP,
                           reinterpret_cast<char*>(&multicast_info),
                           static_cast<socklen_t>(sizeof(multicast_info)))
                < 0)
            {
                ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
                auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
                if (ret_error)
                {
                    LOG_ERROR("could not add socket to multicast group :" << ret_error << "{ fd:" << fd
                                                                          << "addr:" << addr << "}")
                }
                else
                {
                    LOG_ERROR("could not add socket to multicast group :"
                              << "{ fd:" << fd << "addr:" << addr << "}")
                }
                success = -1;
            }
            else
            {
                LOG_DEBUG("added socket to multicast group"
                          << "{ fd:" << fd << "addr:" << addr << "}")
            }
        }
    }
    else
    {
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
        auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
        if (ret_error)
        {
            LOG_WARN("could not bind socket :" << ret_error << ", using ephemeral port"
                                               << "{ fd:" << fd << "addr:" << addr << "port:" << port << "}")
        }
        else
        {
            LOG_WARN("could not bind socket :"
                     << "using ephemeral port"
                     << "{ fd:" << fd << "addr:" << addr << "port:" << port << "}")
        }
    }
    return success;
}

/**
 * \brief Resets the socket - Close and start socketEMF
 * \param[in] fd Socket used for communication
 * \return Positive number if success, otherwise negative number
 */
int protocol_handler::reset_socket(int fd)
{
    int success = -1;
    struct linger linger_s;
    // linger is on active state
    linger_s.l_onoff = 1;
    // timeout interaval in in seconds
    linger_s.l_linger = 0;

    success = setsockopt(fd, SOL_SOCKET, SO_LINGER, &linger_s, static_cast<socklen_t>(sizeof(linger_s)));
    if (success)
    {
        success = close(fd);
    }
    if (success == 0)
    {
        LOG_DEBUG("reset socket { fd:" << fd << "}")
    }
    else
    {
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
        auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
        if (ret_error)
        {
            LOG_ERROR("could not reset socket :" << ret_error << "{ fd:" << fd << "}")
        }
        else
        {
            LOG_ERROR("could not reset socket :"
                      << "{ fd:" << fd << "}")
        }
    }
    return success;
}

void protocol_handler::set_socket_timeout(int fd)
{
    // set socket options
    struct timeval time_value;
    time_value.tv_sec = TIME_TIMEOUT_SECONDS;
#ifdef _QNX_
    time_value.tv_usec = static_cast<int>(TIME_TIMEOUT_USECONDS);
#else
    time_value.tv_usec = TIME_TIMEOUT_USECONDS;
#endif
    /* RULECHECKER_comment(4, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
    if (setsockopt(fd,
                   SOL_SOCKET,
                   SO_RCVTIMEO,
                   reinterpret_cast<struct timeval*>(&time_value),
                   static_cast<socklen_t>(sizeof(struct timeval)))
        < 0)
    {
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
        auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
        if (ret_error)
        {
            LOG_WARN("could not set receive timeout :" << ret_error << "{ fd:" << fd
                                                       << "timeout:" << TIME_TIMEOUT_SECONDS << "seconds }")
        }
        else
        {
            LOG_WARN("could not set receive timeout :"
                     << "{ fd:" << fd << "timeout:" << TIME_TIMEOUT_SECONDS << "seconds }")
        }
    }
    else
    {
        LOG_DEBUG("receive timeout set { fd:" << fd << "timeout:" << TIME_TIMEOUT_SECONDS << "seconds }")
    }

    /* RULECHECKER_comment(4, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
    if (setsockopt(fd,
                   SOL_SOCKET,
                   SO_SNDTIMEO,
                   reinterpret_cast<struct timeval*>(&time_value),
                   static_cast<socklen_t>(sizeof(struct timeval)))
        < 0)
    {
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
        auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
        if (ret_error)
        {
            LOG_WARN("could not set send timeout :" << ret_error << "{ fd:" << fd << "timeout:" << TIME_TIMEOUT_SECONDS
                                                    << "seconds }")
        }
        else
        {
            LOG_WARN("could not set send timeout :"
                     << "{ fd:" << fd << "timeout:" << TIME_TIMEOUT_SECONDS << "seconds }")
        }
    }
    else
    {
        LOG_DEBUG("send timeout set { fd:" << fd << "timeout:" << TIME_TIMEOUT_SECONDS << "seconds }")
    }
}

/**
 * \brief Set so_rcv_buf socket option
 * \param[in] fd Socket used for communication
 * \param[in] int buf_len value used for setting option
 */
void protocol_handler::set_socket_rx_buffer_size(int fd, int buf_len)
{
    if (setsockopt(fd, SOL_SOCKET, SO_RCVBUF, &buf_len, static_cast<socklen_t>(sizeof(buf_len))) < 0)
    {
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
        auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
        if (ret_error)
        {
            LOG_WARN("could not set receive buffer size :" << ret_error << "{ fd:" << fd << "length:" << buf_len << "}")
        }
        else
        {
            LOG_WARN("could not set receive buffer size :"
                     << "{ fd:" << fd << "length:" << buf_len << "}")
        }
    }
    else
    {
        LOG_DEBUG("receive buffer size set { fd:" << fd << "length:" << buf_len << "}")
    }
}

/**
 * \brief Set multicast interface socket option
 * \param[in] fd Socket used for communication
 * \param[in] addr Source address
 */
void protocol_handler::set_socket_multicast_if(int fd, const ara::core::String& addr)
{
    struct in_addr if_addr;
    if_addr.s_addr = inet_addr(addr.c_str());
    uint8_t loop   = 0U;
    if (setsockopt(fd, IPPROTO_IP, IP_MULTICAST_LOOP, &loop, static_cast<socklen_t>(sizeof(loop))) < 0)
    {
        LOG_WARN("could not set multicast loop disable:"
                 << "{ fd:" << fd << "}")
    }
    else
    {
        LOG_DEBUG("multicast loop disabled { fd:" << fd << "}")
    }
    /* RULECHECKER_comment(4, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
    if (setsockopt(fd,
                   IPPROTO_IP,
                   IP_MULTICAST_IF,
                   reinterpret_cast<char*>(&if_addr),
                   static_cast<socklen_t>(sizeof(if_addr)))
        < 0)
    {
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
        auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
        if (ret_error)
        {
            LOG_WARN("could not set multicast interface :" << ret_error << "{ fd:" << fd << "addr:" << addr << "}")
        }
        else
        {
            LOG_WARN("could not set multicast interface :"
                     << "{ fd:" << fd << "addr:" << addr << "}")
        }
    }
    else
    {
        LOG_DEBUG("multicast interface set { fd:" << fd << "addr:" << addr << "}")
    }
}

/**
 * \brief Set ipv4_ttl socket option
 * \param[in] fd Socket used for communication
 * \param[in] ip_ttl time-to-live value to be set
 */
void protocol_handler::set_socket_ipv4_ttl(int fd, int ip_ttl)
{
    if (setsockopt(fd, IPPROTO_IP, IP_TTL, &ip_ttl, static_cast<socklen_t>(sizeof(ip_ttl))) < 0)
    {
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
        auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
        if (ret_error)
        {
            LOG_WARN("could not set IP_TTL :" << ret_error << "{ fd:" << fd << "ipv4 ttl:" << ip_ttl << "}")
        }
        else
        {
            LOG_WARN("could not set IP_TTL :"
                     << "{ fd:" << fd << "ipv4 ttl:" << ip_ttl << "}")
        }
    }
    else
    {
        LOG_DEBUG("IP_TTL set { fd:" << fd << "ipv4 ttl:" << ip_ttl << "}")
    }
}

/**
 * \brief Set ipv4_multicast_ttl socket option
 * \param[in] fd Socket used for communication
 * \param[in] ip_ttl time-to-live value to be set
 */
void protocol_handler::set_socket_ipv4_multicast_ttl(int fd, unsigned char ip_ttl)
{
    if (setsockopt(fd, IPPROTO_IP, IP_MULTICAST_TTL, &ip_ttl, static_cast<socklen_t>(sizeof(ip_ttl))) < 0)
    {
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
        auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
        if (ret_error)
        {
            LOG_WARN("could not set IP_MULTICAST_TTL :" << ret_error << "{ fd:" << fd << "ipv4 ttl:" << ip_ttl << "}")
        }
        else
        {
            LOG_WARN("could not set IP_MULTICAST_TTL :"
                     << "{ fd:" << fd << "ipv4 ttl:" << ip_ttl << "}")
        }
    }
    else
    {
        LOG_DEBUG("IP_MULTICAST_TTL set { fd:" << fd << "ipv4 ttl:" << ip_ttl << "}")
    }
}

/**
 * \brief Set vlan priority socket option
 * \param[in] fd Socket used for communication
 * \param[in] priority Priority to be set in the socket
 */
template<typename T>
void protocol_handler::set_socket_vlan_priority(int fd, T priority)
{
#ifdef _QNX_
    if (setsockopt(fd, SOL_SOCKET, SO_VLANPRIO, &priority, static_cast<socklen_t>(sizeof(priority))) < 0)
#else
    if (setsockopt(fd, SOL_SOCKET, SO_PRIORITY, &priority, static_cast<socklen_t>(sizeof(priority))) < 0)
#endif
    {
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
        auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
        if (ret_error)
        {
            LOG_WARN("could not set vlan priority :" << ret_error << "{ fd:" << fd << "priority:" << priority << "}")
        }
        else
        {
            LOG_WARN("could not set vlan priority :"
                     << "{ fd:" << fd << "priority:" << priority << "}")
        }
    }
    else
    {
        LOG_DEBUG("vlan priority set { fd:" << fd << "priority:" << priority << "}")
    }
}

#ifdef _QNX_
template void protocol_handler::set_socket_vlan_priority<unsigned char>(int, unsigned char);
#else
template void protocol_handler::set_socket_vlan_priority<int>(int, int);
#endif

} // namespace someip
} // namespace com
} // namespace ara
