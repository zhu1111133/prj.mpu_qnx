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

#include "ara/log/sync.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
tcp_communicator::tcp_communicator() : m_stopped(false)
{
}

tcp_communicator::~tcp_communicator()
{
}

void tcp_communicator::stop()
{
    LOG_TRACE("START")
    m_stopped.store(true, std::memory_order_release);
    LOG_TRACE("STOP")
}

bool tcp_communicator::send_message(ara::core::Vector<uint8_t>&& tx_msg,
                                    const ara::core::String& addr,
                                    port_t port,
                                    int socket) const
{
    LOG_TRACE("START")
    ssize_t success   = -1;
    bool return_value = false;
    success           = send(socket, tx_msg.data(), tx_msg.size(), NO_FLAG);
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
                STRERROR_R_COMPILER(
                    LOG_WARN,
                    "could not send message using TCP :" << error_msg.data() << ", retrying transmission { fd:"
                                                         << socket << "dst_addr:" << addr << "dst_port:" << port << "}",
                    "could not send message using TCP :" << ret_error << ", retrying transmission { fd:" << socket
                                                         << "dst_addr:" << addr << "dst_port:" << port << "}",
                    "This is an unreachable case. The only cases of error could be the following and none of them"
                        << "are valid: if the value of errno isn't a valid error number (it does not apply because it's"
                        << "verified above that errno is EWOULDBLOCK || EAGAIN || EIO) and other case is if the buffer"
                        << "is too small to hold the generated message string (also not applicable")
                success = send(socket, tx_msg.data(), tx_msg.size(), NO_FLAG);
                retry_count++;
            }
            else
            {
                STRERROR_R_COMPILER(LOG_ERROR,
                                    "could not send message using TCP :" << error_msg.data() << "{ fd:" << socket
                                                                         << "dst_addr:" << addr << "dst_port:" << port
                                                                         << "}",
                                    "could not send message using TCP :" << ret_error << "{ fd:" << socket
                                                                         << "dst_addr:" << addr << "dst_port:" << port
                                                                         << "}",
                                    "could not send message using TCP")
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
                    STRERROR_R_COMPILER(
                        LOG_DEBUG,
                        "could not receive message using TCP :"
                            << error_msg.data() << ", retry reading from the socket { fd:" << socket << "}",
                        "could not receive message using TCP :" << ret_error << ", retry reading from the socket { fd:"
                                                                << socket << "}",
                        "This is an unreachable case. The only cases of error could be the following and none of them"
                            << "are valid: if the value of errno isn't a valid error number (it does not apply because"
                            << "it's verified above that errno is EWOULDBLOCK || EAGAIN || EIO) and other case is if"
                            << "the buffer is too small to hold the generated message string (also not applicable")
                    success = recv(socket, p_vector.data(), MAX_BUFFER_LEN, NO_FLAG);
                    retry_count++;
                }
                else
                {
                    STRERROR_R_COMPILER(LOG_ERROR,
                                        "could not receive message using TCP :" << error_msg.data() << "{ fd:" << socket
                                                                                << "}",
                                        "could not receive message using TCP :" << ret_error << "{ fd:" << socket << "}",
                                        "could not receive message using TCP :"
                                            << "{ fd:" << socket << "}")
                    break;
                }
            }
        }
        if (success != -1)
        {
            /* RULECHECKER_comment(1, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
            static_cast<void>(getpeername(socket, reinterpret_cast<struct sockaddr*>(&addr_info), &length));
            if (auto endpoint = inet_ntop(AF_INET,
                                          &addr_info.sin_addr,
                                          buf_addr.data(),
                                          static_cast<socklen_t>(buf_addr.size())))
            {
                ip_endpoint.first = endpoint;
            }
            else
            {
                LOG_ERROR("inet_ntop returned null")
            }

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
                ara::log::Sync();
                throw;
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
