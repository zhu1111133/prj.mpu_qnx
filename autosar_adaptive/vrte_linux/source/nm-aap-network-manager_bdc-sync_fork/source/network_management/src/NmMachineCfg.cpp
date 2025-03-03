//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <NmMachineCfg.h>
#include <algorithm>
#include <config_manager.h>
#include <config_types.h>
#include <memory>

namespace nm
{
void CNmMachineCfg::loadNmConfig(NmChannelConfigs& f_nmChannelConfigs,
                                 NmPnStateMachineConfigs& f_nmPnStateMachineConfigs,
                                 NmNetworkHandleConfigs& f_nmNetworkHandleConfigs)
{
    // Create network handle configuration
    for (const auto& nwHandleConfig : s_configManager.getNmInstantiation())
    {
        f_nmNetworkHandleConfigs.emplace_back(
            std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{nwHandleConfig.m_serviceInstanceId,
                                                                            nwHandleConfig.m_partialNetworkList,
                                                                            nwHandleConfig.m_vlanList}));
    }

    // Create physical network configuration
    CSystemConfig systemConfig = s_configManager.getSystemConfig();
    for (const auto& nmCluster : s_configManager.getUdpNmCluster())
    {
        bool hasNmNodeId = (nmCluster.m_nmNidPosition != CFG_OFF_HEX);
        for (const auto& nmNode : nmCluster.m_udpNmNodeList)
        {
            f_nmChannelConfigs.emplace_back(std::make_shared<CNmChannelConfig>(
                CNmChannelConfig{nmNode.m_ipv4Address,
                                 nmCluster.m_networkConfigurarionList.m_ipv4MulticastIpAddress,
                                 static_cast<uint16_t>(nmCluster.m_networkConfigurarionList.m_udpPort),
                                 nmCluster.m_nmMsgCycleTime,
                                 nmNode.m_nmMsgCycleOffset,
                                 nmCluster.m_nmImmediateNmCycleTime,
                                 nmCluster.m_nmImmediateNmTransmissions,
                                 nmCluster.m_nmNetworkTimeout,
                                 nmCluster.m_nmRepeatMessageTime,
                                 nmCluster.m_nmWaitBusSleepTime,
                                 nmCluster.m_nmUserDataLength,
                                 nmCluster.m_nmUserDataOffset,
                                 nmCluster.m_nmNidPosition,
                                 nmCluster.m_nmCbvPosition,
                                 nmNode.m_nmNodeId,
                                 nmNode.m_allNmMessagesKeepAwake,
                                 nmNode.m_nmPnHandleMultipleNetworkRequests,
                                 nmCluster.m_nmPncParticipation,
                                 systemConfig.m_pncVectorLength,
                                 systemConfig.m_pncVectorOffset,
                                 {}, // m_pncIdentifiers (create as empty data and add values later.)
                                 hasNmNodeId}));
        }
    }

    // Create partial network state machine configuration
    CMachineDesignConfig machineConfig = s_configManager.getMachineDesiginConfig();
    for (const auto& pncMapping : s_configManager.getPncMapping())
    {
        if (!isUsedPnByNetworkHandle(f_nmNetworkHandleConfigs, pncMapping.m_ident))
        {
            // skip unused PN config
            continue;
        }

        CNmPartialStateMachineConfig pnConfig = {
            machineConfig.m_pncPrepareSleepTimer,
            machineConfig.m_pnResetTimer,
            pncMapping.m_ident,
            pncMapping.m_pncIdentifier,
            {} // m_referenceChannelInfoList (create as empty data and add values later.)
        };

        // set m_referenceChannelInfoList (phyisical channel IP list referenced by this PN)
        for (const auto& physicalChannel : pncMapping.m_physicalChannelList)
        {
            for (const auto& endPoint : physicalChannel.m_networkEndpointList)
            {
                // copy only own IP address
                auto channelCfgReferencedByPn = std::find_if(f_nmChannelConfigs.begin(),
                                                             f_nmChannelConfigs.end(),
                                                             [&endPoint](const auto& myChannelConfig) {
                                                                 return myChannelConfig->m_nmLocalAddress
                                                                        == endPoint.m_ipv4Address;
                                                             });
                if (channelCfgReferencedByPn != f_nmChannelConfigs.end())
                {
                    CNmPartialStateMachineConfig::ReferenceChannelInfo
                        channelInfo{endPoint.m_ipv4Address,
                                    (*channelCfgReferencedByPn)->m_hasNmNodeId,
                                    (*channelCfgReferencedByPn)->m_nmNodeId};
                    pnConfig.m_referenceChannelInfoList.push_back(channelInfo);
                    (*channelCfgReferencedByPn)->m_pncIdentifiers.push_back(pncMapping.m_pncIdentifier);

                    if ((*channelCfgReferencedByPn)->m_nmPncParticipation == false)
                    {
                        nm::s_logManager.getLogger()->LogWarn()
                            << CLogPrefix{__func__, __FILE__, __LINE__} << "Channel["
                            << (*channelCfgReferencedByPn)->m_nmLocalAddress << "] is referenced by PN["
                            << pncMapping.m_ident
                            << "], although this Channel does not participate in PN (nmPncParticipation is false)";
                    }
                }
            }
        }

        if (!pnConfig.m_referenceChannelInfoList.empty())
        {
            f_nmPnStateMachineConfigs.emplace_back(std::make_shared<CNmPartialStateMachineConfig>(pnConfig));
        }
        else
        {
            nm::s_logManager.getLogger()->LogWarn()
                << CLogPrefix{__func__, __FILE__, __LINE__}
                << "Detected a PN configuration that is not associated with any physical address. PN["
                << pnConfig.m_ident << "]";
        }
    }

    // Remove unknown IP address and PN in NetworkHandle configuration
    for (auto& handleConfig : f_nmNetworkHandleConfigs)
    {
        removeIf(handleConfig->m_pnIdentList, [&f_nmPnStateMachineConfigs](const auto& f_pnIdentInHandle) {
            return !CNmMachineCfg::isContained(f_nmPnStateMachineConfigs, [&f_pnIdentInHandle](const auto& f_pnConfig) {
                return (f_pnConfig->m_ident == f_pnIdentInHandle.m_ident);
            });
        });
        removeIf(handleConfig->m_vlanIpAdressList, [&f_nmChannelConfigs](const auto& f_vlanIp) {
            return !CNmMachineCfg::isContained(f_nmChannelConfigs, [&f_vlanIp](const auto& f_channelConfig) {
                return (f_channelConfig->m_nmLocalAddress == f_vlanIp.m_ipv4Address);
            });
        });
    }
    removeIf(f_nmNetworkHandleConfigs, [](const auto& handleConfig) {
        return (handleConfig->m_pnIdentList.empty() && handleConfig->m_vlanIpAdressList.empty());
    });

    // Remove channel configs that are not referenced by either NetworkHandle or PN
    removeIf(f_nmChannelConfigs, [&f_nmNetworkHandleConfigs, &f_nmPnStateMachineConfigs](const auto& f_channelConfig) {
        return !CNmMachineCfg::isUsedIPByNetworkHandle(f_nmNetworkHandleConfigs, f_channelConfig->m_nmLocalAddress)
               && !CNmMachineCfg::isUsedIPByPn(f_nmPnStateMachineConfigs, f_channelConfig->m_nmLocalAddress);
    });
}

bool CNmMachineCfg::isUsedIPByNetworkHandle(const NmNetworkHandleConfigs& f_networkHandleConfgs,
                                            const ara::core::String& f_ipAddress)
{
    bool isUsed = false;
    for (const auto& handleConfig : f_networkHandleConfgs)
    {
        if (std::any_of(handleConfig->m_vlanIpAdressList.begin(),
                        handleConfig->m_vlanIpAdressList.end(),
                        [&f_ipAddress](const CVlanConfig& vlanConfig) {
                            return (vlanConfig.m_ipv4Address == f_ipAddress);
                        }))
        {
            isUsed = true;
            break;
        }
    }
    return isUsed;
}

bool CNmMachineCfg::isUsedPnByNetworkHandle(const NmNetworkHandleConfigs& f_networkHandleConfgs,
                                            const ara::core::String& f_ident)
{
    bool isUsed = false;
    for (const auto& handleConfig : f_networkHandleConfgs)
    {
        if (std::any_of(handleConfig->m_pnIdentList.begin(),
                        handleConfig->m_pnIdentList.end(),
                        [&f_ident](const CPartialNetworkConfig& handlePnConfig) {
                            return (handlePnConfig.m_ident == f_ident);
                        }))
        {
            isUsed = true;
            break;
        }
    }
    return isUsed;
}

bool CNmMachineCfg::isUsedIPByPn(const NmPnStateMachineConfigs& f_pnStateMachineConfigs,
                                 const ara::core::String& f_ipAddress)
{
    bool isUsed = false;
    for (const auto& pnConfig : f_pnStateMachineConfigs)
    {
        if (std::any_of(pnConfig->m_referenceChannelInfoList.begin(),
                        pnConfig->m_referenceChannelInfoList.end(),
                        [&f_ipAddress](const auto& f_referenceChannelInfo) {
                            return (f_referenceChannelInfo.m_physicalChannelIP == f_ipAddress);
                        }))
        {
            isUsed = true;
            break;
        }
    }
    return isUsed;
}

} // namespace nm
