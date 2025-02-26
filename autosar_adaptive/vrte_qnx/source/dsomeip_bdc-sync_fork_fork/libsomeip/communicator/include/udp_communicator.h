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

#ifndef SOMEIP_UDP_COMMUNICATOR_H
#define SOMEIP_UDP_COMMUNICATOR_H

#include "defines.h"
#include "log_manager.h"
#include "primitive_types.h"

#include <ara/core/map.h>
#include <ara/core/string.h>
#include <arpa/inet.h>
#include <atomic>
#include <errno.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/types.h>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Message class used for methods and variables from udp_communicator
 */
class udp_communicator
{
public:
    /**
     * \brief Constructor
     */
    udp_communicator();
    /**
     * \brief Destructor
     */
    virtual ~udp_communicator();
    // rule of five
    udp_communicator(const udp_communicator&) = delete;
    udp_communicator(udp_communicator&&)      = delete;
    udp_communicator& operator=(const udp_communicator&) = delete;
    udp_communicator& operator=(udp_communicator&&) = delete;
    /**
     * \brief Function used to stop sending and receiving UDP messages
     */
    void stop();
    /**
     * \brief Function used for sending UDP message
     * \param[in] tx_msg Message to be sent
     * \param[in] addr Destination address
     * \param[in] port Destination port
     * \param[in] socket Socket used for communication
     * \return Positive number if success, otherwise negative number
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    bool send_message(ara::core::Vector<uint8_t> tx_msg, const ara::core::String& addr, port_t port, int socket) const;
    /**
     * \brief Function used for receiving UDP message
     * \param[out] tx_msg Vector used for storing the message
     * \param[in] socket Socket used for communication
     * \param[out] ip_endpoint Remote endpoints
     */
    void receive_message(ara::core::Vector<uint8_t>& p_vector, int socket, ip_endpoint_t& ip_endpoint) const;
    /**
     * \brief Function used for getting the interface name
     * \param[in] fd Socket used for communication
     * \return interface name
     */
    ara::core::String get_interface_name(int fd);
    /**
     * \brief Function used for adding the interface name in map
     * \param[in] fd Socket used for communication
     * \param[out] addr Address of the target interface
     * \return True if setting of interface name is successful, otherwise False
     */
    bool add_interface_name(int fd, const ara::core::String& addr);
    /**
     * \brief Function used for deleting the interface name from map
     * \param[in] fd Socket used for communication
     */
    void delete_interface_name(int fd);
    /**
     * \brief Function used for getting the status of link state
     * \param[in] interface_name network interface name
     * \param[in] fd Socket used for communication
     * \return link state
     */
    static e_link_state_type get_link_state(const ara::core::String& interface_name, int fd);

private:
    std::atomic_bool m_stopped;
    ara::core::Map<ara::core::String, ara::core::Vector<int>> m_interface_map{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
