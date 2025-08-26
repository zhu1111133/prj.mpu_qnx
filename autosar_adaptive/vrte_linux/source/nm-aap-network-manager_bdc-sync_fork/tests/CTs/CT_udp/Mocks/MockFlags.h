#ifndef MOCKFLAGS_H_INCLUDED
#define MOCKFLAGS_H_INCLUDED
#include <chrono>
#include <thread>
#include "NmMessage.h"

namespace nm
{
extern std::atomic<bool> s_killSwitch;
extern uint32_t Called_socket_socket;       // Number of times called
extern uint32_t Called_socket_setsockopt;   // Number of times called
extern uint32_t Called_socket_bind;         // Number of times called
extern uint32_t Called_socket_shutdown;     // Number of times called
extern uint32_t Called_socket_recvfrom;     // Number of times called
extern uint32_t Called_socket_sendto;       // Number of times called

void clearConfig(CNmChannelConfig& f_config){
    f_config.m_nmLocalAddress = "";
    f_config.m_nmRemoteAddress = "";
    f_config.m_nmRemotePort = 0;
    f_config.m_nmMsgCycleTime = 0.0;
    f_config.m_nmMsgCycleOffset = 0.0;
    f_config.m_nmImmediateNmCycleTime = 0.0;
    f_config.m_nmImmediateNmTransmissions = 0;
    f_config.m_nmNetworkTimeout = 0.0;
    f_config.m_nmRepeatMessageTime = 0.0;
    f_config.m_nmWaitBusSleepTime = 0.0;
    f_config.m_nmUserDataLength = 0;
    f_config.m_nmUserDataOffset = 0;
    f_config.m_nmNidPosition = 0;
    f_config.m_nmCbvPosition = 0;
    f_config.m_nmNodeId = 0;
    f_config.m_allNmMessagesKeepAwake = false;
    f_config.m_nmPnHandleMultipleNetworkRequests = false;
    f_config.m_nmPncParticipation = false;
    f_config.m_pncVectorLength = 0;
    f_config.m_pncVectorOffset = 0;
    f_config.m_pncIdentifiers.clear();
    f_config.m_hasNmNodeId = false;
}
void clearMocks()
{
    Called_socket_socket = 0;
    Called_socket_setsockopt = 0;
    Called_socket_bind = 0;
    Called_socket_shutdown = 0;
    Called_socket_recvfrom = 0;
    Called_socket_sendto = 0;
}

} // namespace nm
#endif // MOCKFLAGS_H_INCLUDED
