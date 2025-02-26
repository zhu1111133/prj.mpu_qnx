//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "NmMain.h"

#include "NmSkeletonImp.h"

#include <LogManager.h>
#include <NetworkManagement.h>
#include <NmChannel.h>
#include <NmExclusiveControlObject.h>
#include <NmNetworkHandleStateProvider.h>
#include <NmPnStateMachine.h>
#include <UdpServer.h>
#include <atomic>
#include <chrono>
#include <mutex>
#include <nm_timer.h>
#include <tuple>
#include <utility>

#define MAIN_LOOP_PERIOD 20

namespace nm
{
using NmInstanceTuple = std::tuple<std::shared_ptr<CNmNetworkHandleStateProvider>, std::unique_ptr<CNmSkeletonImp>>;

/* RULECHECKER_comment(1, 5, check_static_object_dynamic_initialization, "object is initialized.", false) */
std::mutex s_serviceInterfaceUpdateMutex{};
std::mutex s_sentCallbackMutex{};
std::mutex s_receivedCallbackMutex{};
std::mutex s_sendBufferMutex{};
std::mutex s_timerUpdateMutex{};

CNmMain::CNmMain() : m_udpClients(), m_udpServers()
{
}

CNmMain::~CNmMain()
{
}

void CNmMain::mainLoop()
{
    nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "Start CNmMain::mainLoop";

    nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "initialize start.";
    s_nmTimer.initialize();

    // create StateMachine
    nm::CNmConfig nmConfiguration;
    auto serviceInstanceIdAndSMMap = createServiceInstanceIdStateMachineMap(nmConfiguration);

    // create SkeletonImp per NetworkHandle
    ara::core::Vector<NmInstanceTuple> instanceList;
    for (const auto& instanceInfo : serviceInstanceIdAndSMMap)
    {
        auto instanceId = std::to_string(instanceInfo.first); // ara::core::to_string() does not support uint16_t type
        auto networkHandleState = std::make_shared<CNmNetworkHandleStateProvider>(instanceInfo.second);
        instanceList.emplace_back(networkHandleState,
                                  std::make_unique<nm::CNmSkeletonImp>(ara::com::InstanceIdentifier(instanceId),
                                                                       networkHandleState));
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "create skeleton instance. InstaceId:" << instanceInfo.first;
    }

    bool isSuccessInit = true;
    for (const auto& instanceTuple : instanceList)
    {
        std::get<0>(instanceTuple)->initialize();
        if (ENmResultInit::ok != std::get<1>(instanceTuple)->initialize())
        {
            isSuccessInit = false;
        }
    }

    if (isSuccessInit)
    {
        if (startUdpCommunication(nmConfiguration))
        {
            nm::s_logManager.getLogger()->LogInfo()
                << CLogPrefix{__func__, __FILE__, __LINE__} << "initialize completed.";

            // start main process
            while (!s_killSwitch)
            {
                for (const auto& instanceTuple : instanceList)
                {
                    // update CNmSkeletonImp instance
                    std::get<1>(instanceTuple)->updateState();
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(MAIN_LOOP_PERIOD));
            }
        }
        else
        {
            nm::s_logManager.getLogger()->LogFatal()
                << CLogPrefix{__func__, __FILE__, __LINE__} << "initialize failure.";
        }

        nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "terminate start.";
        stopUdpCommunication();
    }
    else
    {
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "initialize failure.";
        nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "terminate start.";
    }

    for (const auto& instanceTuple : instanceList)
    {
        std::get<1>(instanceTuple)->terminate();
        std::get<0>(instanceTuple)->terminate();
    }

    s_nmTimer.terminate();
    nm::s_logManager.getLogger()->LogInfo() << CLogPrefix{__func__, __FILE__, __LINE__} << "terminate completed.";
}

ara::core::Map<uint32_t, ara::core::Vector<std::shared_ptr<CNmStateMachine>>>
    CNmMain::createServiceInstanceIdStateMachineMap(CNmConfig& f_nmConfig)
{
    ara::core::Map<uint32_t, ara::core::Vector<std::shared_ptr<CNmStateMachine>>> instanceIdStateMachineMap;
    ara::core::Map<ara::core::String, std::shared_ptr<CNmChannel>> addressChannelSmMap;

    // create Channel StateMachine per channel configurations
    for (const auto& config : f_nmConfig.m_nmChannelConfigs)
    {
        printLog(*config);
        CNmMessage& message                           = *(f_nmConfig.m_messages[config->m_nmLocalAddress]);
        std::shared_ptr<CNmChannel> channelSM         = std::make_shared<CNmChannel>(*config, message);
        addressChannelSmMap[config->m_nmLocalAddress] = channelSM;

        // associate StateMachine with NmNetworkHandle
        for (const auto& handleInfo : f_nmConfig.m_nmNetworkHandleConfigs)
        {
            bool isRelated = std::any_of(handleInfo->m_vlanIpAdressList.begin(),
                                         handleInfo->m_vlanIpAdressList.end(),
                                         [&config](const CVlanConfig& handleConfig) {
                                             return handleConfig.m_ipv4Address == config->m_nmLocalAddress;
                                         });
            if (isRelated)
            {
                instanceIdStateMachineMap[handleInfo->m_serviceInstanceId].push_back(channelSM);
            }
        }
    }

    // create PN StateMachine per PN configurations
    for (const auto& config : f_nmConfig.m_nmPnStateMachineConfigs)
    {
        printLog(*config);

        // collect CNmMessage instance associated with this Partial Network
        ara::core::Vector<std::shared_ptr<CNmMessage>> associatedMessages;
        associatedMessages.reserve(config->m_referenceChannelInfoList.size());
        for (const auto& message : f_nmConfig.m_messages)
        {
            bool isRelated = std::any_of(config->m_referenceChannelInfoList.begin(),
                                         config->m_referenceChannelInfoList.end(),
                                         [&message](const auto& referenceChannelInfo) {
                                             return referenceChannelInfo.m_physicalChannelIP == message.first;
                                         });
            if (isRelated)
            {
                associatedMessages.push_back(message.second);
            }
        }
        std::shared_ptr<CNmPnStateMachine> partialNetworkSM
            = std::make_shared<CNmPnStateMachine>(*config, std::move(associatedMessages));

        // callback registration for related CN
        for (const auto& referenceChannelInfo : config->m_referenceChannelInfoList)
        {
            auto itr = addressChannelSmMap.find(referenceChannelInfo.m_physicalChannelIP);
            if (addressChannelSmMap.end() != itr)
            {
                std::shared_ptr<CNmChannel>& channelSM = itr->second;
                partialNetworkSM->registerRequestedStateUpdateCallback([channelSM](bool f_requestedState) -> void {
                    channelSM->requestedStateUpdateCallback(f_requestedState);
                });
            }
        }

        // associate StateMachine with NmNetworkHandle
        for (const auto& handleInfo : f_nmConfig.m_nmNetworkHandleConfigs)
        {
            bool isRelated = std::any_of(handleInfo->m_pnIdentList.begin(),
                                         handleInfo->m_pnIdentList.end(),
                                         [&config](const CPartialNetworkConfig& handleConfig) {
                                             return handleConfig.m_ident == config->m_ident;
                                         });
            if (isRelated)
            {
                instanceIdStateMachineMap[handleInfo->m_serviceInstanceId].push_back(partialNetworkSM);
            }
        }
    }

    return instanceIdStateMachineMap;
}

void CNmMain::printLog(const CNmChannelConfig& f_config)
{
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "ChannelConfig[nmNodeId:" << f_config.m_nmNodeId << "]";
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-nmNetworkAddress:" << f_config.m_nmLocalAddress;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-ipv4MulticastIpAddress:" << f_config.m_nmRemoteAddress;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-udpPort:" << f_config.m_nmRemotePort;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-nmMsgCycleTime:" << f_config.m_nmMsgCycleTime;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-nmMsgCycleOffset:" << f_config.m_nmMsgCycleOffset;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-nmImmediateNmCycleTime:" << f_config.m_nmImmediateNmCycleTime;
    nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__}
                                             << "-nmImmediateNmTransmissions:" << f_config.m_nmImmediateNmTransmissions;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-nmNetworkTimeout:" << f_config.m_nmNetworkTimeout;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-nmRepeatMessageTime:" << f_config.m_nmRepeatMessageTime;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-nmWaitBusSleepTime:" << f_config.m_nmWaitBusSleepTime;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-nmUserDataLength:" << f_config.m_nmUserDataLength;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-nmUserDataOffset:" << f_config.m_nmUserDataOffset;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-nmNidPosition:" << f_config.m_nmNidPosition;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-nmCbvPosition:" << f_config.m_nmCbvPosition;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-allNmMessagesKeepAwake:" << f_config.m_allNmMessagesKeepAwake;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__}
        << "-nmPnHandleMultipleNetworkRequests:" << f_config.m_nmPnHandleMultipleNetworkRequests;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-nmPncParticipation:" << f_config.m_nmPncParticipation;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-pncVectorLength:" << f_config.m_pncVectorLength;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-pncVectorOffset:" << f_config.m_pncVectorOffset;
    for (const auto& pncIdentifier : f_config.m_pncIdentifiers)
    {
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "-pncIdentifier:" << pncIdentifier;
    }
}

void CNmMain::printLog(const CNmPartialStateMachineConfig& f_config)
{
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "PNConfig[ident:" << f_config.m_ident << "]";
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-pncPrepareSleepTimer:" << f_config.m_pncPrepareSleepTimer;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-pnResetTimer:" << f_config.m_pnResetTimer;
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "-pncIdentifier:" << f_config.m_pncIdentifier;
    for (const auto& referenceChannelInfoList : f_config.m_referenceChannelInfoList)
    {
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "-physicalChannelIP:" << referenceChannelInfoList.m_physicalChannelIP;
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "-hasNmNodeId:" << referenceChannelInfoList.m_hasNmNodeId;
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "-nmNodeId:" << referenceChannelInfoList.m_nmNodeId;
    }
}

bool CNmMain::startUdpCommunication(CNmConfig& f_config)
{
    bool isSuccess = true;
    for (const auto& channelConfig : f_config.m_nmChannelConfigs)
    {
        CNmMessage& message = *(f_config.m_messages[channelConfig->m_nmLocalAddress]);

        m_udpServers.emplace_back(std::make_unique<nm::CUdpServer>(*channelConfig, message));
        if (m_udpServers.back()->initialize(*channelConfig))
        {
            m_udpServers.back()->startReceivingThread();
        }
        else
        {
            nm::s_logManager.getLogger()->LogFatal()
                << CLogPrefix{__func__, __FILE__, __LINE__} << "Initialize of UdpServer failed";
            isSuccess = false;
            m_udpServers.pop_back();
            break;
        }

        m_udpClients.emplace_back(std::make_unique<nm::CUdpClient>(*channelConfig, message));
        if (m_udpClients.back()->initialize(*channelConfig))
        {
            m_udpClients.back()->startSendingThread();
        }
        else
        {
            nm::s_logManager.getLogger()->LogFatal()
                << CLogPrefix{__func__, __FILE__, __LINE__} << "Initialize of UdpClient failed";
            isSuccess = false;
            m_udpClients.pop_back();
            break;
        }
    }

    return isSuccess;
}

void CNmMain::stopUdpCommunication()
{
    for (auto& udpClient : m_udpClients)
    {
        udpClient->stopSendingThread();
    }

    for (auto& udpServer : m_udpServers)
    {
        udpServer->stopReceivingThread();
    }
}

} // namespace nm
