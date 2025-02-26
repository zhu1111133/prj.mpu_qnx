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
#include <mutex>
#include <thread>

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

    /// Initialize CUdpServer.
    /// @param f_nmConfig configuration of NM
    /// @return Initialization result
    bool initialize(const CNmChannelConfig& f_config);

    /// Start a thread used for receiving the NM messages.
    /// startReceivingThread() and stopReceivingThread() must execute in the same thread.
    void startReceivingThread();

    /// Stop a thread used for receiving the NM messages.
    /// startReceivingThread() and stopReceivingThread() must execute in the same thread.
    void stopReceivingThread();

private:
    /// Thread used for receiving the NM messages.
    void receivingThread();

    CNmMessage& m_nmMessage;
    struct sockaddr_in m_nmRemoteAddress
    {
    };
    ara::core::String m_nmLocalAddress;
    bool m_isRunning;
    std::thread m_receivingThread;
    std::mutex m_requestMutex;
};
} // namespace nm

#endif
