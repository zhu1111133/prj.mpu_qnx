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

#ifndef SOMEIP_PROTOCOL_HANDLER_H
#define SOMEIP_PROTOCOL_HANDLER_H

#include "defines.h"
#include "log_manager.h"

#include <ara/core/string.h>
#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <sys/types.h>

namespace ara
{
namespace com
{
namespace someip
{
class protocol_handler
{
public:
    protocol_handler();
    virtual ~protocol_handler();
    static int listento_socket(int fd);
    static int shutdown_socket(int fd);
    static int close_socket(int fd);
    static int reset_socket(int fd);
    static int accept_socket(int fd, struct sockaddr_in& client_addr);
    static int create_socket(const ara::core::String& addr, int port, bool is_tcp);
    static int connect_socket(int fd, const ara::core::String& dst_addr, port_t dst_port);
    static int bind_socket(int fd,
                           const ara::core::String& addr,
                           port_t port,
                           bool is_multicast                  = false,
                           const ara::core::String& interface = "0.0.0.0");
    static void set_socket_timeout(int fd);
    static void set_socket_rx_buffer_size(int fd, int buf_len);
    static void set_socket_multicast_if(int fd, const ara::core::String& addr);
    static void set_socket_ipv4_ttl(int fd, int ip_ttl);
    static void set_socket_ipv4_multicast_ttl(int fd, unsigned char ip_ttl);
    template<typename T>
    static void set_socket_vlan_priority(int fd, T priority);

protected:
    protocol_handler(const protocol_handler&)            = default;
    protocol_handler(protocol_handler&&)                 = default;
    protocol_handler& operator=(const protocol_handler&) = default;
    protocol_handler& operator=(protocol_handler&&)      = default;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
