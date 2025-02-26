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
#include "config_types.h"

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
/**
 * \brief Message class used for methods and variables from protocol_handler
 */
class protocol_handler
{
public:
    /**
     * \brief Constructor
     */
    protocol_handler();
    /**
     * \brief Destructor
     */
    virtual ~protocol_handler();
    /**
     * \brief Listens to the socket for incoming connection requests
     * \param[in] fd Socket used for communication
     * \return Positive number if success, otherwise negative number
     */
    static int listento_socket(int fd);
    /**
     * \brief Shutdowns the socket
     * \param[in] fd Socket used for communication
     * \return Positive number if success, otherwise negative number
     */
    static int shutdown_socket(int fd);

    /**
     * \brief Closes the socket
     * \param[in] fd Socket used for communication
     * \return Positive number if success, otherwise negative number
     */
    static int close_socket(int fd);
    /**
     * \brief Resets the socket - Close and start socketEMF
     * \param[in] fd Socket used for communication
     * \return Positive number if success, otherwise negative number
     */
    static int reset_socket(int fd);
    /**
     * \brief Creates new connected socket
     * \param[in] fd Socket used for communication
     * \param[out] client_addr Socket address information
     * \return file descriptor
     */
    static int accept_socket(int fd, struct sockaddr_in& client_addr);
    /**
     * \brief Creates socket used for communications
     * \param[in] addr Source address
     * \param[in] port Source port
     * \param[in] is_tcp True if protocol is TCP, otherwise False
     * \return socket
     */
    static int create_socket(const ara::core::String& addr, int port, bool is_tcp);
    /**
     * \brief Connects to the server endpoints
     * \param[in] fd Socket used for communication
     * \param[in] dst_addr Destination address
     * \param[in] dst_port Destination port
     * \return Positive number if success, otherwise negative number
     */
    static int connect_socket(int fd, const ara::core::String& dst_addr, port_t dst_port, const socket_op_poll_t timeout_polling);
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
    static int bind_socket(int fd,
                           const ara::core::String& addr,
                           port_t port,
                           const socket_op_poll_t timeout_polling,
                           bool is_multicast                  = false,
                           const ara::core::String& interface = "0.0.0.0");
    /**
     * \brief Set socket timeout option
     * \param[in] fd Socket used for communication
     */
    static void set_socket_timeout(int fd);
    /**
     * \brief Set so_rcv_buf socket option
     * \param[in] fd Socket used for communication
     * \param[in] int buf_len value used for setting option
     */
    static void set_socket_rx_buffer_size(int fd, int buf_len);
    /**
     * \brief Set multicast interface socket option
     * \param[in] fd Socket used for communication
     * \param[in] addr Source address
     * \param[in] multicast_loop See own trafic when is true
     */
    static void set_socket_multicast_if(int fd, const ara::core::String& addr, const bool multicast_loop);
    /**
     * \brief Set ipv4_ttl socket option
     * \param[in] fd Socket used for communication
     * \param[in] ip_ttl time-to-live value to be set
     */
    static void set_socket_ipv4_ttl(int fd, int ip_ttl);
    /**
     * \brief Set ipv4_multicast_ttl socket option
     * \param[in] fd Socket used for communication
     * \param[in] ip_ttl time-to-live value to be set
     */
    static void set_socket_ipv4_multicast_ttl(int fd, unsigned char ip_ttl);
    /**
     * \brief Set vlan priority socket option
     * \param[in] fd Socket used for communication
     * \param[in] priority Priority to be set in the socket
     */
    template<typename T>
    static void set_socket_vlan_priority(int fd, T priority);

protected:
    protocol_handler(const protocol_handler&) = default;
    protocol_handler(protocol_handler&&)      = default;
    protocol_handler& operator=(const protocol_handler&) = default;
    protocol_handler& operator=(protocol_handler&&) = default;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
