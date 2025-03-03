#ifndef NMPARTIALSTATEMACHINECONFIG_H_INCLUDED
#define NMPARTIALSTATEMACHINECONFIG_H_INCLUDED

#include <stdint.h>
#include <ara/core/string.h>

namespace nm
{
struct CNmPartialStateMachineConfig
{
    struct ReferenceChannelInfo
    {
        ara::core::String m_physicalChannelIP;
        bool m_hasNmNodeId;
        int32_t m_nmNodeId;
    };
    ara::core::String m_ident;
    uint32_t m_pncIdentifier;
    ara::core::Vector<ReferenceChannelInfo> m_referenceChannelInfoList;

    double m_pncPrepareSleepTimer;
    double m_pnResetTimer;
};
} // namespace nm

#endif // NMCHANNELCONFIG_H_INCLUDED
