//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <NmExclusiveControlObject.h>
#include <UdpClient.h>
#include <chrono>
#include <functional>
#include <limits>
#include <mutex>
#include <thread>

namespace nm
{
CUdpClient::CUdpClient(const CNmChannelConfig& f_config, CNmMessage& f_message)
    : CUdpInterface(f_config),
      m_nmMessage(f_message),
      m_nmRemoteAddress(f_config.m_nmRemoteAddress),
      m_nmRemotePort(f_config.m_nmRemotePort),
      m_sendRequestCounts(0U),
      m_isRunning(false),
      m_sendingThread(),
      m_requestMutex(),
      m_requestConditionVar()
{
}

CUdpClient::~CUdpClient()
{
}

bool CUdpClient::initialize(const CNmChannelConfig& f_config)
{
    if (m_socketId < 0)
    {
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                 << "UdpClient : socket id is invalid value. value:" << m_socketId;
        return false;
    }

    uint32_t enable = 1U;
    m_socketStatus = setsockopt(m_socketId, SOL_SOCKET, SO_REUSEADDR, &enable, static_cast<socklen_t>(sizeof(uint32_t)));
    if (m_socketStatus < 0)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "UdpClient : error occurred while setting SO_REUSEADDR socket option";
        return false;
    }

    struct sockaddr_in clientIpAddress;
    static_cast<void>(memset(&clientIpAddress, 0, sizeof(clientIpAddress)));
    clientIpAddress.sin_family      = static_cast<sa_family_t>(AF_INET);
    clientIpAddress.sin_addr.s_addr = inet_addr(f_config.m_nmLocalAddress.c_str());
    /* RULECHECKER_comment(1, 1, check_c_style_cast, "SDK preprocessor macro is using c style cast.", true) */
    clientIpAddress.sin_port = htons(f_config.m_nmRemotePort);

    /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
    m_socketStatus = bind(m_socketId,
                          reinterpret_cast<struct sockaddr*>(&clientIpAddress),
                          static_cast<socklen_t>(sizeof(clientIpAddress)));

    if (m_socketStatus < 0)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "UdpClient : could not bind socket for Network management instance { nmNodeId:" << f_config.m_nmNodeId
            << ", socket:" << m_socketId << ", src_addr:" << f_config.m_nmLocalAddress
            << ", src_port:" << f_config.m_nmRemotePort << ", errno:" << strerror(errno) << "}, using ephemeral port";
        return false;
    }

    unsigned char ttl = 1U;
    m_socketStatus    = setsockopt(m_socketId, IPPROTO_IP, IP_MULTICAST_TTL, &ttl, static_cast<socklen_t>(sizeof(ttl)));
    if (m_socketStatus < 0)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "UdpClient : error occurred while setting IP_MULTICAST_TTL socket option";
        return false;
    }
    unsigned char loop = 0U;
    m_socketStatus = setsockopt(m_socketId, IPPROTO_IP, IP_MULTICAST_LOOP, &loop, static_cast<socklen_t>(sizeof(loop)));
    if (m_socketStatus < 0)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "UdpClient : error occurred while setting IP_MULTICAST_LOOP socket option";
        return false;
    }
    return true;
}

void CUdpClient::startSendingThread()
{
    std::unique_lock<std::mutex> lk(m_requestMutex);
    if (m_isRunning)
    {
        nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "already started";
        return;
    }
    m_isRunning = true;
    m_nmMessage.registerNmMessageSendRequestHandler([this]() -> void { this->onSendRequestReceived(); });
    m_sendingThread = std::thread([this]() { sendingThread(); });
}

void CUdpClient::stopSendingThread()
{
    {
        std::unique_lock<std::mutex> lk(m_requestMutex);
        if (!m_isRunning)
        {
            nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "already stopped";
            return;
        }
        m_isRunning = false;
        m_requestConditionVar.notify_one();
    }

    if (m_sendingThread.joinable())
    {
        m_sendingThread.join();
    }
    m_nmMessage.unregisterNmMessageSendRequestHandler();
    m_sendRequestCounts = 0U;
}

void CUdpClient::onSendRequestReceived()
{
    std::unique_lock<std::mutex> lk(m_requestMutex);
    if (m_sendRequestCounts < std::numeric_limits<uint32_t>::max())
    {
        m_sendRequestCounts += 1U;
        m_requestConditionVar.notify_one();
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "m_sendRequestCounts : " << m_sendRequestCounts;
    }
    else
    {
        nm::s_logManager.getLogger()->LogWarn()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "the number of send requests has exceeded the limit";
    }
}

void CUdpClient::sendingThread()
{
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "UdpClient : start broadcasting...";

    struct sockaddr_in ipAddress;
    static_cast<void>(memset(&ipAddress, 0, sizeof(struct sockaddr_in)));
    ipAddress.sin_family      = static_cast<sa_family_t>(AF_INET);
    ipAddress.sin_addr.s_addr = inet_addr(m_nmRemoteAddress.c_str());
    /* RULECHECKER_comment(1, 1, check_c_style_cast, "SDK preprocessor macro is using c style cast.", true) */
    ipAddress.sin_port = htons(m_nmRemotePort);

    while (true)
    {
        std::unique_lock<std::mutex> lk(m_requestMutex);
        m_requestConditionVar.wait(lk, [&]() -> bool { return (m_sendRequestCounts > 0U) || !m_isRunning; });
        if (!m_isRunning)
        {
            break;
        }

        m_sendRequestCounts -= 1U;
        // Unlock mutex to allow flag (m_isRunning / m_sendRequestCounts) updates during send processing.
        lk.unlock();
        {
            std::lock_guard<std::mutex> lk(s_sendBufferMutex);
            /* RULECHECKER_comment(5, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
            auto sendBytes = sendto(m_socketId,
                                    m_nmMessage.getBuffer(),
                                    static_cast<size_t>(m_nmMessage.getLength()),
                                    0,
                                    reinterpret_cast<struct sockaddr*>(&ipAddress),
                                    static_cast<socklen_t>(sizeof(struct sockaddr)));
            if (-1 != sendBytes)
            {
                nm::s_logManager.getLogger()->LogDebug()
                    << CLogPrefix{__func__, __FILE__, __LINE__}
                    << "UdpClient : successfully sent NM message { socket:" << m_socketId
                    << ", dst_addr:" << m_nmRemoteAddress << ", dst_port:" << m_nmRemotePort << ", length:" << sendBytes
                    << "}";
                m_nmMessage.onMessageSent();
            }
            else
            {
                nm::s_logManager.getLogger()->LogDebug()
                    << CLogPrefix{__func__, __FILE__, __LINE__}
                    << "UdpClient : fail to send NM message { socket:" << m_socketId
                    << ", dst_addr:" << m_nmRemoteAddress << ", dst_port:" << m_nmRemotePort << ", length:" << sendBytes
                    << "}";
            }
        }
    }
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "UdpClient : finish sendingThread";
}
} // namespace nm
