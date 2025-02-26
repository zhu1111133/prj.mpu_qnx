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

#ifndef SOMEIP_TCP_COMMUNICATOR_H
#define SOMEIP_TCP_COMMUNICATOR_H

#include "defines.h"
#include "log_manager.h"
#include "primitive_types.h"

#include <ara/core/string.h>
#include <arpa/inet.h>
#include <atomic>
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
 * \brief Message class used for methods and variables from tcp_communicator
 */
class tcp_communicator
{
public:
    /**
     * \brief Constructor
     */
    tcp_communicator();
    /**
     * \brief Destructor
     */
    virtual ~tcp_communicator();
    // rule of five
    tcp_communicator(const tcp_communicator&) = delete;
    tcp_communicator(tcp_communicator&&)      = delete;
    tcp_communicator& operator=(const tcp_communicator&) = delete;
    tcp_communicator& operator=(tcp_communicator&&) = delete;
    /**
     * \brief Function used to stop sending and receiving TCP messages
     */
    void stop();
    /**
     * \brief Function used for sending TCP message
     * \param[in] tx_msg Message to be sent
     * \param[in] addr Destination address
     * \param[in] port Destination port
     * \param[in] socket Socket used for communication
     * \return True if success, otherwise False
     */
    bool send_message(ara::core::Vector<uint8_t>&& tx_msg, const ara::core::String& addr, port_t port, int socket) const;
    /**
     * \brief Function used for receiving TCP message
     * \param[out] tx_msg Vector used for storing the message
     * \param[in] socket Socket used for communication
     * \param[out] ip_endpoint Remote endpoints
     */
    void receive_message(ara::core::Vector<uint8_t>& p_vector, int socket, ip_endpoint_t& ip_endpoint) const;

private:
    std::atomic_bool m_stopped;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
