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
class udp_communicator
{
public:
    udp_communicator();
    virtual ~udp_communicator();
    // rule of five
    udp_communicator(const udp_communicator&)            = delete;
    udp_communicator(udp_communicator&&)                 = delete;
    udp_communicator& operator=(const udp_communicator&) = delete;
    udp_communicator& operator=(udp_communicator&&)      = delete;
    void stop();
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    bool send_message(ara::core::Vector<uint8_t> tx_msg, const ara::core::String& addr, port_t port, int socket) const;
    void receive_message(ara::core::Vector<uint8_t>& p_vector, int socket, ip_endpoint_t& ip_endpoint) const;
    ara::core::String get_interface_name(int fd);
    bool add_interface_name(int fd, const ara::core::String& addr);
    void delete_interface_name(int fd);
    static e_link_state_type get_link_state(const ara::core::String& interface_name, int fd);

private:
    std::atomic_bool m_stopped;
    ara::core::Map<ara::core::String, ara::core::Vector<int>> m_interface_map{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
