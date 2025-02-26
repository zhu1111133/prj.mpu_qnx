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

#include "someip_utility.h"

#include <chrono>
#include <config_types.h>
#include <sys/time.h>
#include <thread>

#if defined(_QNX_)
#include <sys/nto_version.h> //SEM: Added for _NTO_VERSION
#endif

namespace ara
{
namespace com
{
namespace someip
{
protocol_handler::protocol_handler()
{
}

protocol_handler::~protocol_handler()
{
}

int protocol_handler::accept_socket(int fd, struct sockaddr_in& client_addr)
{
    socklen_t size = static_cast<socklen_t>(sizeof(client_addr));
    /* RULECHECKER_comment(1, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
    int peer_fd = accept(fd, reinterpret_cast<struct sockaddr*>(&client_addr), &size);

    if (peer_fd == -1)
    {
        STRERROR_R_COMPILER(LOG_ERROR,
                            "could not accept new clients :" << error_msg.data() << "{ fd:" << fd << "}",
                            "could not accept new clients :" << ret_error << "{ fd:" << fd << "}",
                            "could not accept new clients :"
                                << "{ fd:" << fd << "}")
    }
    else
    {
        // Disable Nagle's algorithm.
        int sockopt = 1;
        static_cast<void>(
            setsockopt(peer_fd, IPPROTO_TCP, TCP_NODELAY, &sockopt, static_cast<socklen_t>(sizeof(sockopt))));
        LOG_DEBUG("accepted socket"
                  << "{ fd:" << fd << "client_fd:" << peer_fd << "}")
    }

    return peer_fd;
}

int protocol_handler::close_socket(int fd)
{
    LOG_TRACE("START")
    int success = -1;
    if (fd < 0)
    {
        success = 0;
    }
    else
    {
        success = close(fd);
    }
    LOG_TRACE("STOP")
    return success;
}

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
        STRERROR_R_COMPILER(LOG_ERROR,
                            "could not listen to socket :" << error_msg.data() << "{ fd:" << fd << "}",
                            "could not listen to socket :" << ret_error << "{ fd:" << fd << "}",
                            "could not listen to socket :"
                                << "{ fd:" << fd << "}")
    }
    return success;
}

int protocol_handler::connect_socket(int fd, const ara::core::String& dst_addr, port_t dst_port, const socket_op_poll_t timeout_polling)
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
    // Disable Nagle's algorithm.
    int sockopt = 1;
    static_cast<void>(setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &sockopt, static_cast<socklen_t>(sizeof(sockopt))));
    /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
    
    LOG_DEBUG("Waiting for socket to connect" << dst_addr << ":" << dst_port << " polled every "
                                       << timeout_polling.poll_period)
    success = retry_sock_fn(
        [fd, &addr_info]() {
            return connect(fd,
                      reinterpret_cast<const struct sockaddr*>(&addr_info),
                      static_cast<socklen_t>(sizeof(addr_info)));
        },
        timeout_polling.end,
        timeout_polling.poll_period);

    if (success == 0)
    {
        LOG_DEBUG("connected to socket"
                  << "{ fd:" << fd << "dst_addr:" << dst_addr << "dst_port:" << dst_port << "}")
    }
    else
    {
        STRERROR_R_COMPILER(LOG_ERROR,
                            "could not connect to socket :" << error_msg.data() << "{ fd:" << fd << "dst_addr:"
                                                            << dst_addr << "dst_port:" << dst_port << "}",
                            "could not connect to socket :" << ret_error << "{ fd:" << fd << "dst_addr:" << dst_addr
                                                            << "dst_port:" << dst_port << "}",
                            "could not connect to socket :"
                                << "{ fd:" << fd << "dst_addr:" << dst_addr << "dst_port:" << dst_port << "}")
    }
    return success;
}

int protocol_handler::shutdown_socket(int fd)
{
    LOG_TRACE("START")
    int success = -1;
    if (fd > 0)
    {
        success = shutdown(fd, SHUT_RDWR);
    }
    LOG_TRACE("STOP")
    return success;
}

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

    if (addrinfo_out)
    {
        success = socket(addrinfo_out->ai_family, addrinfo_in.ai_socktype, addrinfo_in.ai_protocol);
        freeaddrinfo(addrinfo_out);

        if (success >= 0)
        {
            LOG_DEBUG("created socket"
                      << "{ fd:" << success << "addr:" << addr << "port:" << port << "}")
        }
        else
        {
            STRERROR_R_COMPILER(LOG_ERROR,
                                "could not create socket :" << error_msg.data() << "{ addr:" << addr << "port:" << port
                                                            << "}",
                                "could not create socket :" << ret_error << "{ addr:" << addr << "port:" << port << "}",
                                "could not create socket :"
                                    << "{ addr:" << addr << "port:" << port << "}")
        }
    }
    else
    {
        LOG_ERROR("could not translate network address and service :{ addr:" << addr << "port:" << port << "}")
    }
    return success;
}

int protocol_handler::bind_socket(int fd,
                                  const ara::core::String& addr,
                                  port_t port,
                                  const socket_op_poll_t timeout_polling,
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
    LOG_DEBUG("Waiting for socket on " << addr << ":" << port << " polled every "
                                       << timeout_polling.poll_period)
    success         = retry_sock_fn(
        [fd, &server_addr]() {
            return bind(fd,
                        reinterpret_cast<struct sockaddr*>(&server_addr),
                        static_cast<socklen_t>(sizeof(server_addr)));
        },
        timeout_polling.end,
        timeout_polling.poll_period);

    if (success == 0)
    {
        LOG_DEBUG("binded socket"
                  << "{ fd:" << fd << "addr:" << addr << "port:" << port << "}")

        if (is_multicast)
        {
            struct ip_mreq multicast_info;
            multicast_info.imr_multiaddr.s_addr = inet_addr(addr.c_str());
            multicast_info.imr_interface.s_addr = inet_addr(interface.c_str());
            success = retry_sock_fn(
                [&fd, &multicast_info]() {
                    /* RULECHECKER_comment(4, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
                    return setsockopt(fd,
                                      IPPROTO_IP,
                                      IP_ADD_MEMBERSHIP,
                                      reinterpret_cast<char*>(&multicast_info),
                                      static_cast<socklen_t>(sizeof(multicast_info)));
                },
                timeout_polling.end,
                timeout_polling.poll_period);
            if (success < 0)
            {
                STRERROR_R_COMPILER(LOG_ERROR,
                                    "could not add socket to multicast group :" << error_msg.data() << "{ fd:" << fd
                                                                                << "addr:" << addr << "}",
                                    "could not add socket to multicast group :" << ret_error << "{ fd:" << fd
                                                                                << "addr:" << addr << "}",
                                    "could not add socket to multicast group :"
                                        << "{ fd:" << fd << "addr:" << addr << "}")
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
        STRERROR_R_COMPILER(LOG_WARN,
                            "could not bind socket :" << error_msg.data() << ", using ephemeral port"
                                                      << "{ fd:" << fd << "addr:" << addr << "port:" << port << "}",
                            "could not bind socket :" << ret_error << ", using ephemeral port"
                                                      << "{ fd:" << fd << "addr:" << addr << "port:" << port << "}",
                            "could not bind socket :"
                                << "using ephemeral port"
                                << "{ fd:" << fd << "addr:" << addr << "port:" << port << "}")
    }
    return success;
}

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
        STRERROR_R_COMPILER(LOG_ERROR,
                            "could not reset socket :" << error_msg.data() << "{ fd:" << fd << "}",
                            "could not reset socket :" << ret_error << "{ fd:" << fd << "}",
                            "could not reset socket :"
                                << "{ fd:" << fd << "}")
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
        STRERROR_R_COMPILER(LOG_WARN,
                            "could not set receive timeout :" << error_msg.data() << "{ fd:" << fd
                                                              << "timeout:" << TIME_TIMEOUT_SECONDS << "seconds }",
                            "could not set receive timeout :" << ret_error << "{ fd:" << fd
                                                              << "timeout:" << TIME_TIMEOUT_SECONDS << "seconds }",
                            "could not set receive timeout :"
                                << "{ fd:" << fd << "timeout:" << TIME_TIMEOUT_SECONDS << "seconds }")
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
        STRERROR_R_COMPILER(LOG_WARN,
                            "could not set send timeout :" << error_msg.data() << "{ fd:" << fd
                                                           << "timeout:" << TIME_TIMEOUT_SECONDS << "seconds }",
                            "could not set send timeout :" << ret_error << "{ fd:" << fd
                                                           << "timeout:" << TIME_TIMEOUT_SECONDS << "seconds }",
                            "could not set send timeout :"
                                << "{ fd:" << fd << "timeout:" << TIME_TIMEOUT_SECONDS << "seconds }")
    }
    else
    {
        LOG_DEBUG("send timeout set { fd:" << fd << "timeout:" << TIME_TIMEOUT_SECONDS << "seconds }")
    }
}

void protocol_handler::set_socket_rx_buffer_size(int fd, int buf_len)
{
    if (setsockopt(fd, SOL_SOCKET, SO_RCVBUF, &buf_len, static_cast<socklen_t>(sizeof(buf_len))) < 0)
    {
        STRERROR_R_COMPILER(LOG_WARN,
                            "could not set receive buffer size :" << error_msg.data() << "{ fd:" << fd
                                                                  << "length:" << buf_len << "}",
                            "could not set receive buffer size :" << ret_error << "{ fd:" << fd << "length:" << buf_len
                                                                  << "}",
                            "could not set receive buffer size :"
                                << "{ fd:" << fd << "length:" << buf_len << "}")
    }
    else
    {
        LOG_DEBUG("receive buffer size set { fd:" << fd << "length:" << buf_len << "}")
    }
}

void protocol_handler::set_socket_multicast_if(int fd, const ara::core::String& addr, const bool multicast_loop)
{
    struct in_addr if_addr;
    if_addr.s_addr = inet_addr(addr.c_str());
    uint8_t loop   = multicast_loop;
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
        STRERROR_R_COMPILER(LOG_WARN,
                            "could not set multicast interface :" << error_msg.data() << "{ fd:" << fd
                                                                  << "addr:" << addr << "}",
                            "could not set multicast interface :" << ret_error << "{ fd:" << fd << "addr:" << addr
                                                                  << "}",
                            "could not set multicast interface :"
                                << "{ fd:" << fd << "addr:" << addr << "}")
    }
    else
    {
        LOG_DEBUG("multicast interface set { fd:" << fd << "addr:" << addr << "}")
    }
}

void protocol_handler::set_socket_ipv4_ttl(int fd, int ip_ttl)
{
    if (setsockopt(fd, IPPROTO_IP, IP_TTL, &ip_ttl, static_cast<socklen_t>(sizeof(ip_ttl))) < 0)
    {
        STRERROR_R_COMPILER(LOG_WARN,
                            "could not set IP_TTL :" << error_msg.data() << "{ fd:" << fd << "ipv4 ttl:" << ip_ttl
                                                     << "}",
                            "could not set IP_TTL :" << ret_error << "{ fd:" << fd << "ipv4 ttl:" << ip_ttl << "}",
                            "could not set IP_TTL :"
                                << "{ fd:" << fd << "ipv4 ttl:" << ip_ttl << "}")
    }
    else
    {
        LOG_DEBUG("IP_TTL set { fd:" << fd << "ipv4 ttl:" << ip_ttl << "}")
    }
}

void protocol_handler::set_socket_ipv4_multicast_ttl(int fd, unsigned char ip_ttl)
{
    if (setsockopt(fd, IPPROTO_IP, IP_MULTICAST_TTL, &ip_ttl, static_cast<socklen_t>(sizeof(ip_ttl))) < 0)
    {
        STRERROR_R_COMPILER(LOG_WARN,
                            "could not set IP_MULTICAST_TTL :" << error_msg.data() << "{ fd:" << fd
                                                               << "ipv4 ttl:" << ip_ttl << "}",
                            "could not set IP_MULTICAST_TTL :" << ret_error << "{ fd:" << fd << "ipv4 ttl:" << ip_ttl
                                                               << "}",
                            "could not set IP_MULTICAST_TTL :"
                                << "{ fd:" << fd << "ipv4 ttl:" << ip_ttl << "}")
    }
    else
    {
        LOG_DEBUG("IP_MULTICAST_TTL set { fd:" << fd << "ipv4 ttl:" << ip_ttl << "}")
    }
}

template<typename T>
void protocol_handler::set_socket_vlan_priority(int fd, T priority)
{
//#ifdef _QNX_
  //  if (setsockopt(fd, SOL_SOCKET, SO_VLANPRIO, &priority, static_cast<socklen_t>(sizeof(priority))) < 0)
#if defined(_QNX_) 
# ifndef _NTO_VERSION
#   error _NTO_VERSION not defined
# elif (_NTO_VERSION <= 710)
    // QNX 7.1 defines socket attribute to set the VLAN priority
    auto r = setsockopt(fd, SOL_SOCKET, SO_VLANPRIO, &priority, static_cast<socklen_t>(sizeof(priority)));
# else 
    // QNX 8.0 does not support attribute, VLAN priority set via ifconfig
    auto r = -1; // assume failure
# endif
#else
  //  if (setsockopt(fd, SOL_SOCKET, SO_PRIORITY, &priority, static_cast<socklen_t>(sizeof(priority))) < 0)
		  auto r = setsockopt(fd, SOL_SOCKET, SO_PRIORITY, &priority, static_cast<socklen_t>(sizeof(priority)));
#endif
    if ( r < 0 )
    {
        STRERROR_R_COMPILER(LOG_WARN,
                            "could not set vlan priority :" << error_msg.data() << "{ fd:" << fd
                                                            << "priority:" << priority << "}",
                            "could not set vlan priority :" << ret_error << "{ fd:" << fd << "priority:" << priority
                                                            << "}",
                            "could not set vlan priority :"
                                << "{ fd:" << fd << "priority:" << priority << "}")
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
