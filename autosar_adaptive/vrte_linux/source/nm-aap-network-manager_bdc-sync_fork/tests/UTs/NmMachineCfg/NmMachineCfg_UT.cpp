#include <NmMachineCfg.h>
#include <NmConfig.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;
using namespace nm;

namespace nm
{
CConfigManager s_configManager;
} // namespace nm

class CNmMachineCfgTest : public testing::Test
{
public:
    CNmMachineCfgTest()
    {
    }

    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }
};
bool operator == ( const CNmChannelConfig& l, const CNmChannelConfig& r )
{
    return 
        (l.m_nmLocalAddress == r.m_nmLocalAddress) &&
        (l.m_nmRemoteAddress == r.m_nmRemoteAddress) &&
        (l.m_nmRemotePort == r.m_nmRemotePort) &&
        (l.m_nmMsgCycleTime == r.m_nmMsgCycleTime) &&
        (l.m_nmMsgCycleOffset == r.m_nmMsgCycleOffset) &&
        (l.m_nmImmediateNmCycleTime == r.m_nmImmediateNmCycleTime) &&
        (l.m_nmImmediateNmTransmissions == r.m_nmImmediateNmTransmissions) &&
        (l.m_nmNetworkTimeout == r.m_nmNetworkTimeout) &&
        (l.m_nmRepeatMessageTime == r.m_nmRepeatMessageTime) &&
        (l.m_nmWaitBusSleepTime == r.m_nmWaitBusSleepTime) &&
        (l.m_nmUserDataLength == r.m_nmUserDataLength) &&
        (l.m_nmUserDataOffset == r.m_nmUserDataOffset) &&
        (l.m_nmNidPosition == r.m_nmNidPosition) &&
        (l.m_nmCbvPosition == r.m_nmCbvPosition) &&
        (l.m_nmNodeId == r.m_nmNodeId) &&
        (l.m_allNmMessagesKeepAwake == r.m_allNmMessagesKeepAwake) &&
        (l.m_nmPnHandleMultipleNetworkRequests == r.m_nmPnHandleMultipleNetworkRequests) &&
        (l.m_nmPncParticipation == r.m_nmPncParticipation) &&
        (l.m_pncVectorLength == r.m_pncVectorLength) &&
        (l.m_pncVectorOffset == r.m_pncVectorOffset) &&
        (l.m_pncIdentifiers == r.m_pncIdentifiers);
}
/*
CNmInstantiationConfig
    uint32_t m_serviceInstanceId;
    ara::core::Vector<CPartialNetworkConfig> m_partialNetworkList;
    ara::core::Vector<CVlanConfig> m_vlanList;
struct CSystemConfig
{
    uint32_t m_pncVectorLength;
    uint32_t m_pncVectorOffset;
};
struct CUdpNmClusterConfig
{
    bool m_nmPncParticipation;
    CNetworkConfigurationConfig m_networkConfigurarionList;
    int32_t m_nmCbvPosition;
    double m_nmImmediateNmCycleTime;
    uint32_t m_nmImmediateNmTransmissions;
    double m_nmMsgCycleTime;
    double m_nmNetworkTimeout;
    int32_t m_nmNidPosition;
    double m_nmRepeatMessageTime;
    int32_t m_nmUserDataLength;
    uint32_t m_nmUserDataOffset;
    double m_nmWaitBusSleepTime;
    ara::core::Vector<CUdpNmNodeConfig> m_udpNmNodeList;
};
struct CNetworkConfigurationConfig
{
    ara::core::String m_ipv4MulticastIpAddress;
    uint32_t m_udpPort;
};
struct CUdpNmNodeConfig
{
    int32_t m_nmNodeId;
    bool m_allNmMessagesKeepAwake;
    ara::core::String m_ipv4Address;
    double m_nmMsgCycleOffset;
    bool m_nmPnHandleMultipleNetworkRequests;
};
struct CMachineDesignConfig
{
    double m_pncPrepareSleepTimer;
    double m_pnResetTimer;
};
struct CPncMappingConfig
{
    ara::core::String m_ident;
    uint32_t m_pncIdentifier;
    ara::core::Vector<CPhysicalChannelConfig> m_physicalChannelList;
};
struct CPhysicalChannelConfig
{
    ara::core::Vector<CNetworkEndpointConfig> m_networkEndpointList;
};
struct CNetworkEndpointConfig
{
    ara::core::String m_ipv4Address;
};
*/
TEST_F(CNmMachineCfgTest, load_oneChannelAndTwoPN)
{
    // The follwing is test data
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationCfg
    {
        { 1, {}, {{"192.168.1.10"}} },
        { 2, {{"PN1"}}, {} },
        { 3, {{"PN2"}}, {} }
    };
    CSystemConfig systemCfg{ 6, 2 };
    ara::core::Vector<CUdpNmClusterConfig> udpNmClusterCfg
    {
        {
            true, {"224.244.224.245", 7700}, 1, 0.01, 3, 1.0, 7.0, 0, 10.0, 0, 0, 3.5,
            { { 1, false, "192.168.1.10", 0.0, true } }
        }
    };
    CMachineDesignConfig machineDesignCfg{ 3.0, 3.0 };
    ara::core::Vector<CPncMappingConfig> pncMappingConfig
    {
        {
            "PN1", 16,
            {
                // CPhysicalChannelConfig
                {
                    {
                        // CNetworkEndpointConfig
                        {"192.168.1.10"}
                    }
                }
            }
        },
        {
            "PN2", 17,
            {
                // CPhysicalChannelConfig
                {
                    {
                        // CNetworkEndpointConfig
                        {"192.168.1.10"}
                    }
                }
            }
        }
    };

    // load configurations.
    EXPECT_CALL(s_configManager, getNmInstantiation()).WillOnce(Return(nmInstantiationCfg));
    EXPECT_CALL(s_configManager, getSystemConfig()).WillOnce(Return(systemCfg));
    EXPECT_CALL(s_configManager, getUdpNmCluster()).WillOnce(Return(udpNmClusterCfg));
    EXPECT_CALL(s_configManager, getMachineDesiginConfig()).WillOnce(Return(machineDesignCfg));
    EXPECT_CALL(s_configManager, getPncMapping()).WillOnce(Return(pncMappingConfig));
    NmChannelConfigs channelConfigs;
    NmPnStateMachineConfigs pnStateMachineConfig;
    NmNetworkHandleConfigs networkHandleConfig;
    CNmMachineCfg::loadNmConfig(channelConfigs, pnStateMachineConfig, networkHandleConfig);

    // Check if the configurations are loaded correctly.
    // channel configs
    EXPECT_TRUE(channelConfigs.size() == 1);
    EXPECT_TRUE(channelConfigs[0]->m_nmLocalAddress == "192.168.1.10");
    EXPECT_TRUE(channelConfigs[0]->m_nmRemoteAddress == "224.244.224.245");
    EXPECT_TRUE(channelConfigs[0]->m_nmRemotePort == 7700);
    EXPECT_TRUE(channelConfigs[0]->m_nmMsgCycleTime == 1.0);
    EXPECT_TRUE(channelConfigs[0]->m_nmMsgCycleOffset == 0.0);
    EXPECT_TRUE(channelConfigs[0]->m_nmImmediateNmCycleTime == 0.01);
    EXPECT_TRUE(channelConfigs[0]->m_nmImmediateNmTransmissions == 3);
    EXPECT_TRUE(channelConfigs[0]->m_nmNetworkTimeout == 7.0);
    EXPECT_TRUE(channelConfigs[0]->m_nmRepeatMessageTime == 10.0);
    EXPECT_TRUE(channelConfigs[0]->m_nmWaitBusSleepTime == 3.5);
    EXPECT_TRUE(channelConfigs[0]->m_nmUserDataLength == 0);
    EXPECT_TRUE(channelConfigs[0]->m_nmUserDataOffset == 0);
    EXPECT_TRUE(channelConfigs[0]->m_nmNidPosition == 0);
    EXPECT_TRUE(channelConfigs[0]->m_nmCbvPosition == 1);
    EXPECT_TRUE(channelConfigs[0]->m_nmNodeId == 1);
    EXPECT_TRUE(channelConfigs[0]->m_allNmMessagesKeepAwake == false);
    EXPECT_TRUE(channelConfigs[0]->m_nmPnHandleMultipleNetworkRequests == true);
    EXPECT_TRUE(channelConfigs[0]->m_nmPncParticipation == true);
    EXPECT_TRUE(channelConfigs[0]->m_pncVectorLength == 6);
    EXPECT_TRUE(channelConfigs[0]->m_pncVectorOffset == 2);
    EXPECT_TRUE(channelConfigs[0]->m_pncIdentifiers.size() == 2);
    EXPECT_TRUE(channelConfigs[0]->m_pncIdentifiers[0] == 16);
    EXPECT_TRUE(channelConfigs[0]->m_pncIdentifiers[1] == 17);
    EXPECT_TRUE(channelConfigs[0]->m_hasNmNodeId);
    // partial network StateMachine configs
    EXPECT_TRUE(pnStateMachineConfig.size() == 2);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_ident == "PN1");
    EXPECT_TRUE(pnStateMachineConfig[0]->m_pncIdentifier == 16);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList.size() == 1);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[0].m_physicalChannelIP == "192.168.1.10");
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[0].m_hasNmNodeId);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[0].m_nmNodeId == 1);
    EXPECT_TRUE(pnStateMachineConfig[1]->m_ident == "PN2");
    EXPECT_TRUE(pnStateMachineConfig[1]->m_pncIdentifier == 17);
    EXPECT_TRUE(pnStateMachineConfig[1]->m_referenceChannelInfoList.size() == 1);
    EXPECT_TRUE(pnStateMachineConfig[1]->m_referenceChannelInfoList[0].m_physicalChannelIP == "192.168.1.10");
    EXPECT_TRUE(pnStateMachineConfig[1]->m_referenceChannelInfoList[0].m_hasNmNodeId);
    EXPECT_TRUE(pnStateMachineConfig[1]->m_referenceChannelInfoList[0].m_nmNodeId == 1);
    // network handle configs
    EXPECT_TRUE(networkHandleConfig.size() == 3);
    EXPECT_TRUE(networkHandleConfig[0]->m_serviceInstanceId == 1);
    EXPECT_TRUE(networkHandleConfig[0]->m_pnIdentList.empty());
    EXPECT_TRUE(networkHandleConfig[0]->m_vlanIpAdressList.size() == 1);
    EXPECT_TRUE(networkHandleConfig[0]->m_vlanIpAdressList[0].m_ipv4Address == "192.168.1.10");
    EXPECT_TRUE(networkHandleConfig[1]->m_serviceInstanceId == 2);
    EXPECT_TRUE(networkHandleConfig[1]->m_pnIdentList.size() == 1);
    EXPECT_TRUE(networkHandleConfig[1]->m_pnIdentList[0].m_ident == "PN1");
    EXPECT_TRUE(networkHandleConfig[1]->m_vlanIpAdressList.empty());
    EXPECT_TRUE(networkHandleConfig[2]->m_serviceInstanceId == 3);
    EXPECT_TRUE(networkHandleConfig[2]->m_pnIdentList.size() == 1);
    EXPECT_TRUE(networkHandleConfig[2]->m_pnIdentList[0].m_ident == "PN2");
    EXPECT_TRUE(networkHandleConfig[2]->m_vlanIpAdressList.empty());
}

TEST_F(CNmMachineCfgTest, load_twoChannelInSameCluster)
{
    // The follwing is test data
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationCfg
    {
        { 1, {}, {{"192.168.1.10"}, {"192.168.1.11"}}},
    };
    CSystemConfig systemCfg{ 6, 2 };
    ara::core::Vector<CUdpNmClusterConfig> udpNmClusterCfg
    {
        {
            true, {"224.244.224.245", 7700}, 1, 0.01, 3, 1.0, 7.0, 0, 10.0, 0, 0, 3.5,
            { { 1, false, "192.168.1.10", 0.0, true }, { 2, true, "192.168.1.11", 1.0, false } }
        }
    };
    CMachineDesignConfig machineDesignCfg{ 3.0, 3.0 };
    ara::core::Vector<CPncMappingConfig> pncMappingConfig
    {
    };

    // load configurations.
    EXPECT_CALL(s_configManager, getNmInstantiation()).WillOnce(Return(nmInstantiationCfg));
    EXPECT_CALL(s_configManager, getSystemConfig()).WillOnce(Return(systemCfg));
    EXPECT_CALL(s_configManager, getUdpNmCluster()).WillOnce(Return(udpNmClusterCfg));
    EXPECT_CALL(s_configManager, getMachineDesiginConfig()).WillOnce(Return(machineDesignCfg));
    EXPECT_CALL(s_configManager, getPncMapping()).WillOnce(Return(pncMappingConfig));
    NmChannelConfigs channelConfigs;
    NmPnStateMachineConfigs pnStateMachineConfig;
    NmNetworkHandleConfigs networkHandleConfig;
    CNmMachineCfg::loadNmConfig(channelConfigs, pnStateMachineConfig, networkHandleConfig);

    // Check if the configurations are loaded correctly.
    // channel configs
    EXPECT_TRUE(channelConfigs.size() == 2);
    EXPECT_TRUE(channelConfigs[0]->m_nmLocalAddress == "192.168.1.10");
    EXPECT_TRUE(channelConfigs[0]->m_nmRemoteAddress == "224.244.224.245");
    EXPECT_TRUE(channelConfigs[0]->m_nmRemotePort == 7700);
    EXPECT_TRUE(channelConfigs[0]->m_nmMsgCycleTime == 1.0);
    EXPECT_TRUE(channelConfigs[0]->m_nmMsgCycleOffset == 0.0);
    EXPECT_TRUE(channelConfigs[0]->m_nmImmediateNmCycleTime == 0.01);
    EXPECT_TRUE(channelConfigs[0]->m_nmImmediateNmTransmissions == 3);
    EXPECT_TRUE(channelConfigs[0]->m_nmNetworkTimeout == 7.0);
    EXPECT_TRUE(channelConfigs[0]->m_nmRepeatMessageTime == 10.0);
    EXPECT_TRUE(channelConfigs[0]->m_nmWaitBusSleepTime == 3.5);
    EXPECT_TRUE(channelConfigs[0]->m_nmUserDataLength == 0);
    EXPECT_TRUE(channelConfigs[0]->m_nmUserDataOffset == 0);
    EXPECT_TRUE(channelConfigs[0]->m_nmNidPosition == 0);
    EXPECT_TRUE(channelConfigs[0]->m_nmCbvPosition == 1);
    EXPECT_TRUE(channelConfigs[0]->m_nmNodeId == 1);
    EXPECT_TRUE(channelConfigs[0]->m_allNmMessagesKeepAwake == false);
    EXPECT_TRUE(channelConfigs[0]->m_nmPnHandleMultipleNetworkRequests == true);
    EXPECT_TRUE(channelConfigs[0]->m_nmPncParticipation == true);
    EXPECT_TRUE(channelConfigs[0]->m_pncVectorLength == 6);
    EXPECT_TRUE(channelConfigs[0]->m_pncVectorOffset == 2);
    EXPECT_TRUE(channelConfigs[0]->m_pncIdentifiers.empty());
    EXPECT_TRUE(channelConfigs[1]->m_nmLocalAddress == "192.168.1.11");
    EXPECT_TRUE(channelConfigs[1]->m_nmRemoteAddress == "224.244.224.245");
    EXPECT_TRUE(channelConfigs[1]->m_nmRemotePort == 7700);
    EXPECT_TRUE(channelConfigs[1]->m_nmMsgCycleTime == 1.0);
    EXPECT_TRUE(channelConfigs[1]->m_nmMsgCycleOffset == 1.0);
    EXPECT_TRUE(channelConfigs[1]->m_nmNetworkTimeout == 7.0);
    EXPECT_TRUE(channelConfigs[1]->m_nmRepeatMessageTime == 10.0);
    EXPECT_TRUE(channelConfigs[1]->m_nmWaitBusSleepTime == 3.5);
    EXPECT_TRUE(channelConfigs[1]->m_nmUserDataLength == 0);
    EXPECT_TRUE(channelConfigs[1]->m_nmUserDataOffset == 0);
    EXPECT_TRUE(channelConfigs[1]->m_nmNidPosition == 0);
    EXPECT_TRUE(channelConfigs[1]->m_nmCbvPosition == 1);
    EXPECT_TRUE(channelConfigs[1]->m_nmNodeId == 2);
    EXPECT_TRUE(channelConfigs[1]->m_allNmMessagesKeepAwake == true);
    EXPECT_TRUE(channelConfigs[1]->m_nmPnHandleMultipleNetworkRequests == false);
    EXPECT_TRUE(channelConfigs[1]->m_nmPncParticipation == true);
    EXPECT_TRUE(channelConfigs[1]->m_pncVectorLength == 6);
    EXPECT_TRUE(channelConfigs[1]->m_pncVectorOffset == 2);
    EXPECT_TRUE(channelConfigs[1]->m_pncIdentifiers.empty());
    EXPECT_TRUE(channelConfigs[1]->m_hasNmNodeId);
    // partial network StateMachine configs
    EXPECT_TRUE(pnStateMachineConfig.size() == 0);
    // network handle configs
    EXPECT_TRUE(networkHandleConfig.size() == 1);
    EXPECT_TRUE(networkHandleConfig[0]->m_serviceInstanceId == 1);
    EXPECT_TRUE(networkHandleConfig[0]->m_pnIdentList.empty());
    EXPECT_TRUE(networkHandleConfig[0]->m_vlanIpAdressList.size() == 2);
    EXPECT_TRUE(networkHandleConfig[0]->m_vlanIpAdressList[0].m_ipv4Address == "192.168.1.10");
    EXPECT_TRUE(networkHandleConfig[0]->m_vlanIpAdressList[1].m_ipv4Address == "192.168.1.11");
}

TEST_F(CNmMachineCfgTest, load_twoChannelInDifferentCluster)
{
    // The follwing is test data
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationCfg
    {
        { 1, {}, {{"192.168.1.10"}}},
        { 2, {}, {{"192.168.1.11"}}},
    };
    CSystemConfig systemCfg{ 6, 2 };
    ara::core::Vector<CUdpNmClusterConfig> udpNmClusterCfg
    {
        {
            true, {"224.244.224.245", 7700}, 1, 0.01, 3, 1.0, 7.0, 0, 10.0, 0, 0, 3.5,
            { { 1, false, "192.168.1.10", 0.0, true } }
        },
        {
            false, {"224.244.224.246", 7701}, 0, 0.02, 4, 2.0, 8.0, 1, 11.0, 1, 1, 4.5,
            { { 2, true, "192.168.1.11", 1.0, false } }
        }
    };
    CMachineDesignConfig machineDesignCfg{ 3.0, 3.0 };
    ara::core::Vector<CPncMappingConfig> pncMappingConfig
    {
    };

    // load configurations.
    EXPECT_CALL(s_configManager, getNmInstantiation()).WillOnce(Return(nmInstantiationCfg));
    EXPECT_CALL(s_configManager, getSystemConfig()).WillOnce(Return(systemCfg));
    EXPECT_CALL(s_configManager, getUdpNmCluster()).WillOnce(Return(udpNmClusterCfg));
    EXPECT_CALL(s_configManager, getMachineDesiginConfig()).WillOnce(Return(machineDesignCfg));
    EXPECT_CALL(s_configManager, getPncMapping()).WillOnce(Return(pncMappingConfig));
    NmChannelConfigs channelConfigs;
    NmPnStateMachineConfigs pnStateMachineConfig;
    NmNetworkHandleConfigs networkHandleConfig;
    CNmMachineCfg::loadNmConfig(channelConfigs, pnStateMachineConfig, networkHandleConfig);

    // Check if the configurations are loaded correctly.
    // channel configs
    EXPECT_TRUE(channelConfigs.size() == 2);
    EXPECT_TRUE(channelConfigs[0]->m_nmLocalAddress == "192.168.1.10");
    EXPECT_TRUE(channelConfigs[0]->m_nmRemoteAddress == "224.244.224.245");
    EXPECT_TRUE(channelConfigs[0]->m_nmRemotePort == 7700);
    EXPECT_TRUE(channelConfigs[0]->m_nmMsgCycleTime == 1.0);
    EXPECT_TRUE(channelConfigs[0]->m_nmMsgCycleOffset == 0.0);
    EXPECT_TRUE(channelConfigs[0]->m_nmImmediateNmCycleTime == 0.01);
    EXPECT_TRUE(channelConfigs[0]->m_nmImmediateNmTransmissions == 3);
    EXPECT_TRUE(channelConfigs[0]->m_nmNetworkTimeout == 7.0);
    EXPECT_TRUE(channelConfigs[0]->m_nmRepeatMessageTime == 10.0);
    EXPECT_TRUE(channelConfigs[0]->m_nmWaitBusSleepTime == 3.5);
    EXPECT_TRUE(channelConfigs[0]->m_nmUserDataLength == 0);
    EXPECT_TRUE(channelConfigs[0]->m_nmUserDataOffset == 0);
    EXPECT_TRUE(channelConfigs[0]->m_nmNidPosition == 0);
    EXPECT_TRUE(channelConfigs[0]->m_nmCbvPosition == 1);
    EXPECT_TRUE(channelConfigs[0]->m_nmNodeId == 1);
    EXPECT_TRUE(channelConfigs[0]->m_allNmMessagesKeepAwake == false);
    EXPECT_TRUE(channelConfigs[0]->m_nmPnHandleMultipleNetworkRequests == true);
    EXPECT_TRUE(channelConfigs[0]->m_nmPncParticipation == true);
    EXPECT_TRUE(channelConfigs[0]->m_pncVectorLength == 6);
    EXPECT_TRUE(channelConfigs[0]->m_pncVectorOffset == 2);
    EXPECT_TRUE(channelConfigs[0]->m_pncIdentifiers.empty());
    EXPECT_TRUE(channelConfigs[0]->m_hasNmNodeId);
    EXPECT_TRUE(channelConfigs[1]->m_nmLocalAddress == "192.168.1.11");
    EXPECT_TRUE(channelConfigs[1]->m_nmRemoteAddress == "224.244.224.246");
    EXPECT_TRUE(channelConfigs[1]->m_nmRemotePort == 7701);
    EXPECT_TRUE(channelConfigs[1]->m_nmMsgCycleTime == 2.0);
    EXPECT_TRUE(channelConfigs[1]->m_nmMsgCycleOffset == 1.0);
    EXPECT_TRUE(channelConfigs[1]->m_nmImmediateNmCycleTime == 0.02);
    EXPECT_TRUE(channelConfigs[1]->m_nmImmediateNmTransmissions == 4);
    EXPECT_TRUE(channelConfigs[1]->m_nmNetworkTimeout == 8.0);
    EXPECT_TRUE(channelConfigs[1]->m_nmRepeatMessageTime == 11.0);
    EXPECT_TRUE(channelConfigs[1]->m_nmWaitBusSleepTime == 4.5);
    EXPECT_TRUE(channelConfigs[1]->m_nmUserDataLength == 1);
    EXPECT_TRUE(channelConfigs[1]->m_nmUserDataOffset == 1);
    EXPECT_TRUE(channelConfigs[1]->m_nmNidPosition == 1);
    EXPECT_TRUE(channelConfigs[1]->m_nmCbvPosition == 0);
    EXPECT_TRUE(channelConfigs[1]->m_nmNodeId == 2);
    EXPECT_TRUE(channelConfigs[1]->m_allNmMessagesKeepAwake == true);
    EXPECT_TRUE(channelConfigs[1]->m_nmPnHandleMultipleNetworkRequests == false);
    EXPECT_TRUE(channelConfigs[1]->m_nmPncParticipation == false);
    EXPECT_TRUE(channelConfigs[1]->m_pncVectorLength == 6);
    EXPECT_TRUE(channelConfigs[1]->m_pncVectorOffset == 2);
    EXPECT_TRUE(channelConfigs[1]->m_pncIdentifiers.empty());
    EXPECT_TRUE(channelConfigs[1]->m_hasNmNodeId);
    // partial network StateMachine configs
    EXPECT_TRUE(pnStateMachineConfig.size() == 0);
    // network handle configs
    EXPECT_TRUE(networkHandleConfig.size() == 2);
    EXPECT_TRUE(networkHandleConfig[0]->m_serviceInstanceId == 1);
    EXPECT_TRUE(networkHandleConfig[0]->m_pnIdentList.empty());
    EXPECT_TRUE(networkHandleConfig[0]->m_vlanIpAdressList.size() == 1);
    EXPECT_TRUE(networkHandleConfig[0]->m_vlanIpAdressList[0].m_ipv4Address == "192.168.1.10");
    EXPECT_TRUE(networkHandleConfig[1]->m_serviceInstanceId == 2);
    EXPECT_TRUE(networkHandleConfig[1]->m_pnIdentList.empty());
    EXPECT_TRUE(networkHandleConfig[1]->m_vlanIpAdressList.size() == 1);
    EXPECT_TRUE(networkHandleConfig[1]->m_vlanIpAdressList[0].m_ipv4Address == "192.168.1.11");
}

TEST_F(CNmMachineCfgTest, load_bothChannelAndPNMappingToSingleNetworkHandle)
{
    // The follwing is test data
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationCfg
    {
        { 1, {{"PN1"}}, {{"192.168.1.10"}}},
    };
    CSystemConfig systemCfg{ 6, 2 };
    ara::core::Vector<CUdpNmClusterConfig> udpNmClusterCfg
    {
        {
            true, {"224.244.224.245", 7700}, 1, 0.01, 3, 1.0, 7.0, 0, 10.0, 0, 0, 3.5,
            { { 1, false, "192.168.1.10", 0.0, true }, { 2, true, "192.168.1.11", 1.0, false } }
        }
    };
    CMachineDesignConfig machineDesignCfg{ 3.0, 3.0 };
    ara::core::Vector<CPncMappingConfig> pncMappingConfig
    {
        { "PN1", 16,
            {
                // CPhysicalChannelConfig
                {
                    {
                        // CNetworkEndpointConfig
                        {"192.168.1.11"}
                    }
                }
            }
        }
    };

    // load configurations.
    EXPECT_CALL(s_configManager, getNmInstantiation()).WillOnce(Return(nmInstantiationCfg));
    EXPECT_CALL(s_configManager, getSystemConfig()).WillOnce(Return(systemCfg));
    EXPECT_CALL(s_configManager, getUdpNmCluster()).WillOnce(Return(udpNmClusterCfg));
    EXPECT_CALL(s_configManager, getMachineDesiginConfig()).WillOnce(Return(machineDesignCfg));
    EXPECT_CALL(s_configManager, getPncMapping()).WillOnce(Return(pncMappingConfig));
    NmChannelConfigs channelConfigs;
    NmPnStateMachineConfigs pnStateMachineConfig;
    NmNetworkHandleConfigs networkHandleConfig;
    CNmMachineCfg::loadNmConfig(channelConfigs, pnStateMachineConfig, networkHandleConfig);

    // Check if the configurations are loaded correctly.
    // network handle configs
    EXPECT_TRUE(networkHandleConfig.size() == 1);
    EXPECT_TRUE(networkHandleConfig[0]->m_serviceInstanceId == 1);
    EXPECT_TRUE(networkHandleConfig[0]->m_pnIdentList.size() == 1);
    EXPECT_TRUE(networkHandleConfig[0]->m_pnIdentList[0].m_ident == "PN1");
    EXPECT_TRUE(networkHandleConfig[0]->m_vlanIpAdressList.size() == 1);
    EXPECT_TRUE(networkHandleConfig[0]->m_vlanIpAdressList[0].m_ipv4Address == "192.168.1.10");
}

TEST_F(CNmMachineCfgTest, load_multiChannelsMappingToSinglePN)
{
    // The follwing is test data
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationCfg
    {
        { 1, {{"PN1"}, {"PN2"}}, {} }
    };
    CSystemConfig systemCfg{ 6, 2 };
    ara::core::Vector<CUdpNmClusterConfig> udpNmClusterCfg
    {
        {
            true, {"224.244.224.245", 7700}, 1, 0.01, 3, 1.0, 7.0, 0, 10.0, 0, 0, 3.5,
            {
                { 1, false, "192.168.1.10", 0.0, true },
                { 2, false, "192.168.1.11", 0.0, true },
                { 3, false, "192.168.1.12", 0.0, true },
                { 4, false, "192.168.1.13", 0.0, true }
            }
        }
    };
    CMachineDesignConfig machineDesignCfg{ 3.0, 3.0 };
    ara::core::Vector<CPncMappingConfig> pncMappingConfig
    {
        { "PN1", 16,
            {
                // CPhysicalChannelConfig
                {
                    {
                        // CNetworkEndpointConfig
                        {"192.168.1.10"},
                        {"192.168.1.11"}
                    }
                },
                {
                    {
                        // CNetworkEndpointConfig
                        {"192.168.1.12"},
                        {"192.168.1.13"}
                    }
                }
            }
        },
        { "PN2", 17,
            {
                // CPhysicalChannelConfig
                {
                    {
                        // CNetworkEndpointConfig
                        {"192.168.1.10"},
                    }
                }
            }
        }
    };

    // load configurations.
    EXPECT_CALL(s_configManager, getNmInstantiation()).WillOnce(Return(nmInstantiationCfg));
    EXPECT_CALL(s_configManager, getSystemConfig()).WillOnce(Return(systemCfg));
    EXPECT_CALL(s_configManager, getUdpNmCluster()).WillOnce(Return(udpNmClusterCfg));
    EXPECT_CALL(s_configManager, getMachineDesiginConfig()).WillOnce(Return(machineDesignCfg));
    EXPECT_CALL(s_configManager, getPncMapping()).WillOnce(Return(pncMappingConfig));
    NmChannelConfigs channelConfigs;
    NmPnStateMachineConfigs pnStateMachineConfig;
    NmNetworkHandleConfigs networkHandleConfig;
    CNmMachineCfg::loadNmConfig(channelConfigs, pnStateMachineConfig, networkHandleConfig);

    // Check if the configurations are loaded correctly.
    // partial network StateMachine configs
    EXPECT_TRUE(pnStateMachineConfig.size() == 2);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_ident == "PN1");
    EXPECT_TRUE(pnStateMachineConfig[0]->m_pncIdentifier == 16);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList.size() == 4);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[0].m_physicalChannelIP == "192.168.1.10");
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[1].m_physicalChannelIP == "192.168.1.11");
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[2].m_physicalChannelIP == "192.168.1.12");
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[3].m_physicalChannelIP == "192.168.1.13");
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[0].m_hasNmNodeId);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[1].m_hasNmNodeId);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[2].m_hasNmNodeId);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[3].m_hasNmNodeId);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[0].m_nmNodeId == 1);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[1].m_nmNodeId == 2);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[2].m_nmNodeId == 3);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[3].m_nmNodeId == 4);
    EXPECT_TRUE(pnStateMachineConfig[1]->m_ident == "PN2");
    EXPECT_TRUE(pnStateMachineConfig[1]->m_pncIdentifier == 17);
    EXPECT_TRUE(pnStateMachineConfig[1]->m_referenceChannelInfoList.size() == 1);
    EXPECT_TRUE(pnStateMachineConfig[1]->m_referenceChannelInfoList[0].m_physicalChannelIP == "192.168.1.10");
    EXPECT_TRUE(pnStateMachineConfig[1]->m_referenceChannelInfoList[0].m_hasNmNodeId);
    EXPECT_TRUE(pnStateMachineConfig[1]->m_referenceChannelInfoList[0].m_nmNodeId == 1);
}

TEST_F(CNmMachineCfgTest, load_shallRemoveUnknownIpAddressInPnMapping)
{
    // The follwing is test data
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationCfg
    {
        { 1, {{"PN1"}}, {{"192.168.1.10"}}},
    };
    CSystemConfig systemCfg{ 6, 2 };
    ara::core::Vector<CUdpNmClusterConfig> udpNmClusterCfg
    {
        {
            true, {"224.244.224.245", 7700}, 1, 0.01, 3, 1.0, 7.0, 0, 10.0, 0, 0, 3.5,
            { { 1, false, "192.168.1.10", 0.0, true }, { 2, true, "192.168.1.11", 1.0, false }, { 3, false, "192.168.1.12", 0.0, true } }
        }
    };
    CMachineDesignConfig machineDesignCfg{ 3.0, 3.0 };
    ara::core::Vector<CPncMappingConfig> pncMappingConfig
    {
        { "PN1", 16,
            {
                // CPhysicalChannelConfig
                {
                    {
                        // CNetworkEndpointConfig
                        {"192.168.1.11"},
                        {"192.168.1.13"}
                    }
                },
                {
                    {
                        // CNetworkEndpointConfig
                        {"192.168.1.12"},
                        {"192.168.1.14"}
                    }
                }
            }
        }
    };

    // load configurations.
    EXPECT_CALL(s_configManager, getNmInstantiation()).WillOnce(Return(nmInstantiationCfg));
    EXPECT_CALL(s_configManager, getSystemConfig()).WillOnce(Return(systemCfg));
    EXPECT_CALL(s_configManager, getUdpNmCluster()).WillOnce(Return(udpNmClusterCfg));
    EXPECT_CALL(s_configManager, getMachineDesiginConfig()).WillOnce(Return(machineDesignCfg));
    EXPECT_CALL(s_configManager, getPncMapping()).WillOnce(Return(pncMappingConfig));
    NmChannelConfigs channelConfigs;
    NmPnStateMachineConfigs pnStateMachineConfig;
    NmNetworkHandleConfigs networkHandleConfig;
    CNmMachineCfg::loadNmConfig(channelConfigs, pnStateMachineConfig, networkHandleConfig);

    // Check if the configurations are loaded correctly.
    // partial network StateMachine configs
    EXPECT_TRUE(pnStateMachineConfig.size() == 1);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_ident == "PN1");
    EXPECT_TRUE(pnStateMachineConfig[0]->m_pncIdentifier == 16);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList.size() == 2);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[0].m_physicalChannelIP == "192.168.1.11");
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[0].m_hasNmNodeId);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[0].m_nmNodeId == 2);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[1].m_physicalChannelIP == "192.168.1.12");
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[1].m_hasNmNodeId);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[1].m_nmNodeId == 3);
}

TEST_F(CNmMachineCfgTest, load_shallRemoveUnusedChannelAndPN)
{
    // The follwing is test data
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationCfg
    {
        { 1, {{"PN1"}, {"PN3"}}, {{"192.168.1.11"}} }
    };
    CSystemConfig systemCfg{ 6, 2 };
    ara::core::Vector<CUdpNmClusterConfig> udpNmClusterCfg
    {
        {
            true, {"224.244.224.245", 7700}, 1, 0.01, 3, 1.0, 7.0, 0, 10.0, 0, 0, 3.5,
            {
                // used
                { 1, false, "192.168.1.10", 0.0, true },
                { 2, false, "192.168.1.11", 0.0, true },
                // unused
                { 3, false, "192.168.1.12", 0.0, true }
            }
        }
    };
    CMachineDesignConfig machineDesignCfg{ 3.0, 3.0 };
    ara::core::Vector<CPncMappingConfig> pncMappingConfig
    {
        // used
        { "PN1", 16,
            {
                // CPhysicalChannelConfig
                {
                    {
                        // CNetworkEndpointConfig
                        {"192.168.1.10"}
                    }
                }
            }
        },
        // unused
        { "PN2", 17,
            {
                // CPhysicalChannelConfig
                {
                    {
                        // CNetworkEndpointConfig
                        {"192.168.1.11"},
                    }
                }
            }
        },
        // used but unknown IP address is mapped.
        { "PN3", 18,
            {
                // CPhysicalChannelConfig
                {
                    {
                        // CNetworkEndpointConfig
                        {"192.168.1.13"}, // unknown IP address
                    }
                }
            }
        }
    };

    // load configurations.
    EXPECT_CALL(s_configManager, getNmInstantiation()).WillOnce(Return(nmInstantiationCfg));
    EXPECT_CALL(s_configManager, getSystemConfig()).WillOnce(Return(systemCfg));
    EXPECT_CALL(s_configManager, getUdpNmCluster()).WillOnce(Return(udpNmClusterCfg));
    EXPECT_CALL(s_configManager, getMachineDesiginConfig()).WillOnce(Return(machineDesignCfg));
    EXPECT_CALL(s_configManager, getPncMapping()).WillOnce(Return(pncMappingConfig));
    NmChannelConfigs channelConfigs;
    NmPnStateMachineConfigs pnStateMachineConfig;
    NmNetworkHandleConfigs networkHandleConfig;
    CNmMachineCfg::loadNmConfig(channelConfigs, pnStateMachineConfig, networkHandleConfig);

    // Check if the configurations are loaded correctly.
    // channel configs
    EXPECT_TRUE(channelConfigs.size() == 2);
    EXPECT_TRUE(channelConfigs[0]->m_nmLocalAddress == "192.168.1.10");
    EXPECT_TRUE(channelConfigs[0]->m_pncIdentifiers.size() == 1);
    EXPECT_TRUE(channelConfigs[0]->m_pncIdentifiers[0] == 16);
    EXPECT_TRUE(channelConfigs[0]->m_nmNodeId == 1);
    EXPECT_TRUE(channelConfigs[0]->m_hasNmNodeId);
    EXPECT_TRUE(channelConfigs[1]->m_nmLocalAddress == "192.168.1.11");
    EXPECT_TRUE(channelConfigs[1]->m_pncIdentifiers.empty());
    EXPECT_TRUE(channelConfigs[1]->m_nmNodeId == 2);
    EXPECT_TRUE(channelConfigs[1]->m_hasNmNodeId);
    // partial network StateMachine configs
    EXPECT_TRUE(pnStateMachineConfig.size() == 1);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_ident == "PN1");
    EXPECT_TRUE(pnStateMachineConfig[0]->m_pncIdentifier == 16);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList.size() == 1);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[0].m_physicalChannelIP == "192.168.1.10");
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[0].m_hasNmNodeId);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[0].m_nmNodeId == 1);
    // network handle configs
    EXPECT_TRUE(networkHandleConfig.size() == 1);
    EXPECT_TRUE(networkHandleConfig[0]->m_serviceInstanceId == 1);
    EXPECT_TRUE(networkHandleConfig[0]->m_pnIdentList.size() == 1);
    EXPECT_TRUE(networkHandleConfig[0]->m_pnIdentList[0].m_ident == "PN1");
    EXPECT_TRUE(networkHandleConfig[0]->m_vlanIpAdressList.size() == 1);
    EXPECT_TRUE(networkHandleConfig[0]->m_vlanIpAdressList[0].m_ipv4Address == "192.168.1.11");
}
TEST_F(CNmMachineCfgTest, load_nodeIdOFF)
{
    // The follwing is test data
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationCfg
    {
        { 1, {}, {{"192.168.1.10"}} },
        { 2, {{"PN1"}}, {} },
        { 3, {{"PN2"}}, {} }
    };
    CSystemConfig systemCfg{ 6, 2 };
    ara::core::Vector<CUdpNmClusterConfig> udpNmClusterCfg
    {
        {
            // NodeId OFF (nmNidPosition=CFG_OFF_HEX)
            true, {"224.244.224.245", 7700}, 1, 0.01, 3, 1.0, 7.0, CFG_OFF_HEX, 10.0, 0, 0, 3.5,
            { { 0, false, "192.168.1.10", 0.0, true } }
        }
    };
    CMachineDesignConfig machineDesignCfg{ 3.0, 3.0 };
    ara::core::Vector<CPncMappingConfig> pncMappingConfig
    {
        {
            "PN1", 16,
            {
                // CPhysicalChannelConfig
                {
                    {
                        // CNetworkEndpointConfig
                        {"192.168.1.10"}
                    }
                }
            }
        },
        {
            "PN2", 17,
            {
                // CPhysicalChannelConfig
                {
                    {
                        // CNetworkEndpointConfig
                        {"192.168.1.10"}
                    }
                }
            }
        }
    };

    // load configurations.
    EXPECT_CALL(s_configManager, getNmInstantiation()).WillOnce(Return(nmInstantiationCfg));
    EXPECT_CALL(s_configManager, getSystemConfig()).WillOnce(Return(systemCfg));
    EXPECT_CALL(s_configManager, getUdpNmCluster()).WillOnce(Return(udpNmClusterCfg));
    EXPECT_CALL(s_configManager, getMachineDesiginConfig()).WillOnce(Return(machineDesignCfg));
    EXPECT_CALL(s_configManager, getPncMapping()).WillOnce(Return(pncMappingConfig));
    NmChannelConfigs channelConfigs;
    NmPnStateMachineConfigs pnStateMachineConfig;
    NmNetworkHandleConfigs networkHandleConfig;
    CNmMachineCfg::loadNmConfig(channelConfigs, pnStateMachineConfig, networkHandleConfig);

    // Check if the configurations are loaded correctly.
    // channel configs
    EXPECT_TRUE(channelConfigs.size() == 1);
    EXPECT_TRUE(channelConfigs[0]->m_nmNodeId == 0);
    EXPECT_FALSE(channelConfigs[0]->m_hasNmNodeId);
    // partial network StateMachine configs
    EXPECT_TRUE(pnStateMachineConfig.size() == 2);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_ident == "PN1");
    EXPECT_FALSE(pnStateMachineConfig[0]->m_referenceChannelInfoList[0].m_hasNmNodeId);
    EXPECT_TRUE(pnStateMachineConfig[0]->m_referenceChannelInfoList[0].m_nmNodeId == 0);
    EXPECT_TRUE(pnStateMachineConfig[1]->m_ident == "PN2");
    EXPECT_FALSE(pnStateMachineConfig[1]->m_referenceChannelInfoList[0].m_hasNmNodeId);
    EXPECT_TRUE(pnStateMachineConfig[1]->m_referenceChannelInfoList[0].m_nmNodeId == 0);
}

void cleanup()
{
    s_configManager.~CConfigManager();
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    auto ret = RUN_ALL_TESTS();
    cleanup();
    return ret;
}