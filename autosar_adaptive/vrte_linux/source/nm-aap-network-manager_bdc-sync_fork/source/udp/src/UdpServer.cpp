//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <NetworkManagement.h>
#include <UdpServer.h>

namespace nm
{
CUdpServer::CUdpServer(const CNmChannelConfig& f_config, CNmMessage& f_message)
    : CUdpInterface(f_config), m_nmMessage(f_message)
{
    static_cast<void>(memset(&m_localIpAddress, 0, sizeof(m_localIpAddress)));
    m_localIpAddress.sin_family      = static_cast<sa_family_t>(AF_INET);
    m_localIpAddress.sin_addr.s_addr = inet_addr(f_config.m_nmRemoteAddress.c_str());
    /* RULECHECKER_comment(1, 1, check_c_style_cast, "SDK preprocessor macro is using c style cast.", true) */
    m_localIpAddress.sin_port = htons(f_config.m_nmRemotePort);

    /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
    m_socketStatus = bind(m_socketId,
                          reinterpret_cast<struct sockaddr*>(&m_localIpAddress),
                          static_cast<socklen_t>(sizeof(m_localIpAddress)));

    if (m_socketStatus < 0)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "UdpServer : could not bind socket for Network management instance { nmNodeId:" << f_config.m_nmNodeId
            << ", errno:" << strerror(errno) << "}";
    }

    struct ip_mreq mreq;
    mreq.imr_multiaddr.s_addr = inet_addr(f_config.m_nmRemoteAddress.c_str());
    mreq.imr_interface.s_addr = inet_addr(f_config.m_nmLocalAddress.c_str());

    uint32_t enable = 1U;
    uint32_t loop   = 0U;
    m_socketStatus = setsockopt(m_socketId, SOL_SOCKET, SO_REUSEADDR, &enable, static_cast<socklen_t>(sizeof(uint32_t)));
    if (m_socketStatus < 0)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "UdpServer : error occurred while setting SO_REUSEADDR socket option";
    }
    m_socketStatus = setsockopt(m_socketId, IPPROTO_IP, IP_MULTICAST_LOOP, &loop, static_cast<socklen_t>(sizeof(loop)));
    if (m_socketStatus < 0)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "UdpServer : error occurred while setting IP_MULTICAST_LOOP socket option";
    }
    m_socketStatus = setsockopt(m_socketId, IPPROTO_IP, IP_ADD_MEMBERSHIP, &mreq, static_cast<socklen_t>(sizeof(mreq)));
    if (m_socketStatus < 0)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "UdpServer : error occurred while setting IP_ADD_MEMBERSHIP socket option";
    }
    struct timeval timeValue;
    timeValue.tv_sec  = RECV_TIMEOUT_SECONDS;
    timeValue.tv_usec = 0;

    /* RULECHECKER_comment(4, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
    m_socketStatus = setsockopt(m_socketId,
                                SOL_SOCKET,
                                SO_RCVTIMEO,
                                reinterpret_cast<const char*>(&timeValue),
                                static_cast<socklen_t>(sizeof(timeValue)));

    if (m_socketStatus < 0)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "UdpServer : error occurred while setting SO_RCVTIMEO socket option";
    }
}

CUdpServer::~CUdpServer()
{
    static_cast<void>(shutdown(m_socketId, SHUT_RDWR));
}

void CUdpServer::receivingThread()
{
    auto messageLength = m_nmMessage.getLength();
    ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> mesg;
    mesg.fill(0U);
    if (mesg.size() < messageLength)
    {
        messageLength = static_cast<uint32_t>(mesg.size());
    }
    struct sockaddr_in clientIpAddress;
    socklen_t clientIpAddressLength = static_cast<socklen_t>(sizeof(clientIpAddress));
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "UdpServer : start listening...";
    while (!s_killSwitch)
    {
        /* RULECHECKER_comment(5, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
        auto bytes = recvfrom(m_socketId,
                              mesg.data(),
                              static_cast<size_t>(messageLength),
                              0,
                              reinterpret_cast<struct sockaddr*>(&clientIpAddress),
                              &clientIpAddressLength);
        if (bytes > 0)
        {
            /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Need to be converted to the interface type of the socket-related API provided by the OS.", true) */
            ara::core::String address = std::move(
                inet_ntoa((reinterpret_cast<struct sockaddr_in*>(&clientIpAddress))->sin_addr));
            /* RULECHECKER_comment(1, 1, check_c_style_cast, "SDK preprocessor macro is using c style cast.", true) */
            int port = static_cast<int>(std::move(ntohs(clientIpAddress.sin_port)));
            nm::s_logManager.getLogger()->LogDebug()
                << CLogPrefix{__func__, __FILE__, __LINE__}
                << "UdpServer : successfully received NM message { socket:" << m_socketId << ", src_addr:" << address
                << ", src_port:" << port << ", length:" << bytes << "}";
            m_nmMessage.onMessageReceived(mesg, static_cast<uint32_t>(bytes));
            mesg.fill(0U);
        }
        else if ((errno == EWOULDBLOCK) || (errno == EAGAIN))
        {
            nm::s_logManager.getLogger()->LogDebug()
                << CLogPrefix{__func__, __FILE__, __LINE__}
                << "UdpServer : timed out without receiving NM message, retrying ...";
        }
        else
        {
            nm::s_logManager.getLogger()->LogError()
                << CLogPrefix{__func__, __FILE__, __LINE__}
                << "UdpServer : could not receive NM message { errno:" << strerror(errno) << "}";
        }
    }
}
} // namespace nm
