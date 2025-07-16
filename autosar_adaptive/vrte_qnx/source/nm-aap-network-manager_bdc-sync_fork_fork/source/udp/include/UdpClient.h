//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef UDPCLIENT_H_INCLUDED
#define UDPCLIENT_H_INCLUDED

#include <LogManager.h>
#include <NmMessage.h>
#include <UdpInterface.h>
#include <ara/core/string.h>
#include <condition_variable>
#include <mutex>
#include <thread>

#define CHECK_SENDING_MSG_FLAG_PERIOD 20

namespace nm
{
/// @brief: UDP Multicast sender
class CUdpClient : public CUdpInterface
{
public:
    CUdpClient(const CNmChannelConfig& f_config, CNmMessage& f_message);
    ~CUdpClient() override;
    // rule of five
    CUdpClient()                             = delete;
    CUdpClient(const CUdpClient&)            = delete;
    CUdpClient(CUdpClient&&)                 = delete;
    CUdpClient& operator=(const CUdpClient&) = delete;
    CUdpClient& operator=(CUdpClient&&)      = delete;

    /// Initialize CUdpClient.
    /// @param f_nmConfig configuration of NM
    /// @return Initialization result
    bool initialize(const CNmChannelConfig& f_config);

    /// Start a thread used for sending the NM messages.
    /// startSendingThread() and stopSendingThread() must execute in the same thread.
    void startSendingThread();

    /// Stop a thread used for sending the NM messages.
    /// startSendingThread() and stopSendingThread() must execute in the same thread.
    void stopSendingThread();

    /// Handler for receiving requests to sending NM messages.
    void onSendRequestReceived();

private:
    /// Thread used for sending the NM messages.
    void sendingThread();

    CNmMessage& m_nmMessage;
    ara::core::String m_nmRemoteAddress;
    uint16_t m_nmRemotePort;
    uint32_t m_sendRequestCounts;
    bool m_isRunning;
    std::thread m_sendingThread;
    std::mutex m_requestMutex;
    std::condition_variable m_requestConditionVar;
};
} // namespace nm

#endif
