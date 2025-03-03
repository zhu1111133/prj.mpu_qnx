#ifndef NMCONFIG_H_INCLUDED
#define NMCONFIG_H_INCLUDED

#include "NmChannelConfig.h"
#include <NmNetworkHandleConfig.h>
#include "NmPartialStateMachineConfig.h"
#include "NmMessage.h"
#include <ara/core/map.h>
#include <ara/core/vector.h>
#include <memory>

#define MESSAGE_SIZE 10 // size to be reserved for NmMessage vector

namespace nm
{
using NmChannelConfigs        = ara::core::Vector<std::shared_ptr<CNmChannelConfig>>;
using NmPnStateMachineConfigs = ara::core::Vector<std::shared_ptr<CNmPartialStateMachineConfig>>;
using NmNetworkHandleConfigs  = ara::core::Vector<std::shared_ptr<CNmNetworkHandleConfig>>;

/// @brief: Sets up the NmChannelsConfig and creates UDP client and UDP server threads for each channel.
class CNmConfig
{
public:
    CNmConfig()
    {
    }
    ~CNmConfig()
    {
    }

    NmChannelConfigs m_nmChannelConfigs;
    NmPnStateMachineConfigs m_nmPnStateMachineConfigs;
    NmNetworkHandleConfigs m_nmNetworkHandleConfigs;
    ara::core::Map<ara::core::String, std::shared_ptr<CNmMessage>> m_messages;
};
} // namespace nm

#endif // NMCONFIG_H