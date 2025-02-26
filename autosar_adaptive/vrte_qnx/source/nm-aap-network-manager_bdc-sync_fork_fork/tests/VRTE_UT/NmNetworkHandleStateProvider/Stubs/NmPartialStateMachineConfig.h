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
        bool m_hasNmNodeId;
        int32_t m_nmNodeId;
    };
    ara::core::Vector<ReferenceChannelInfo> m_referenceChannelInfoList;
};
} // namespace nm

#endif // NMCHANNELCONFIG_H_INCLUDED
