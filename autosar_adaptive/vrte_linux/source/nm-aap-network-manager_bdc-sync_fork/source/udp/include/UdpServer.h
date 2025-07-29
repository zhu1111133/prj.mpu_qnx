//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
///@file UdpServer.h
///@brief Udp Server
//=============================================================================

#ifndef UDPSERVER_H_INCLUDED
#define UDPSERVER_H_INCLUDED

#include <LogManager.h>
#include <NmMessage.h>
#include <UdpInterface.h>

#define RECV_TIMEOUT_SECONDS 1
namespace nm
{
/// @brief: UDP listener
class CUdpServer : public CUdpInterface
{
public:
    CUdpServer(const CNmChannelConfig& f_config, CNmMessage& f_message);
    ~CUdpServer() override;
    // rule of five
    CUdpServer()                             = delete;
    CUdpServer(const CUdpServer&)            = delete;
    CUdpServer(CUdpServer&&)                 = delete;
    CUdpServer& operator=(const CUdpServer&) = delete;
    CUdpServer& operator=(CUdpServer&&)      = delete;

    /// Thread used for receiving the NM messages.
    void receivingThread();

private:
    CNmMessage& m_nmMessage;
    struct sockaddr_in m_localIpAddress
    {
    };
};
} // namespace nm

#endif
