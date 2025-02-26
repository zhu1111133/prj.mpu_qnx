//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <arpa/inet.h>
#include <cstdint>
#include <cstring>
#include <errno.h>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include "bosch/vrte/saf/ted/rb_ted_global.hpp"
#include "bosch/vrte/saf/ted/rb_ted_tcpip.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ted
{

// *************************************************************************************************
// \brief Constructor.
// *************************************************************************************************
CTcpIp::CTcpIp()
{
    m_socketListen_i = -1;
    m_socketConnect_i = -1;
}

// *************************************************************************************************
// \brief Destructor.
// *************************************************************************************************
CTcpIp::~CTcpIp()
{
}

// *************************************************************************************************
// \brief Check if there is an established connection to a peer.
// \return Connection status (true if connection is established, false otherwise).
// *************************************************************************************************
bool CTcpIp::isConnected(void)
{
    return (-1 != m_socketConnect_i);
}

// *************************************************************************************************
// \brief Initialize TCP/IP communication.
// \param[in] f_port_u16 TCP/IP port number the server is listening on incoming connection requests.
// \return Indicator of successful initialization (true if successful and TCP/IP server is online,
// false otherwise).
// *************************************************************************************************
bool CTcpIp::init(uint16_t f_port_u16)
{
    int result_i;
    bool serverOnline_b = false;

    // Open socket for incoming connections
    m_socketListen_i = socket(AF_INET, SOCK_STREAM, 0);
    if (-1 != m_socketListen_i)
    {
        // Workaround: Allow socket for same port to be used again on next restart,
        // without any delay
        int option = 1;
        setsockopt(m_socketListen_i, SOL_SOCKET, SO_REUSEADDR, (char*)&option,sizeof(option));

        static_cast<void>(std::memset(static_cast<void*>(&m_serverAddress), 0, sizeof(struct sockaddr_in)));
        m_serverAddress.sin_family = AF_INET;
        m_serverAddress.sin_port = htons(f_port_u16);
        m_serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);
        // Bind socket to address
        result_i = bind(m_socketListen_i, (struct sockaddr *)(&m_serverAddress),
            static_cast<socklen_t>(sizeof(m_serverAddress)));
        if (0 == result_i)
        {
            // Listen on socket for incoming connection requests from client(s)
            result_i = listen(m_socketListen_i, 1);
            if (0 != result_i)
            {
                // *** Error while listening for connection
            }
        }
        else
        {
            // *** Error while binding socket
        }
        if (result_i != 0)
        {
            (void)close(m_socketListen_i);
            m_socketListen_i = -1;
        }
        else
        {
            serverOnline_b = true;
        }
    }

    return serverOnline_b;
}

// *************************************************************************************************
// \brief Terminate TCP/IP communication.
// *************************************************************************************************
void CTcpIp::terminate(void)
{
    if (m_socketListen_i != -1)
    {
        // *** Listening socket is in use -> close connection
        if (m_socketConnect_i != -1)
        {
            // *** Connection socket is in use -> close connection

            // Close socket
            (void)close(m_socketConnect_i);
            m_socketConnect_i = -1;
        }

        // *** Listening socket is in use -> close connection

        // Close socket
        (void)close(m_socketListen_i);
        m_socketListen_i = -1;
    }
}

// *************************************************************************************************
// \brief Wait for an incoming connection request at TCP/IP port.
// *************************************************************************************************
void CTcpIp::waitConnection(void)
{
    if ((m_socketListen_i != -1) && (-1 == m_socketConnect_i))
    {
        // *** Listening socket is opened and connection socket is not opened

        length = static_cast<socklen_t>(sizeof(m_clientAddress));
        std::cout << "-- Waiting for incoming connection ..." << std::endl;
        m_socketConnect_i = accept(m_socketListen_i, &m_clientAddress, &length);
        if (-1 == m_socketConnect_i)
        {
            // *** Error while accepting connection
        }
    }
}

// *************************************************************************************************
// \brief Close an established connection to the peer.
// *************************************************************************************************
void CTcpIp::closeConnection(void)
{
    if (m_socketConnect_i != -1)
    {
        (void)close(m_socketConnect_i);
        m_socketConnect_i = -1;
    }
}

// *************************************************************************************************
// \brief Receive data from the peer.
// \param[out] f_data_r Reference to string where the received data is stored.
// \param[out] f_length_ru32 Reference to integer where the length of received data is stored.
// \return Status (RET_CODE_OK = receiving data is successful, RET_CODE_NO_CONNECTION = receiving
// data is rejected because there is no connection to a peer, RET_CODE_COMMUNICATION_FAILED = error
// occured during receive or recv() call interrupted).
// *************************************************************************************************
int CTcpIp::receiveData(std::string &f_data_r, uint32_t &f_length_ru32)
{
    int retCode_i = RET_CODE_OK;
    ssize_t size;
    char dataRecv_ac[1000];

    if (m_socketConnect_i != -1)
    {
        std::cout << "-- Receiving data ..." << std::endl;
        // Receiving data with a blocking operation
        size = recv(m_socketConnect_i, static_cast<void *>(dataRecv_ac), sizeof(dataRecv_ac) - 1, 0);
        if (-1 == size)
        {
            // *** Error occurred during receive

            std::cout << "-- size == -1 (errno=" << errno << ")\n";
            retCode_i = RET_CODE_COMMUNICATION_FAILED;
        }
        else if (0 < size)
        {
            dataRecv_ac[size] = '\0';
            std::cout << "-- Reception done (data=>" << dataRecv_ac << "<, size=" << size << ")" << std::endl;
        }
        else
        {
            std::cout << "-- Reception done (size=0)" << std::endl;
        }
        if (0 < size)
        {
            f_data_r.assign(dataRecv_ac);
            f_length_ru32 = static_cast<uint32_t>(size);
        }
        else
        {
            f_length_ru32 = 0U;
        }
    }
    else
    {
        // *** No connection to a peer

        retCode_i = RET_CODE_NO_CONNECTION;
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief Send data from the peer.
// \param[out] f_retCode_u8 Return code which is included at the front of the send data.
// \param[out] f_data_r Reference to string where the send data is stored.
// \return Status (RET_CODE_OK = sending data is successful, RET_CODE_NO_CONNECTION = sending data
// is rejected because there is no connection to a peer, RET_CODE_COMMUNICATION_FAILED = error
// occured during send inclusive interruption of call sendmsg() call).
// *************************************************************************************************
int CTcpIp::sendData(uint8_t f_retCode_u8, const std::string &f_data_r)
{
    int retCode_i = RET_CODE_OK;
    struct iovec dataBlock_a[2];
    struct msghdr collector;
    size_t count;
    size_t size;
    ssize_t result;

    if (m_socketConnect_i != -1)
    {
        collector = {nullptr, 0, nullptr, 0U, nullptr, 0U, 0};
        dataBlock_a[0].iov_base = (void *)&f_retCode_u8;
        dataBlock_a[0].iov_len = (size_t)1U;
        count = 1U;
        size = f_data_r.length();
        if (size > 0U)
        {
            // *** Two data blocks must be send

            dataBlock_a[1].iov_base = (void *)f_data_r.c_str();
            dataBlock_a[1].iov_len = size;
            count += size;
            collector.msg_iovlen = 2U;
        }
        else
        {
            // *** One data block must be send

            collector.msg_iovlen = 1U;
        }
        collector.msg_iov = &dataBlock_a[0];
        std::cout << "-- Sending data (size=" << count << ") ..." << std::endl;
        do
        {
            result = sendmsg(m_socketConnect_i, &collector, 0);
            if (result > 0)
            {
                // *** Data send successful

                if (count > (size_t)result)
                {
                    // *** There is some more data to be send

                    count -= (size_t)result;
                    dataBlock_a[1].iov_base = (void *)((ssize_t)(dataBlock_a[1].iov_base) + result);
                    dataBlock_a[1].iov_len = count;
                    collector.msg_iov = &dataBlock_a[1];
                    // One data block must be send
                    collector.msg_iovlen = 1U;
                }
                else
                {
                    count = 0U;
                }
            }
            else
            {
                // *** Communication failed or sendmsg() call interrupted

                count = 0U;
                retCode_i = RET_CODE_COMMUNICATION_FAILED;
            }
        } while (count > 0U);
        std::cout << "-- Sending done" << std::endl;
    }
    else
    {
        // *** No connection to a peer

        retCode_i = RET_CODE_NO_CONNECTION;
    }

    return retCode_i;
}

} // End of namespace ted
} // End of namespace saf
} // End of namespace vrte
} // End of namespace bosch
