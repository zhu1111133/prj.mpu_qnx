#ifndef MOCKFLAGS_H_INCLUDED
#define MOCKFLAGS_H_INCLUDED
namespace nm
{
std::mutex s_timerUpdateMutex;
uint32_t Called_CNmMessage_requestSendNmMessage{0};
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

void setConfig(CNmChannelConfig& f_config){
    f_config.m_nmMsgCycleTime = 1.0;
    f_config.m_nmNetworkTimeout = 4.0;
    f_config.m_nmRepeatMessageTime = 6.0;
    f_config.m_nmWaitBusSleepTime = 3.0;
}

void clearMocks()
{
    Called_CNmMessage_requestSendNmMessage = 0;
}

} // namespace nm
#endif // MOCKFLAGS_H_INCLUDED
