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

#include "tcp_communicator.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
tcp_communicator::tcp_communicator() : m_stopped(false)
{
}

/**
 * \brief Destructor
 */
tcp_communicator::~tcp_communicator()
{
}

/**
 * \brief Function used to stop sending and receiving TCP messages
 */
void tcp_communicator::stop()
{
    m_stopped.store(true, std::memory_order_release);
}

/**
 * \brief Function used for sending TCP message
 * \param[in] tx_msg Message to be sent
 * \param[in] addr Destination address
 * \param[in] port Destination port
 * \param[in] socket Socket used for communication
 * \return True if success, otherwise False
 */
bool tcp_communicator::send_message(ara::core::Vector<uint8_t>&& tx_msg,
                                    const ara::core::String& addr,
                                    port_t port,
                                    int socket) const
{
    LOG_TRACE("START")
    ssize_t success   = -1;
    bool return_value = false;
    struct sockaddr_in addr_info;
    static_cast<void>(memset(&addr_info, EMPTY, sizeof(addr_info)));
    addr_info.sin_family      = static_cast<sa_family_t>(AF_INET);
    addr_info.sin_addr.s_addr = inet_addr(addr.c_str());
    /* RULECHECKER_comment(3, 1, check_underlying_signedness_conversion, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
    /* RULECHECKER_comment(2, 1, check_bitop_recast, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
    /* RULECHECKER_comment(1, 1, check_bitop_type, "External library is bit operations with signed constant.", true) */
    addr_info.sin_port = htons(port);
    int sockopt        = 1;
    static_cast<void>(setsockopt(socket, IPPROTO_TCP, TCP_NODELAY, &sockopt, static_cast<socklen_t>(sizeof(sockopt))));
    /* RULECHECKER_comment(5, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
    success = sendto(socket,
                     tx_msg.data(),
                     tx_msg.size(),
                     NO_FLAG,
                     reinterpret_cast<const struct sockaddr*>(&addr_info),
                     static_cast<socklen_t>(sizeof(addr_info)));
    if (success == -1)
    {
        int retry_count = 1;
        while ((!m_stopped.load(std::memory_order_acquire)) && (success == -1))
        {
            if (retry_count > MAX_RETRY_COUNT)
            {
                break;
            }
            if ((errno == EWOULDBLOCK) || (errno == EAGAIN) || (errno == EIO))
            {
                ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
                auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
                if (ret_error)
                {
                    LOG_WARN("could not send message using TCP :" << ret_error
                                                                  << ", retrying transmission { fd:" << socket
                                                                  << "dst_addr:" << addr << "dst_port:" << port << "}")
                }
                else
                {
                    LOG_WARN("could not send message using TCP :"
                             << "retrying transmission { fd:" << socket << "dst_addr:" << addr << "dst_port:" << port
                             << "}")
                }

                /* RULECHECKER_comment(5, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
                success = sendto(socket,
                                 tx_msg.data(),
                                 tx_msg.size(),
                                 NO_FLAG,
                                 reinterpret_cast<const struct sockaddr*>(&addr_info),
                                 static_cast<socklen_t>(sizeof(addr_info)));
                retry_count++;
            }
            else
            {
                ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
                auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
                if (ret_error)
                {
                    LOG_ERROR("could not send message using TCP :" << ret_error << "{ fd:" << socket
                                                                   << "dst_addr:" << addr << "dst_port:" << port << "}")
                }
                else
                {
                    LOG_ERROR("could not send message using TCP :"
                              << "{ fd:" << socket << "dst_addr:" << addr << "dst_port:" << port << "}")
                }
                break;
            }
        }
    }
    if (success != -1)
    {
        LOG_DEBUG("sent message using TCP { fd:" << socket << "dst_addr:" << addr << "dst_port:" << port
                                                 << "length:" << success << "}")
        return_value = true;
    }
    LOG_TRACE("END")
    return return_value;
}

/**
 * \brief Function used for receiving TCP message
 * \param[in] socket Socket used for communication
 * \param[out] ip_endpoint Remote endpoints
 * \return Received message
 */
void tcp_communicator::receive_message(ara::core::Vector<uint8_t>& p_vector,
                                       int socket,
                                       ip_endpoint_t& ip_endpoint) const
{
    LOG_TRACE("START")
    if (!m_stopped.load(std::memory_order_acquire))
    {
        ssize_t success = -1;
        struct sockaddr_in addr_info;
        static_cast<void>(memset(&addr_info, EMPTY, sizeof(addr_info)));
        p_vector.resize(MAX_BUFFER_LEN);
        socklen_t length = static_cast<socklen_t>(sizeof(addr_info));
        success          = recv(socket, p_vector.data(), MAX_BUFFER_LEN, NO_FLAG);
        ara::core::Array<char, INET_ADDRSTRLEN> buf_addr;
        if (success == -1)
        {
            int retry_count = 1;
            while ((!m_stopped.load(std::memory_order_acquire)) && (success == -1))
            {
                if (retry_count > MAX_RETRY_COUNT)
                {
                    break;
                }
                if ((errno == EWOULDBLOCK) || (errno == EAGAIN) || (errno == EIO))
                {
                    ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
                    auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
                    if (ret_error)
                    {
                        LOG_WARN("could not receive message using TCP :" << ret_error << ", retrying transmission { fd:"
                                                                         << socket << "}")
                    }
                    else
                    {
                        LOG_WARN("could not receive message using TCP :"
                                 << "retrying transmission { fd:" << socket << "}")
                    }
                    success = recv(socket, p_vector.data(), MAX_BUFFER_LEN, NO_FLAG);
                    retry_count++;
                }
                else
                {
                    ara::core::Array<char, ERROR_MSG_SIZE> error_msg;
                    auto ret_error = strerror_r(errno, error_msg.data(), error_msg.size());
                    if (ret_error)
                    {
                        LOG_ERROR("could not receive message using TCP :" << ret_error << "{ fd:" << socket << "}")
                    }
                    else
                    {
                        LOG_ERROR("could not receive message using TCP :"
                                  << "{ fd:" << socket << "}")
                    }
                    break;
                }
            }
        }
        if (success != -1)
        {
            /* RULECHECKER_comment(1, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
            static_cast<void>(getpeername(socket, reinterpret_cast<struct sockaddr*>(&addr_info), &length));
            ip_endpoint.first = inet_ntop(AF_INET,
                                          &addr_info.sin_addr,
                                          buf_addr.data(),
                                          static_cast<socklen_t>(buf_addr.size()));
            /* RULECHECKER_comment(3, 1, check_underlying_signedness_conversion, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
            /* RULECHECKER_comment(2, 1, check_bitop_recast, "Since Astree's analysis uses gcc4.2, and it calls bit operation process instead of built in api.", true) */
            /* RULECHECKER_comment(1, 1, check_bitop_type, "External library is bit operations with signed constant.", true) */
            ip_endpoint.second = ntohs(addr_info.sin_port);
            try
            {
                p_vector.resize(static_cast<size_t>(success));
            }
            catch (std::exception& e)
            {
                LOG_ERROR("exception occurred :" << e.what())
            }
            LOG_DEBUG("received message using TCP { fd:" << socket << "addr:" << ip_endpoint.first << "port:"
                                                         << ip_endpoint.second << "length:" << success << "}")
        }
        else
        {
            p_vector.clear();
        }
    }
    LOG_TRACE("END")
}

} // namespace someip
} // namespace com
} // namespace ara
