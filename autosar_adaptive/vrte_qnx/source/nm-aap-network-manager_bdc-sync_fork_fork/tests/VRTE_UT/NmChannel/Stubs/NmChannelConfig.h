#ifndef NMCHANNELCONFIG_H_INCLUDED
#define NMCHANNELCONFIG_H_INCLUDED

#include <stdint.h>

namespace nm
{
/// @brief: Settings for Physical Network channel
struct CNmChannelConfig
{
    double m_nmMsgCycleTime;
    double m_nmNetworkTimeout;
    double m_nmRepeatMessageTime;
    double m_nmWaitBusSleepTime;
    int32_t m_nmNodeId;
    bool m_hasNmNodeId;
};
} // namespace nm

#endif // NMCHANNELCONFIG_H_INCLUDED
