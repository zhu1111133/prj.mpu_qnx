//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <UdpInterface.h>

namespace nm
{
CUdpInterface::CUdpInterface(const CNmChannelConfig& f_config) : m_socketStatus(0)
{
    m_socketId = socket(AF_INET, SOCK_DGRAM, 0);
    if (m_socketId < 0)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "UdpInterface : could not create socket for Network management instance { nmNodeId:"
            << f_config.m_nmNodeId << ", errno:" << strerror(errno) << "}";
    }
    else
    {
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "UdpInterface : successfully created  socket for Network management instance { nmNodeId:"
            << f_config.m_nmNodeId << ", socket:" << m_socketId << "}";
    }
}

CUdpInterface::~CUdpInterface()
{
    if (m_socketId >= 0)
    {
        auto ret = close(m_socketId);
        if (ret < 0)
        {
            nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "close of socket id"
                                                     << m_socketId << "failed { errno:" << strerror(errno) << "}";
        }
    }
}
} // namespace nm
