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
        // Create config with the following settings.
        /*
        networkHandle1 (instanceId:1) -> Channel1 (192.168.1.11)
        networkHandle2 (instanceId:2) -> Channel2 (192.168.1.12)
        networkHandle3 (instanceId:3) -> Channel3 (192.168.1.13)
        networkHandle4 (instanceId:4) -> PN1 --> Channel1
                                            --> Channel2
        networkHandle5 (instanceId:5) -> PN2 --> Channel3
        */
        // channel1
        m_nmChannelConfigs.emplace_back(
            std::make_shared<CNmChannelConfig>(CNmChannelConfig{
                "192.168.1.11", { 1U },{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{}
            })
        );
        // channel2
        m_nmChannelConfigs.emplace_back(
            std::make_shared<CNmChannelConfig>(CNmChannelConfig{
                "192.168.1.12", { 1U },{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{}
            })
        );
        // channel3
        m_nmChannelConfigs.emplace_back(
            std::make_shared<CNmChannelConfig>(CNmChannelConfig{
                "192.168.1.13", { 2U },{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{}
            })
        );
        // PN1
        m_nmPnStateMachineConfigs.emplace_back(
            std::make_shared<CNmPartialStateMachineConfig>(CNmPartialStateMachineConfig{
                "PN1", 1U, { {"192.168.1.11", true, 1U}, {"192.168.1.12", true, 2U} }, {}, {}
            })
        );
        // PN2
        m_nmPnStateMachineConfigs.emplace_back(
            std::make_shared<CNmPartialStateMachineConfig>(CNmPartialStateMachineConfig{
                "PN2", 2U, { {"192.168.1.13", true, 3U} }, {}, {}
            })
        );
        // instance1 (networkHandle1)
        m_nmNetworkHandleConfigs.emplace_back(
            std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{ 1U, {}, { {"192.168.1.11"} } })
        );
        // instance2 (networkHandle2)
        m_nmNetworkHandleConfigs.emplace_back(
            std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{ 2U, {}, { {"192.168.1.12"} } })
        );
        // instance3 (networkHandle3)
        m_nmNetworkHandleConfigs.emplace_back(
            std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{ 3U, {}, { {"192.168.1.13"} } })
        );
        // instance4 (networkHandle4)
        m_nmNetworkHandleConfigs.emplace_back(
            std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{ 4U, { {"PN1"} }, {} })
        );
        // instance5 (networkHandle5)
        m_nmNetworkHandleConfigs.emplace_back(
            std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{ 5U, { {"PN2"} }, {} })
        );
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