#ifndef NMCHANNELCONFIG_H_INCLUDED
#define NMCHANNELCONFIG_H_INCLUDED

#include <stdint.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>

namespace nm
{
/// @brief: Settings for Physical Network channel
struct CNmChannelConfig
{
    ara::core::String m_nmLocalAddress;
    ara::core::Vector<uint32_t> m_pncIdentifiers;

    //ara::core::String m_nmLocalAddress;
    ara::core::String m_nmRemoteAddress;
    uint16_t m_nmRemotePort;
    double m_nmMsgCycleTime;
    double m_nmMsgCycleOffset;
    double m_nmImmediateNmCycleTime;
    uint32_t m_nmImmediateNmTransmissions;
    double m_nmNetworkTimeout;
    double m_nmRepeatMessageTime;
    double m_nmWaitBusSleepTime;
    int32_t m_nmUserDataLength;
    uint32_t m_nmUserDataOffset;
    int32_t m_nmNidPosition;
    int32_t m_nmCbvPosition;
    int32_t m_nmNodeId;
    bool m_allNmMessagesKeepAwake;
    bool m_nmPnHandleMultipleNetworkRequests;
    bool m_nmPncParticipation;
    uint32_t m_pncVectorLength;
    uint32_t m_pncVectorOffset;
    //ara::core::Vector<uint32_t> m_pncIdentifiers;
    bool m_hasNmNodeId;

};
} // namespace nm

#endif // NMCHANNELCONFIG_H_INCLUDED
