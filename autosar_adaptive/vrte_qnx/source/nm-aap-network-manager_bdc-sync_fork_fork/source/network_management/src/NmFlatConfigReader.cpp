//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2023 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <NmFlatConfigReader.h>
#include <config_reader.h>
#include <flatcfg/flatcfg.h>

namespace nm
{
CNmFlatConfigReader::CNmFlatConfigReader(CMachineDesignConfig& f_machineDesign,
                                         ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                                         ara::core::Vector<CUdpNmClusterConfig>& f_udpNmCluster,
                                         CSystemConfig& f_system,
                                         ara::core::Vector<CPncMappingConfig>& f_pncMapping)
    : m_machineDesignObject(f_machineDesign),
      m_nmInstantiationObject(f_nmInstantiation),
      m_udpNmClusterObject(f_udpNmCluster),
      m_systemObject(f_system),
      m_pncMappingObject(f_pncMapping),
      m_configValidator()
{
}

bool CNmFlatConfigReader::collectNmConfig(const NMFlatBuffer::NMEcuCfg* f_nmFb)
{
    if (isNullPtrFatal(f_nmFb, CFG_ROOT))
    {
        return false;
    }
    // collect configs
    if (!collectMachineDesign(f_nmFb))
    {
        return false;
    }
    if (!collectNmInstantiation(f_nmFb))
    {
        return false;
    }
    if (!collectUdpNmCluster(f_nmFb))
    {
        return false;
    }
    if (!collectSystem(f_nmFb))
    {
        return false;
    }

    // Check parsed data
    auto isValid = m_configValidator.checkValidation(m_machineDesignObject,
                                                     m_nmInstantiationObject,
                                                     m_udpNmClusterObject,
                                                     m_systemObject,
                                                     m_pncMappingObject);
    return isValid;
}

bool CNmFlatConfigReader::collectMachineDesign(const NMFlatBuffer::NMEcuCfg* f_nmFb)
{
    if (isNullPtrFatal(f_nmFb->MachineDesign(), CFG_MACHINE_DESIGN))
    {
        return false;
    }
    for (auto design : *f_nmFb->MachineDesign())
    {
        setValue(CFG_PNC_PREPARE_SLEEP_TIMER,
                 m_machineDesignObject.m_pncPrepareSleepTimer,
                 design->pncPrepareSleepTimer(),
                 design->pncPrepareSleepTimer_default());
        setValue(CFG_PN_RESET_TIMER,
                 m_machineDesignObject.m_pnResetTimer,
                 design->pnResetTimer(),
                 design->pnResetTimer_default());
    }

    return true;
}

bool CNmFlatConfigReader::collectNmInstantiation(const NMFlatBuffer::NMEcuCfg* f_nmFb)
{
    if (isNullPtrFatal(f_nmFb->NmInstantiation(), CFG_INSTANTIATION))
    {
        return false;
    }
    for (auto nmIns : *f_nmFb->NmInstantiation())
    {
        if (nmIns->networkHandle() == nullptr)
        {
            continue;
        }
        m_nmInstantiationObject.emplace_back();
        for (auto nwHandle : *nmIns->networkHandle())
        {
            if (!setValue(CFG_SERVICE_INSTANCE_ID,
                          m_nmInstantiationObject.back().m_serviceInstanceId,
                          nwHandle->instanceId()))
            {
                return false;
            }
            if (nwHandle->partialNetwork() != nullptr)
            {
                for (auto pn : *nwHandle->partialNetwork())
                {
                    if ((pn->ident() != nullptr) && (pn->ident()->c_str() != nullptr))
                    {
                        if (checkValidation(CFG_PARTIAL_NETWORK_IDENT, ara::core::String(pn->ident()->c_str())))
                        {
                            m_nmInstantiationObject.back().m_partialNetworkList.emplace_back(
                                CPartialNetworkConfig{ara::core::String(pn->ident()->c_str())});
                        }
                        else
                        {
                            return false;
                        }
                    }
                }
            }
            if (nwHandle->vlan() != nullptr)
            {
                for (auto v : *nwHandle->vlan())
                {
                    if ((v->ipv4Address() != nullptr) && (v->ipv4Address()->c_str() != nullptr))
                    {
                        if (checkValidation(CFG_VLAN_IPV4_ADDRESS, ara::core::String(v->ipv4Address()->c_str())))
                        {
                            m_nmInstantiationObject.back().m_vlanList.emplace_back(
                                CVlanConfig{ara::core::String(v->ipv4Address()->c_str())});
                        }
                        else
                        {
                            return false;
                        }
                    }
                }
            }
        }
    }
    return true;
}

bool CNmFlatConfigReader::collectUdpNmCluster(const NMFlatBuffer::NMEcuCfg* f_nmFb)
{
    if (isNullPtrFatal(f_nmFb->UdpNmCluster(), CFG_UDP_NM_CLUSTER))
    {
        return false;
    }
    for (auto nmCluster : *f_nmFb->UdpNmCluster())
    {
        m_udpNmClusterObject.emplace_back();

        setValue(CFG_NM_PNC_PARTICIPATION,
                 m_udpNmClusterObject.back().m_nmPncParticipation,
                 nmCluster->nmPncParticipation(),
                 nmCluster->nmPncParticipation_default());

        if (!isNullPtrFatal(nmCluster->ipv4MulticastIpAddress(), CFG_MULTICAST_ADDRESS)
            && (nmCluster->ipv4MulticastIpAddress()->c_str() != nullptr))
        {
            if (!setValue(CFG_MULTICAST_ADDRESS,
                          m_udpNmClusterObject.back().m_networkConfigurarionList.m_ipv4MulticastIpAddress,
                          ara::core::String(nmCluster->ipv4MulticastIpAddress()->c_str())))
            {
                return false;
            }
        }
        else
        {
            return false;
        }

        if (!setValue(CFG_MULTICAST_PORT,
                      m_udpNmClusterObject.back().m_networkConfigurarionList.m_udpPort,
                      nmCluster->udpPort()))
        {
            return false;
        }

        setValue(CFG_CBV_POSITION,
                 m_udpNmClusterObject.back().m_nmCbvPosition,
                 nmCluster->nmCbvPosition(),
                 nmCluster->nmCbvPosition_default());
        setValue(CFG_IMMEDIATE_NM_CYCLE_TIME,
                 m_udpNmClusterObject.back().m_nmImmediateNmCycleTime,
                 nmCluster->nmImmediateNmCycleTime(),
                 nmCluster->nmImmediateNmCycleTime_default());
        setValue(CFG_IMMEDIATE_NM_TRANSMISSIONS,
                 m_udpNmClusterObject.back().m_nmImmediateNmTransmissions,
                 nmCluster->nmImmediateNmTransmissions(),
                 nmCluster->nmImmediateNmTransmissions_default());
        setValue(CFG_MSG_CYCLE_TIME,
                 m_udpNmClusterObject.back().m_nmMsgCycleTime,
                 nmCluster->nmMsgCycleTime(),
                 nmCluster->nmMsgCycleTime_default());
        setValue(CFG_NW_TIMEOUT,
                 m_udpNmClusterObject.back().m_nmNetworkTimeout,
                 nmCluster->nmNetworkTimeout(),
                 nmCluster->nmNetworkTimeout_default());
        setValue(CFG_NID_POSITION,
                 m_udpNmClusterObject.back().m_nmNidPosition,
                 nmCluster->nmNidPosition(),
                 nmCluster->nmNidPosition_default());
        setValue(CFG_REPEAT_MSG_TIME,
                 m_udpNmClusterObject.back().m_nmRepeatMessageTime,
                 nmCluster->nmRepeatMessageTime(),
                 nmCluster->nmRepeatMessageTime_default());
        setValue(CFG_USER_DATA_LENGTH,
                 m_udpNmClusterObject.back().m_nmUserDataLength,
                 nmCluster->nmUserDataLength(),
                 nmCluster->nmUserDataLength_default());
        setValue(CFG_USER_DATA_OFFSET,
                 m_udpNmClusterObject.back().m_nmUserDataOffset,
                 nmCluster->nmUserDataOffset(),
                 nmCluster->nmUserDataOffset_default());
        setValue(CFG_WAIT_BUS_SLEEP_TIME,
                 m_udpNmClusterObject.back().m_nmWaitBusSleepTime,
                 nmCluster->nmWaitBusSleepTime(),
                 nmCluster->nmWaitBusSleepTime_default());

        if (isNullPtrFatal(nmCluster->udpNmNode(), CFG_UDP_NM_NODE))
        {
            return false;
        }
        for (auto nmNode : *nmCluster->udpNmNode())
        {
            m_udpNmClusterObject.back().m_udpNmNodeList.emplace_back();

            if (!setValue(CFG_NODE_ID,
                          m_udpNmClusterObject.back().m_udpNmNodeList.back().m_nmNodeId,
                          nmNode->nmNodeId()))
            {
                return false;
            }

            setValue(CFG_ALL_NM_MESSAGES_KEEP_AWAKE,
                     m_udpNmClusterObject.back().m_udpNmNodeList.back().m_allNmMessagesKeepAwake,
                     nmNode->allNmMessagesKeepAwake(),
                     nmNode->allNmMessagesKeepAwake_default());

            if (!isNullPtrFatal(nmNode->ipv4Address(), CFG_CONNECTOR_IPV4_ADDRESS)
                && (nmNode->ipv4Address()->c_str() != nullptr))
            {
                if (!setValue(CFG_CONNECTOR_IPV4_ADDRESS,
                              m_udpNmClusterObject.back().m_udpNmNodeList.back().m_ipv4Address,
                              ara::core::String(nmNode->ipv4Address()->c_str())))
                {
                    return false;
                }
            }
            else
            {
                return false;
            }

            setValue(CFG_CYCLE_OFFSET,
                     m_udpNmClusterObject.back().m_udpNmNodeList.back().m_nmMsgCycleOffset,
                     nmNode->nmMsgCycleOffset(),
                     nmNode->nmMsgCycleOffset_default());
            setValue(CFG_PN_HANDLE_MULTIPLE_NETWORK_REQUESTS,
                     m_udpNmClusterObject.back().m_udpNmNodeList.back().m_nmPnHandleMultipleNetworkRequests,
                     nmNode->nmPnHandleMultipleNetworkRequests(),
                     nmNode->nmPnHandleMultipleNetworkRequests_default());
        }
    }
    return true;
}

bool CNmFlatConfigReader::collectSystem(const NMFlatBuffer::NMEcuCfg* f_nmFb)
{
    if (f_nmFb->System() == nullptr)
    {
        nm::s_logManager.getLogger()->LogWarn() << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load \' "
                                                << CFG_SYSTEM << " \' : parameter is not defined";
        return true;
    }
    for (auto system : *f_nmFb->System())
    {
        setValue(CFG_PNC_VECTOR_LENGTH,
                 m_systemObject.m_pncVectorLength,
                 system->pncVectorLength(),
                 system->pncVectorLength_default());
        setValue(CFG_PNC_VECTOR_OFFSET,
                 m_systemObject.m_pncVectorOffset,
                 system->pncVectorOffset(),
                 system->pncVectorOffset_default());

        if (system->pncMapping() == nullptr)
        {
            continue;
        }
        for (auto pncMap : *system->pncMapping())
        {
            m_pncMappingObject.emplace_back();
            if (!isNullPtrFatal(pncMap->ident(), CFG_PNC_MAPPING_IDENT) && (pncMap->ident()->c_str() != nullptr))
            {
                if (!setValue(CFG_PNC_MAPPING_IDENT,
                              m_pncMappingObject.back().m_ident,
                              ara::core::String(pncMap->ident()->c_str())))
                {
                    return false;
                }
            }
            else
            {
                return false;
            }

            if (!setValue(CFG_PNC_IDENTIFIER, m_pncMappingObject.back().m_pncIdentifier, pncMap->pncIdentifier()))
            {
                return false;
            }

            if (pncMap->physicalChannel() == nullptr)
            {
                continue;
            }
            for (auto pc : *pncMap->physicalChannel())
            {
                if (pc->networkEndpoint() == nullptr)
                {
                    continue;
                }
                m_pncMappingObject.back().m_physicalChannelList.emplace_back();
                for (auto ep : *pc->networkEndpoint())
                {
                    m_pncMappingObject.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
                    if (!isNullPtrFatal(ep->ipv4Address(), CFG_PNC_MAPPING_IPV4_ADDRESS)
                        && (ep->ipv4Address()->c_str() != nullptr))
                    {
                        if (!setValue(CFG_PNC_MAPPING_IPV4_ADDRESS,
                                      m_pncMappingObject.back()
                                          .m_physicalChannelList.back()
                                          .m_networkEndpointList.back()
                                          .m_ipv4Address,
                                      ara::core::String(ep->ipv4Address()->c_str())))
                        {
                            return false;
                        }
                    }
                    else
                    {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

template<typename T>
void CNmFlatConfigReader::setValue(const ara::core::String& f_path, T& f_dst, const T f_value, const T f_defaultValue)
{
    if (m_configValidator.checkValidation(f_path, f_value))
    {
        f_dst = f_value;
    }
    else
    {
        f_dst = f_defaultValue;
        nm::s_logManager.getLogger()->LogWarn() << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '"
                                                << f_path << "' : value is invalid. (" << f_value << ")"
                                                << ", default value is set";
    }
}

template<typename T>
bool CNmFlatConfigReader::setValue(const ara::core::String& f_path, T& f_dst, const T f_value)
{
    bool isValid = m_configValidator.checkValidation(f_path, f_value);
    if (isValid)
    {
        f_dst = f_value;
    }
    else
    {
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '"
                                                 << f_path << "' : value is invalid. ( " << f_value << " )";
    }
    return isValid;
}

template<typename T>
bool CNmFlatConfigReader::checkValidation(const ara::core::String& f_path, const T f_target)
{
    bool isValid = m_configValidator.checkValidation(f_path, f_target);
    if (!isValid)
    {
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '"
                                                 << f_path << "' : value is invalid. ( " << f_target << " )";
    }
    return isValid;
}

template<typename T>
bool CNmFlatConfigReader::isNullPtrFatal(const T* f_target, const char* f_path)
{
    if (f_target == nullptr)
    {
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '"
                                                 << f_path << "' : parameter is not defined";
        return true;
    }
    else
    {
        return false;
    }
}

} // namespace nm
