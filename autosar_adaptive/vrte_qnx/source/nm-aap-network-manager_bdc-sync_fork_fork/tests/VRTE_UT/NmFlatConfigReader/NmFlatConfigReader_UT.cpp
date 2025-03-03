#include <gtest/gtest.h>

#include <NmConfigValidator.h>
#include <NmFlatConfigReader.h>
#include <config_reader.h>
#include <fstream>

using ::testing::_;
using namespace ::testing;
using namespace nm;

std::unique_ptr<CNmConfigValidator> CNmConfigValidatorExt::m_checkValidator;

class CNmFlatConfigReader_UT : public CNmFlatConfigReader
{
public:
    CNmFlatConfigReader_UT(CMachineDesignConfig& f_machineDesign,
                            ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                            ara::core::Vector<CUdpNmClusterConfig>& f_udpNmCluster,
                            CSystemConfig& f_system,
                            ara::core::Vector<CPncMappingConfig>& f_pncMapping)
                            : CNmFlatConfigReader(f_machineDesign,
                                                    f_nmInstantiation,
                                                    f_udpNmCluster,
                                                    f_system,
                                                    f_pncMapping)
    {
    }
};

class CNmFlatConfigReaderTest : public testing::Test
{
public:
    explicit CNmFlatConfigReaderTest()
    {
    }
    virtual void SetUp()
    {
        m_machineDesign.m_pncPrepareSleepTimer = 0.0;
        m_machineDesign.m_pnResetTimer = 0.0;
        m_nmInstantiation.clear();
        m_udpNmCluster.clear();
        m_system.m_pncVectorLength = 0;
        m_system.m_pncVectorOffset = 0;
        m_pncMapping.clear();

        m_nmFlatConfigReader = std::make_shared<CNmFlatConfigReader_UT>(
            m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
        
    }
    virtual void TearDown()
    {
        nmMdVector.clear();
        nmPartialNetworkVector[0].clear();
        nmPartialNetworkVector[1].clear();
        nmVlanVector.clear();
        nmNetworkHandleVector[0].clear();
        nmNetworkHandleVector[1].clear();
        nmNetworkHandleVector[2].clear();
        nmInstantiationVector.clear();
        nmUdpNmClusterVector.clear();
        nmUdpNmNodeVector.clear();
        nmNetworkEndpointVector.clear();
        nmPhysicalChannelVector.clear();
        nmPncMappingVector.clear();
        nmSystemVector.clear();
        if(nm::CNmConfigValidatorExt::m_checkValidator){
            nm::CNmConfigValidatorExt::m_checkValidator.reset();
        }
    }

    void MachineDesignNormalExpectCall()
    {
        nmMdVector.emplace_back(nmMd);

        EXPECT_CALL(nmFb, MachineDesign()).Times(2).WillRepeatedly(Return(&nmMdVector));

        EXPECT_CALL(*nmMd.obj.get(), pncPrepareSleepTimer()).WillOnce(Return(3.0));
        EXPECT_CALL(*nmMd.obj.get(), pncPrepareSleepTimer_default()).WillOnce(Return(3.0));
        EXPECT_CALL(*nmMd.obj.get(), pnResetTimer()).WillOnce(Return(3.0));
        EXPECT_CALL(*nmMd.obj.get(), pnResetTimer_default()).WillOnce(Return(3.0));
    }

    void MachineDesignNormalExpectEQ()
    {
        EXPECT_EQ(m_machineDesign.m_pncPrepareSleepTimer, 3.0);
        EXPECT_EQ(m_machineDesign.m_pnResetTimer, 3.0);
    }

    void NmInstantiationNormalExpectCall()
    {
        nmPartialNetworkVector[0].emplace_back(nmPartialNetwork[0]);
        nmPartialNetworkVector[1].emplace_back(nmPartialNetwork[1]);
        nmVlanVector.emplace_back(nmVlan);
        nmNetworkHandleVector[0].emplace_back(nmNetworkHandle[0]);
        nmNetworkHandleVector[1].emplace_back(nmNetworkHandle[1]);
        nmNetworkHandleVector[2].emplace_back(nmNetworkHandle[2]);
        nmInstantiationVector.emplace_back(nmInstantiation[0]);
        nmInstantiationVector.emplace_back(nmInstantiation[1]);
        nmInstantiationVector.emplace_back(nmInstantiation[2]);

        EXPECT_CALL(nmFb, NmInstantiation()).Times(2).WillRepeatedly(Return(&nmInstantiationVector));

        EXPECT_CALL(*nmInstantiation[0].obj.get(), networkHandle).Times(2).WillRepeatedly(Return(&nmNetworkHandleVector[0]));
        EXPECT_CALL(*nmInstantiation[1].obj.get(), networkHandle).Times(2).WillRepeatedly(Return(&nmNetworkHandleVector[1]));
        EXPECT_CALL(*nmInstantiation[2].obj.get(), networkHandle).Times(2).WillRepeatedly(Return(&nmNetworkHandleVector[2]));

        EXPECT_CALL(*nmNetworkHandle[0].obj.get(), instanceId).WillOnce(Return(1));
        EXPECT_CALL(*nmNetworkHandle[0].obj.get(), partialNetwork).WillOnce(Return(nullptr));
        EXPECT_CALL(*nmNetworkHandle[0].obj.get(), vlan).Times(2).WillRepeatedly(Return(&nmVlanVector));
        EXPECT_CALL(*nmNetworkHandle[1].obj.get(), instanceId).WillOnce(Return(2));
        EXPECT_CALL(*nmNetworkHandle[1].obj.get(), partialNetwork).Times(2).WillRepeatedly(Return(&nmPartialNetworkVector[0]));
        EXPECT_CALL(*nmNetworkHandle[1].obj.get(), vlan).WillOnce(Return(nullptr));
        EXPECT_CALL(*nmNetworkHandle[2].obj.get(), instanceId).WillOnce(Return(3));
        EXPECT_CALL(*nmNetworkHandle[2].obj.get(), partialNetwork).Times(2).WillRepeatedly(Return(&nmPartialNetworkVector[1]));
        EXPECT_CALL(*nmNetworkHandle[2].obj.get(), vlan).WillOnce(Return(nullptr));

        nmIpAddress = "192.168.111.10";
        EXPECT_CALL(*nmVlan.obj.get(), ipv4Address).Times(4).WillRepeatedly(Return(&nmIpAddress));
        nmIdent1 = "PN1";
        EXPECT_CALL(*nmPartialNetwork[0].obj.get(), ident).Times(4).WillRepeatedly(Return(&nmIdent1));
        nmIdent2 = "PN2";
        EXPECT_CALL(*nmPartialNetwork[1].obj.get(), ident).Times(4).WillRepeatedly(Return(&nmIdent2));
    }

    void NmInstantiationNormalExpectEQ()
    {
        EXPECT_EQ(m_nmInstantiation.size(), 3);
        EXPECT_EQ(m_nmInstantiation[0].m_vlanList.size(), 1);
        EXPECT_EQ(m_nmInstantiation[0].m_partialNetworkList.size(), 0);
        EXPECT_EQ(m_nmInstantiation[0].m_serviceInstanceId, 1);
        EXPECT_EQ(m_nmInstantiation[0].m_vlanList[0].m_ipv4Address, ara::core::String("192.168.111.10"));
        EXPECT_EQ(m_nmInstantiation[1].m_vlanList.size(), 0);
        EXPECT_EQ(m_nmInstantiation[1].m_partialNetworkList.size(), 1);
        EXPECT_EQ(m_nmInstantiation[1].m_serviceInstanceId, 2);
        EXPECT_EQ(m_nmInstantiation[1].m_partialNetworkList[0].m_ident, ara::core::String("PN1"));
        EXPECT_EQ(m_nmInstantiation[2].m_vlanList.size(), 0);
        EXPECT_EQ(m_nmInstantiation[2].m_partialNetworkList.size(), 1);
        EXPECT_EQ(m_nmInstantiation[2].m_serviceInstanceId, 3);
        EXPECT_EQ(m_nmInstantiation[2].m_partialNetworkList[0].m_ident, ara::core::String("PN2"));
    }

    void UdpNmClusterNormalExpectCall()
    {
        nmUdpNmClusterVector.emplace_back(nmUdpNmCluster);
        nmUdpNmNodeVector.emplace_back(nmUdpNmNode);

        EXPECT_CALL(nmFb, UdpNmCluster).Times(2).WillRepeatedly(Return(&nmUdpNmClusterVector));

        EXPECT_CALL(*nmUdpNmCluster.obj.get(), udpNmNode).Times(2).WillRepeatedly(Return(&nmUdpNmNodeVector));

        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation).WillOnce(Return(false));
        nmMultiCastAddress = "224.244.224.245";
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), ipv4MulticastIpAddress).Times(3).WillRepeatedly(Return(&nmMultiCastAddress));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), udpPort).WillOnce(Return(7700));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmCbvPosition).WillOnce(Return(1));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmCycleTime).WillOnce(Return(0.0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmTransmissions).WillOnce(Return(0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmMsgCycleTime).WillOnce(Return(1.0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNetworkTimeout).WillOnce(Return(7.0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNidPosition).WillOnce(Return(0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmRepeatMessageTime).WillOnce(Return(10.0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataLength).WillOnce(Return(0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataOffset).WillOnce(Return(0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmWaitBusSleepTime).WillOnce(Return(3.5));

        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation_default).WillOnce(Return(false));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmCbvPosition_default).WillOnce(Return(1));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmCycleTime_default).WillOnce(Return(0.0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmTransmissions_default).WillOnce(Return(0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmMsgCycleTime_default).WillOnce(Return(1.0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNetworkTimeout_default).WillOnce(Return(1.0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNidPosition_default).WillOnce(Return(0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmRepeatMessageTime_default).WillOnce(Return(1.0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataLength_default).WillOnce(Return(0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataOffset_default).WillOnce(Return(0));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmWaitBusSleepTime_default).WillOnce(Return(1.0));

        EXPECT_CALL(*nmUdpNmNode.obj.get(), nmNodeId).WillOnce(Return(10));
        EXPECT_CALL(*nmUdpNmNode.obj.get(), allNmMessagesKeepAwake).WillOnce(Return(false));
        nmIpAddress = "192.168.111.10";
        EXPECT_CALL(*nmUdpNmNode.obj.get(), ipv4Address).Times(3).WillRepeatedly(Return(&nmIpAddress));
        EXPECT_CALL(*nmUdpNmNode.obj.get(), nmMsgCycleOffset).WillOnce(Return(0));
        EXPECT_CALL(*nmUdpNmNode.obj.get(), nmPnHandleMultipleNetworkRequests).WillOnce(Return(false));

        EXPECT_CALL(*nmUdpNmNode.obj.get(), allNmMessagesKeepAwake_default).WillOnce(Return(false));
        EXPECT_CALL(*nmUdpNmNode.obj.get(), nmMsgCycleOffset_default).WillOnce(Return(0));
        EXPECT_CALL(*nmUdpNmNode.obj.get(), nmPnHandleMultipleNetworkRequests_default).WillOnce(Return(false));
    }

    void UdpNmClusterNormalExpectEQ()
    {
        EXPECT_EQ(m_udpNmCluster.size(), 1);
        EXPECT_EQ(m_udpNmCluster[0].m_nmPncParticipation, false);
        EXPECT_EQ(m_udpNmCluster[0].m_nmCbvPosition, 1);
        EXPECT_EQ(m_udpNmCluster[0].m_nmImmediateNmCycleTime, 0.0);
        EXPECT_EQ(m_udpNmCluster[0].m_nmImmediateNmTransmissions, 0);
        EXPECT_EQ(m_udpNmCluster[0].m_nmMsgCycleTime, 1.0);
        EXPECT_EQ(m_udpNmCluster[0].m_nmNetworkTimeout, 7.0);
        EXPECT_EQ(m_udpNmCluster[0].m_nmNidPosition, 0);
        EXPECT_EQ(m_udpNmCluster[0].m_nmRepeatMessageTime, 10.0);
        EXPECT_EQ(m_udpNmCluster[0].m_nmUserDataLength, 0);
        EXPECT_EQ(m_udpNmCluster[0].m_nmUserDataOffset, 0);
        EXPECT_EQ(m_udpNmCluster[0].m_nmWaitBusSleepTime, 3.5);
        EXPECT_EQ(m_udpNmCluster[0].m_networkConfigurarionList.m_ipv4MulticastIpAddress, ara::core::String("224.244.224.245"));
        EXPECT_EQ(m_udpNmCluster[0].m_networkConfigurarionList.m_udpPort, 7700);
        EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList.size(), 1);
        EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList[0].m_nmNodeId, 10);
        EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList[0].m_allNmMessagesKeepAwake, false);
        EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList[0].m_ipv4Address, ara::core::String("192.168.111.10"));
        EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList[0].m_nmMsgCycleOffset, 0);
        EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList[0].m_nmPnHandleMultipleNetworkRequests, false);
    }

    void SystemNormalExpectCall()
    {
        nmNetworkEndpointVector.emplace_back(nmNetworkEndpoint);
        nmPhysicalChannelVector.emplace_back(nmPhysicalChannel);
        nmPncMappingVector.emplace_back(nmPncMapping[0]);
        nmPncMappingVector.emplace_back(nmPncMapping[1]);
        nmSystemVector.emplace_back(nmSystem);

        EXPECT_CALL(nmFb, System).Times(2).WillRepeatedly(Return(&nmSystemVector));

        EXPECT_CALL(*nmSystem.obj.get(), pncMapping).Times(2).WillRepeatedly(Return(&nmPncMappingVector));

        EXPECT_CALL(*nmSystem.obj.get(), pncVectorLength).WillOnce(Return(0));
        EXPECT_CALL(*nmSystem.obj.get(), pncVectorOffset).WillOnce(Return(0));
        EXPECT_CALL(*nmSystem.obj.get(), pncVectorLength_default).WillOnce(Return(0));
        EXPECT_CALL(*nmSystem.obj.get(), pncVectorOffset_default).WillOnce(Return(0));

        EXPECT_CALL(*nmPncMapping[0].obj.get(), physicalChannel).Times(2).WillRepeatedly(Return(&nmPhysicalChannelVector));
        nmIdent1 = "PN1";
        EXPECT_CALL(*nmPncMapping[0].obj.get(), ident).Times(3).WillRepeatedly(Return(&nmIdent1));
        EXPECT_CALL(*nmPncMapping[0].obj.get(), pncIdentifier).WillOnce(Return(16));
        EXPECT_CALL(*nmPncMapping[1].obj.get(), physicalChannel).Times(2).WillRepeatedly(Return(&nmPhysicalChannelVector));
        nmIdent2 = "PN2";
        EXPECT_CALL(*nmPncMapping[1].obj.get(), ident).Times(3).WillRepeatedly(Return(&nmIdent2));
        EXPECT_CALL(*nmPncMapping[1].obj.get(), pncIdentifier).WillOnce(Return(17));

        EXPECT_CALL(*nmPhysicalChannel.obj.get(), networkEndpoint).Times(4).WillRepeatedly(Return(&nmNetworkEndpointVector));
        nmIpAddress = "192.168.111.10";
        EXPECT_CALL(*nmNetworkEndpoint.obj.get(), ipv4Address).Times(6).WillRepeatedly(Return(&nmIpAddress));
    }

    void SystemNormalExpectEQ()
    {
        EXPECT_EQ(m_system.m_pncVectorLength, 0);
        EXPECT_EQ(m_system.m_pncVectorOffset, 0);

        EXPECT_EQ(m_pncMapping.size(), 2);
        EXPECT_EQ(m_pncMapping[0].m_ident, ara::core::String("PN1"));
        EXPECT_EQ(m_pncMapping[0].m_pncIdentifier, 16);
        EXPECT_EQ(m_pncMapping[0].m_physicalChannelList.size(), 1);
        EXPECT_EQ(m_pncMapping[0].m_physicalChannelList[0].m_networkEndpointList.size(), 1);
        EXPECT_EQ(m_pncMapping[0].m_physicalChannelList[0].m_networkEndpointList[0].m_ipv4Address, ara::core::String("192.168.111.10"));
        EXPECT_EQ(m_pncMapping[1].m_ident, ara::core::String("PN2"));
        EXPECT_EQ(m_pncMapping[1].m_pncIdentifier, 17);
        EXPECT_EQ(m_pncMapping[1].m_physicalChannelList.size(), 1);
        EXPECT_EQ(m_pncMapping[1].m_physicalChannelList[0].m_networkEndpointList.size(), 1);
        EXPECT_EQ(m_pncMapping[1].m_physicalChannelList[0].m_networkEndpointList[0].m_ipv4Address, ara::core::String("192.168.111.10"));
    }

    void CheckValidatorOnCall()
    {
        if(!nm::CNmConfigValidatorExt::m_checkValidator)
        {
            nm::CNmConfigValidatorExt::m_checkValidator = std::make_unique<nm::CNmConfigValidator>();
        }
        ON_CALL(Validator(), checkValidation(_, A<uint32_t>())).WillByDefault(Return(true));
        ON_CALL(Validator(), checkValidation(_, A<int32_t>())).WillByDefault(Return(true));
        ON_CALL(Validator(), checkValidation(_, A<double>())).WillByDefault(Return(true));
        ON_CALL(Validator(), checkValidation(_, A<const ara::core::String&>())).WillByDefault(Return(true));
        ON_CALL(Validator(), checkValidation(_, A<bool>())).WillByDefault(Return(true));
        ON_CALL(Validator(), checkValidation(_,_,_,_,_)).WillByDefault(Return(true));

        EXPECT_CALL(Validator(), checkValidation(_, A<uint32_t>())).Times(AtLeast(0));
        EXPECT_CALL(Validator(), checkValidation(_, A<int32_t>())).Times(AtLeast(0));
        EXPECT_CALL(Validator(), checkValidation(_, A<double>())).Times(AtLeast(0));
        EXPECT_CALL(Validator(), checkValidation(_, A<const ara::core::String&>())).Times(AtLeast(0));
        EXPECT_CALL(Validator(), checkValidation(_, A<bool>())).Times(AtLeast(0));
    }
    inline nm::CNmConfigValidator& Validator() { return *nm::CNmConfigValidatorExt::m_checkValidator.get(); }

    std::shared_ptr<CNmFlatConfigReader_UT> m_nmFlatConfigReader;
    CMachineDesignConfig m_machineDesign;
    ara::core::Vector<CNmInstantiationConfig> m_nmInstantiation;
    ara::core::Vector<CUdpNmClusterConfig> m_udpNmCluster;
    CSystemConfig m_system;
    ara::core::Vector<CPncMappingConfig> m_pncMapping;

    // string pointers
    flatbuffers::String nmIpAddress;
    flatbuffers::String nmMultiCastAddress;
    flatbuffers::String nmIdent1;
    flatbuffers::String nmIdent2;
    // Error String
    ara::core::String nmErrorStr{"ERROR"};

    // Root
    NMFlatBuffer::NMEcuCfg nmFb;

    // MachineDesign
    flatbuffers::Offset<NMFlatBuffer::MachineDesign> nmMd;
    flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::MachineDesign>> nmMdVector;

    // NmInstantiation
    flatbuffers::Offset<NMFlatBuffer::PartialNetwork> nmPartialNetwork[2];
    flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::PartialNetwork>> nmPartialNetworkVector[2];

    flatbuffers::Offset<NMFlatBuffer::Vlan> nmVlan;
    flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::Vlan>> nmVlanVector;

    flatbuffers::Offset<NMFlatBuffer::NmNetworkHandle> nmNetworkHandle[3];
    flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::NmNetworkHandle>> nmNetworkHandleVector[3];

    flatbuffers::Offset<NMFlatBuffer::NmInstantiation> nmInstantiation[3];
    flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::NmInstantiation>> nmInstantiationVector;

    // UdpNmCluster
    flatbuffers::Offset<NMFlatBuffer::UdpNmCluster> nmUdpNmCluster;
    flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::UdpNmCluster>> nmUdpNmClusterVector;

    flatbuffers::Offset<NMFlatBuffer::UdpNmNode> nmUdpNmNode;
    flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::UdpNmNode>> nmUdpNmNodeVector;

    // System
    flatbuffers::Offset<NMFlatBuffer::NetworkEndpoint> nmNetworkEndpoint;
    flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::NetworkEndpoint>> nmNetworkEndpointVector;

    flatbuffers::Offset<NMFlatBuffer::PhysicalChannel> nmPhysicalChannel;
    flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::PhysicalChannel>> nmPhysicalChannelVector;

    flatbuffers::Offset<NMFlatBuffer::PncMapping> nmPncMapping[2];
    flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::PncMapping>> nmPncMappingVector;

    flatbuffers::Offset<NMFlatBuffer::System> nmSystem;
    flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::System>> nmSystemVector;
};

TEST_F(CNmFlatConfigReaderTest, collectNmConfig_ReturnTrueWithAllOk)
{
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();
    UdpNmClusterNormalExpectCall();
    SystemNormalExpectCall();

    // Call target
    EXPECT_TRUE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    UdpNmClusterNormalExpectEQ();
    SystemNormalExpectEQ();
}

TEST_F(CNmFlatConfigReaderTest, collectNmConfig_ReturnFalseNmFbIsNullptr)
{
    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(nullptr));

    EXPECT_EQ(m_machineDesign.m_pncPrepareSleepTimer, 0.0);
    EXPECT_EQ(m_machineDesign.m_pnResetTimer, 0.0);
}

TEST_F(CNmFlatConfigReaderTest, collectNmConfig_collectMachineDesignReturnFalse)
{
    EXPECT_CALL(nmFb, MachineDesign()).WillOnce(Return(nullptr));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    EXPECT_EQ(m_machineDesign.m_pncPrepareSleepTimer, 0.0);
    EXPECT_EQ(m_machineDesign.m_pnResetTimer, 0.0);
}

TEST_F(CNmFlatConfigReaderTest, collectNmConfig_collectNmInstantiationReturnFalse)
{
    MachineDesignNormalExpectCall();
    EXPECT_CALL(nmFb, NmInstantiation()).WillOnce(Return(nullptr));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    EXPECT_EQ(m_nmInstantiation.size(), 0);
}

TEST_F(CNmFlatConfigReaderTest, collectNmConfig_collectUdpNmClusterReturnFalse)
{
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();
    EXPECT_CALL(nmFb, UdpNmCluster()).WillOnce(Return(nullptr));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    EXPECT_EQ(m_udpNmCluster.size(), 0);
}

TEST_F(CNmFlatConfigReaderTest, collectNmConfig_collectSystemReturnFalse)
{
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();
    UdpNmClusterNormalExpectCall();

    // System
    nmPncMappingVector.emplace_back(nmPncMapping[0]);
    nmSystemVector.emplace_back(nmSystem);

    EXPECT_CALL(nmFb, System).Times(2).WillRepeatedly(Return(&nmSystemVector));

    EXPECT_CALL(*nmSystem.obj.get(), pncMapping).Times(2).WillRepeatedly(Return(&nmPncMappingVector));

    EXPECT_CALL(*nmSystem.obj.get(), pncVectorLength).WillOnce(Return(1));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorOffset).WillOnce(Return(2));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorLength_default).WillOnce(Return(0));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorOffset_default).WillOnce(Return(0));

    EXPECT_CALL(*nmPncMapping[0].obj.get(), ident).WillOnce(Return(nullptr));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    UdpNmClusterNormalExpectEQ();
    EXPECT_EQ(m_system.m_pncVectorLength, 1);
    EXPECT_EQ(m_system.m_pncVectorOffset, 2);

    EXPECT_EQ(m_pncMapping.size(), 1);
    EXPECT_EQ(m_pncMapping[0].m_ident, ara::core::String(""));
    EXPECT_EQ(m_pncMapping[0].m_pncIdentifier, 0);
    EXPECT_EQ(m_pncMapping[0].m_physicalChannelList.size(), 0);
}

TEST_F(CNmFlatConfigReaderTest, collectNmInstantiation_networkHandleIncludesNullptrAndInvalidInstanceId)
{
    CheckValidatorOnCall();
    MachineDesignNormalExpectCall();

    nmNetworkHandleVector[1].emplace_back(nmNetworkHandle[1]);
    nmInstantiationVector.emplace_back(nmInstantiation[0]);
    nmInstantiationVector.emplace_back(nmInstantiation[1]);

    EXPECT_CALL(nmFb, NmInstantiation()).Times(2).WillRepeatedly(Return(&nmInstantiationVector));

    EXPECT_CALL(*nmInstantiation[0].obj.get(), networkHandle).WillOnce(Return(nullptr));
    EXPECT_CALL(*nmInstantiation[1].obj.get(), networkHandle).Times(2).WillRepeatedly(Return(&nmNetworkHandleVector[1]));
    EXPECT_CALL(*nmNetworkHandle[1].obj.get(), instanceId).WillOnce(Return(2));

    // CheckValidation
    EXPECT_CALL(Validator(), checkValidation(TypedEq<const ara::core::String&>(ara::core::String(CFG_SERVICE_INSTANCE_ID)),
                                             TypedEq<uint32_t>(2))).WillOnce(Return(false));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    EXPECT_EQ(m_nmInstantiation.size(), 1);
    EXPECT_EQ(m_nmInstantiation[0].m_vlanList.size(), 0);
    EXPECT_EQ(m_nmInstantiation[0].m_partialNetworkList.size(), 0);
    EXPECT_EQ(m_nmInstantiation[0].m_serviceInstanceId, 0);
}

TEST_F(CNmFlatConfigReaderTest, collectNmInstantiation_nullAndInvalidIdent)
{
    CheckValidatorOnCall();
    MachineDesignNormalExpectCall();

    nmPartialNetworkVector[0].emplace_back(nmPartialNetwork[0]);
    nmPartialNetworkVector[0].emplace_back(nmPartialNetwork[0]);
    nmNetworkHandleVector[0].emplace_back(nmNetworkHandle[0]);
    nmInstantiationVector.emplace_back(nmInstantiation[0]);

    EXPECT_CALL(nmFb, NmInstantiation()).Times(2).WillRepeatedly(Return(&nmInstantiationVector));

    EXPECT_CALL(*nmInstantiation[0].obj.get(), networkHandle).Times(2).WillRepeatedly(Return(&nmNetworkHandleVector[0]));

    EXPECT_CALL(*nmNetworkHandle[0].obj.get(), instanceId).WillOnce(Return(1));
    EXPECT_CALL(*nmNetworkHandle[0].obj.get(), partialNetwork).Times(2).WillRepeatedly(Return(&nmPartialNetworkVector[0]));

    EXPECT_CALL(*nmPartialNetwork[0].obj.get(), ident).Times(4).WillOnce(Return(nullptr))
                                                                .WillRepeatedly(Return(&nmErrorStr));

    // CheckValidation
    EXPECT_CALL(Validator(), checkValidation(TypedEq<const ara::core::String&>(ara::core::String(CFG_PARTIAL_NETWORK_IDENT)),
                                             TypedEq<const ara::core::String&>(nmErrorStr))).WillOnce(Return(false));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    EXPECT_EQ(m_nmInstantiation.size(), 1);
    EXPECT_EQ(m_nmInstantiation[0].m_vlanList.size(), 0);
    EXPECT_EQ(m_nmInstantiation[0].m_partialNetworkList.size(), 0);
    EXPECT_EQ(m_nmInstantiation[0].m_serviceInstanceId, 1);
}

TEST_F(CNmFlatConfigReaderTest, collectNmInstantiation_nullAndInvalidIpv4Address)
{
    CheckValidatorOnCall();
    MachineDesignNormalExpectCall();

    nmVlanVector.emplace_back(nmVlan);
    nmVlanVector.emplace_back(nmVlan);
    nmNetworkHandleVector[0].emplace_back(nmNetworkHandle[0]);
    nmInstantiationVector.emplace_back(nmInstantiation[0]);

    EXPECT_CALL(nmFb, NmInstantiation()).Times(2).WillRepeatedly(Return(&nmInstantiationVector));

    EXPECT_CALL(*nmInstantiation[0].obj.get(), networkHandle).Times(2).WillRepeatedly(Return(&nmNetworkHandleVector[0]));

    EXPECT_CALL(*nmNetworkHandle[0].obj.get(), instanceId).WillOnce(Return(1));
    EXPECT_CALL(*nmNetworkHandle[0].obj.get(), partialNetwork).WillOnce(Return(nullptr));
    EXPECT_CALL(*nmNetworkHandle[0].obj.get(), vlan).Times(2).WillRepeatedly(Return(&nmVlanVector));

    EXPECT_CALL(*nmVlan.obj.get(), ipv4Address).Times(4).WillOnce(Return(nullptr))
                                                        .WillRepeatedly(Return(&nmErrorStr));

    // CheckValidation
    EXPECT_CALL(Validator(), checkValidation(TypedEq<const ara::core::String&>(ara::core::String(CFG_VLAN_IPV4_ADDRESS)),
                                             TypedEq<const ara::core::String&>(nmErrorStr))).WillOnce(Return(false));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    EXPECT_EQ(m_nmInstantiation.size(), 1);
    EXPECT_EQ(m_nmInstantiation[0].m_vlanList.size(), 0);
    EXPECT_EQ(m_nmInstantiation[0].m_partialNetworkList.size(), 0);
    EXPECT_EQ(m_nmInstantiation[0].m_serviceInstanceId, 1);
}

TEST_F(CNmFlatConfigReaderTest, collectUdpNmCluster_ipv4MulticastIpAddressIsNull)
{
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();

    nmUdpNmClusterVector.emplace_back(nmUdpNmCluster);

    EXPECT_CALL(nmFb, UdpNmCluster).Times(2).WillRepeatedly(Return(&nmUdpNmClusterVector));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation).WillOnce(Return(false));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), ipv4MulticastIpAddress).WillOnce(Return(nullptr));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation_default).WillOnce(Return(false));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    EXPECT_EQ(m_udpNmCluster.size(), 1);
    EXPECT_EQ(m_udpNmCluster[0].m_nmPncParticipation, false);
    EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList.size(), 0);
}

TEST_F(CNmFlatConfigReaderTest, collectUdpNmCluster_ipv4MulticastIpAddressIsInvalid)
{
    CheckValidatorOnCall();
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();

    nmUdpNmClusterVector.emplace_back(nmUdpNmCluster);

    EXPECT_CALL(nmFb, UdpNmCluster).Times(2).WillRepeatedly(Return(&nmUdpNmClusterVector));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation).WillOnce(Return(false));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), ipv4MulticastIpAddress).Times(3).WillRepeatedly(Return(&nmErrorStr));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation_default).WillOnce(Return(false));

    // CheckValidation
    EXPECT_CALL(Validator(), checkValidation(TypedEq<const ara::core::String&>(ara::core::String(CFG_MULTICAST_ADDRESS)),
                                             TypedEq<const ara::core::String&>(nmErrorStr))).WillOnce(Return(false));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    EXPECT_EQ(m_udpNmCluster.size(), 1);
    EXPECT_EQ(m_udpNmCluster[0].m_nmPncParticipation, false);
    EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList.size(), 0);
}

TEST_F(CNmFlatConfigReaderTest, collectUdpNmCluster_ipv4MulticastPortIsInvalid)
{
    CheckValidatorOnCall();
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();

    nmUdpNmClusterVector.emplace_back(nmUdpNmCluster);

    EXPECT_CALL(nmFb, UdpNmCluster).Times(2).WillRepeatedly(Return(&nmUdpNmClusterVector));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation).WillOnce(Return(false));
    nmMultiCastAddress = "224.244.224.245";
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), ipv4MulticastIpAddress).Times(3).WillRepeatedly(Return(&nmMultiCastAddress));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), udpPort).WillOnce(Return(7700));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation_default).WillOnce(Return(false));

    // CheckValidation
    EXPECT_CALL(Validator(), checkValidation(TypedEq<const ara::core::String&>(ara::core::String(CFG_MULTICAST_PORT)),
                                             TypedEq<uint32_t>(7700))).WillOnce(Return(false));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    EXPECT_EQ(m_udpNmCluster.size(), 1);
    EXPECT_EQ(m_udpNmCluster[0].m_nmPncParticipation, false);
    EXPECT_EQ(m_udpNmCluster[0].m_networkConfigurarionList.m_ipv4MulticastIpAddress, ara::core::String("224.244.224.245"));
    EXPECT_EQ(m_udpNmCluster[0].m_networkConfigurarionList.m_udpPort, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList.size(), 0);
}

TEST_F(CNmFlatConfigReaderTest, collectUdpNmCluster_udpNmNodeIsNull)
{
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();

    nmUdpNmClusterVector.emplace_back(nmUdpNmCluster);

    EXPECT_CALL(nmFb, UdpNmCluster).Times(2).WillRepeatedly(Return(&nmUdpNmClusterVector));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), udpNmNode).WillOnce(Return(nullptr));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation).WillOnce(Return(false));
    nmMultiCastAddress = "224.244.224.245";
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), ipv4MulticastIpAddress).Times(3).WillRepeatedly(Return(&nmMultiCastAddress));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), udpPort).WillOnce(Return(7700));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmCbvPosition).WillOnce(Return(1));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmCycleTime).WillOnce(Return(0.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmTransmissions).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmMsgCycleTime).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNetworkTimeout).WillOnce(Return(7.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNidPosition).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmRepeatMessageTime).WillOnce(Return(10.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataLength).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataOffset).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmWaitBusSleepTime).WillOnce(Return(3.5));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation_default).WillOnce(Return(false));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmCbvPosition_default).WillOnce(Return(1));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmCycleTime_default).WillOnce(Return(0.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmTransmissions_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmMsgCycleTime_default).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNetworkTimeout_default).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNidPosition_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmRepeatMessageTime_default).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataLength_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataOffset_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmWaitBusSleepTime_default).WillOnce(Return(1.0));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    EXPECT_EQ(m_udpNmCluster.size(), 1);
    EXPECT_EQ(m_udpNmCluster[0].m_nmPncParticipation, false);
    EXPECT_EQ(m_udpNmCluster[0].m_nmCbvPosition, 1);
    EXPECT_EQ(m_udpNmCluster[0].m_nmImmediateNmCycleTime, 0.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmImmediateNmTransmissions, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmMsgCycleTime, 1.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmNetworkTimeout, 7.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmNidPosition, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmRepeatMessageTime, 10.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmUserDataLength, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmUserDataOffset, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmWaitBusSleepTime, 3.5);
    EXPECT_EQ(m_udpNmCluster[0].m_networkConfigurarionList.m_ipv4MulticastIpAddress, ara::core::String("224.244.224.245"));
    EXPECT_EQ(m_udpNmCluster[0].m_networkConfigurarionList.m_udpPort, 7700);
    EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList.size(), 0);
}

TEST_F(CNmFlatConfigReaderTest, collectUdpNmCluster_nmNodeIdIsInvalid)
{
    CheckValidatorOnCall();
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();

    nmUdpNmClusterVector.emplace_back(nmUdpNmCluster);
    nmUdpNmNodeVector.emplace_back(nmUdpNmNode);

    EXPECT_CALL(nmFb, UdpNmCluster).Times(2).WillRepeatedly(Return(&nmUdpNmClusterVector));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), udpNmNode).Times(2).WillRepeatedly(Return(&nmUdpNmNodeVector));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation).WillOnce(Return(false));
    nmMultiCastAddress = "224.244.224.245";
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), ipv4MulticastIpAddress).Times(3).WillRepeatedly(Return(&nmMultiCastAddress));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), udpPort).WillOnce(Return(7700));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmCbvPosition).WillOnce(Return(1));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmCycleTime).WillOnce(Return(0.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmTransmissions).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmMsgCycleTime).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNetworkTimeout).WillOnce(Return(7.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNidPosition).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmRepeatMessageTime).WillOnce(Return(10.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataLength).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataOffset).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmWaitBusSleepTime).WillOnce(Return(3.5));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation_default).WillOnce(Return(false));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmCbvPosition_default).WillOnce(Return(1));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmCycleTime_default).WillOnce(Return(0.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmTransmissions_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmMsgCycleTime_default).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNetworkTimeout_default).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNidPosition_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmRepeatMessageTime_default).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataLength_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataOffset_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmWaitBusSleepTime_default).WillOnce(Return(1.0));

    EXPECT_CALL(*nmUdpNmNode.obj.get(), nmNodeId).WillOnce(Return(10));

    // CheckValidation
    EXPECT_CALL(Validator(), checkValidation(TypedEq<const ara::core::String&>(ara::core::String(CFG_NODE_ID)),
                                             TypedEq<int32_t>(10))).WillOnce(Return(false));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    EXPECT_EQ(m_udpNmCluster.size(), 1);
    EXPECT_EQ(m_udpNmCluster[0].m_nmPncParticipation, false);
    EXPECT_EQ(m_udpNmCluster[0].m_nmCbvPosition, 1);
    EXPECT_EQ(m_udpNmCluster[0].m_nmImmediateNmCycleTime, 0.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmImmediateNmTransmissions, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmMsgCycleTime, 1.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmNetworkTimeout, 7.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmNidPosition, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmRepeatMessageTime, 10.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmUserDataLength, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmUserDataOffset, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmWaitBusSleepTime, 3.5);
    EXPECT_EQ(m_udpNmCluster[0].m_networkConfigurarionList.m_ipv4MulticastIpAddress, ara::core::String("224.244.224.245"));
    EXPECT_EQ(m_udpNmCluster[0].m_networkConfigurarionList.m_udpPort, 7700);
    EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList.size(), 1);
    EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList[0].m_nmNodeId, 0);
}

TEST_F(CNmFlatConfigReaderTest, collectUdpNmCluster_ipv4AddressIsNull)
{
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();

    nmUdpNmClusterVector.emplace_back(nmUdpNmCluster);
    nmUdpNmNodeVector.emplace_back(nmUdpNmNode);

    EXPECT_CALL(nmFb, UdpNmCluster).Times(2).WillRepeatedly(Return(&nmUdpNmClusterVector));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), udpNmNode).Times(2).WillRepeatedly(Return(&nmUdpNmNodeVector));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation).WillOnce(Return(false));
    nmMultiCastAddress = "224.244.224.245";
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), ipv4MulticastIpAddress).Times(3).WillRepeatedly(Return(&nmMultiCastAddress));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), udpPort).WillOnce(Return(7700));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmCbvPosition).WillOnce(Return(1));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmCycleTime).WillOnce(Return(0.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmTransmissions).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmMsgCycleTime).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNetworkTimeout).WillOnce(Return(7.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNidPosition).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmRepeatMessageTime).WillOnce(Return(10.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataLength).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataOffset).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmWaitBusSleepTime).WillOnce(Return(3.5));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation_default).WillOnce(Return(false));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmCbvPosition_default).WillOnce(Return(1));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmCycleTime_default).WillOnce(Return(0.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmTransmissions_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmMsgCycleTime_default).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNetworkTimeout_default).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNidPosition_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmRepeatMessageTime_default).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataLength_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataOffset_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmWaitBusSleepTime_default).WillOnce(Return(1.0));

    EXPECT_CALL(*nmUdpNmNode.obj.get(), nmNodeId).WillOnce(Return(10));
    EXPECT_CALL(*nmUdpNmNode.obj.get(), allNmMessagesKeepAwake).WillOnce(Return(false));
    EXPECT_CALL(*nmUdpNmNode.obj.get(), ipv4Address).WillOnce(Return(nullptr));

    EXPECT_CALL(*nmUdpNmNode.obj.get(), allNmMessagesKeepAwake_default).WillOnce(Return(false));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    EXPECT_EQ(m_udpNmCluster.size(), 1);
    EXPECT_EQ(m_udpNmCluster[0].m_nmPncParticipation, false);
    EXPECT_EQ(m_udpNmCluster[0].m_nmCbvPosition, 1);
    EXPECT_EQ(m_udpNmCluster[0].m_nmImmediateNmCycleTime, 0.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmImmediateNmTransmissions, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmMsgCycleTime, 1.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmNetworkTimeout, 7.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmNidPosition, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmRepeatMessageTime, 10.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmUserDataLength, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmUserDataOffset, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmWaitBusSleepTime, 3.5);
    EXPECT_EQ(m_udpNmCluster[0].m_networkConfigurarionList.m_ipv4MulticastIpAddress, ara::core::String("224.244.224.245"));
    EXPECT_EQ(m_udpNmCluster[0].m_networkConfigurarionList.m_udpPort, 7700);
    EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList.size(), 1);
    EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList[0].m_nmNodeId, 10);
    EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList[0].m_allNmMessagesKeepAwake, false);
    EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList[0].m_ipv4Address, ara::core::String(""));
}

TEST_F(CNmFlatConfigReaderTest, collectUdpNmCluster_ipv4AddressIsInvalid)
{
    CheckValidatorOnCall();
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();

    nmUdpNmClusterVector.emplace_back(nmUdpNmCluster);
    nmUdpNmNodeVector.emplace_back(nmUdpNmNode);

    EXPECT_CALL(nmFb, UdpNmCluster).Times(2).WillRepeatedly(Return(&nmUdpNmClusterVector));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), udpNmNode).Times(2).WillRepeatedly(Return(&nmUdpNmNodeVector));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation).WillOnce(Return(false));
    nmMultiCastAddress = "224.244.224.245";
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), ipv4MulticastIpAddress).Times(3).WillRepeatedly(Return(&nmMultiCastAddress));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), udpPort).WillOnce(Return(7700));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmCbvPosition).WillOnce(Return(1));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmCycleTime).WillOnce(Return(0.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmTransmissions).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmMsgCycleTime).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNetworkTimeout).WillOnce(Return(7.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNidPosition).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmRepeatMessageTime).WillOnce(Return(10.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataLength).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataOffset).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmWaitBusSleepTime).WillOnce(Return(3.5));

    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation_default).WillOnce(Return(false));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmCbvPosition_default).WillOnce(Return(1));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmCycleTime_default).WillOnce(Return(0.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmTransmissions_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmMsgCycleTime_default).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNetworkTimeout_default).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmNidPosition_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmRepeatMessageTime_default).WillOnce(Return(1.0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataLength_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmUserDataOffset_default).WillOnce(Return(0));
    EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmWaitBusSleepTime_default).WillOnce(Return(1.0));

    EXPECT_CALL(*nmUdpNmNode.obj.get(), nmNodeId).WillOnce(Return(10));
    EXPECT_CALL(*nmUdpNmNode.obj.get(), allNmMessagesKeepAwake).WillOnce(Return(false));
    EXPECT_CALL(*nmUdpNmNode.obj.get(), ipv4Address).Times(3).WillRepeatedly(Return(&nmErrorStr));

    EXPECT_CALL(*nmUdpNmNode.obj.get(), allNmMessagesKeepAwake_default).WillOnce(Return(false));

    // CheckValidation
    EXPECT_CALL(Validator(), checkValidation(TypedEq<const ara::core::String&>(ara::core::String(CFG_CONNECTOR_IPV4_ADDRESS)),
                                             TypedEq<const ara::core::String&>(nmErrorStr))).WillOnce(Return(false));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    EXPECT_EQ(m_udpNmCluster.size(), 1);
    EXPECT_EQ(m_udpNmCluster[0].m_nmPncParticipation, false);
    EXPECT_EQ(m_udpNmCluster[0].m_nmCbvPosition, 1);
    EXPECT_EQ(m_udpNmCluster[0].m_nmImmediateNmCycleTime, 0.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmImmediateNmTransmissions, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmMsgCycleTime, 1.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmNetworkTimeout, 7.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmNidPosition, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmRepeatMessageTime, 10.0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmUserDataLength, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmUserDataOffset, 0);
    EXPECT_EQ(m_udpNmCluster[0].m_nmWaitBusSleepTime, 3.5);
    EXPECT_EQ(m_udpNmCluster[0].m_networkConfigurarionList.m_ipv4MulticastIpAddress, ara::core::String("224.244.224.245"));
    EXPECT_EQ(m_udpNmCluster[0].m_networkConfigurarionList.m_udpPort, 7700);
    EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList.size(), 1);
    EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList[0].m_nmNodeId, 10);
    EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList[0].m_allNmMessagesKeepAwake, false);
    EXPECT_EQ(m_udpNmCluster[0].m_udpNmNodeList[0].m_ipv4Address, ara::core::String(""));
}

TEST_F(CNmFlatConfigReaderTest, collectSystem_isNull)
{
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();
    UdpNmClusterNormalExpectCall();

    // System
    nmPncMappingVector.emplace_back(nmPncMapping[0]);
    nmSystemVector.emplace_back(nmSystem);

    EXPECT_CALL(nmFb, System).WillOnce(Return(nullptr));

    // Call target
    EXPECT_TRUE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    UdpNmClusterNormalExpectEQ();
}

TEST_F(CNmFlatConfigReaderTest, collectSystem_identIsInvalid)
{
    CheckValidatorOnCall();
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();
    UdpNmClusterNormalExpectCall();

    // System
    nmPncMappingVector.emplace_back(nmPncMapping[0]);
    nmSystemVector.emplace_back(nmSystem);
    nmSystemVector.emplace_back(nmSystem);

    EXPECT_CALL(nmFb, System).Times(2).WillRepeatedly(Return(&nmSystemVector));

    EXPECT_CALL(*nmSystem.obj.get(), pncMapping).Times(3).WillOnce(Return(nullptr)).WillRepeatedly(Return(&nmPncMappingVector));

    EXPECT_CALL(*nmSystem.obj.get(), pncVectorLength).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorOffset).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorLength_default).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorOffset_default).Times(2).WillRepeatedly(Return(0));

    EXPECT_CALL(*nmPncMapping[0].obj.get(), ident).Times(3).WillRepeatedly(Return(&nmErrorStr));

    // CheckValidation
    EXPECT_CALL(Validator(), checkValidation(TypedEq<const ara::core::String&>(ara::core::String(CFG_PNC_MAPPING_IDENT)),
                                             TypedEq<const ara::core::String&>(nmErrorStr))).WillOnce(Return(false));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    UdpNmClusterNormalExpectEQ();
    EXPECT_EQ(m_system.m_pncVectorLength, 0);
    EXPECT_EQ(m_system.m_pncVectorOffset, 0);

    EXPECT_EQ(m_pncMapping.size(), 1);
    EXPECT_EQ(m_pncMapping[0].m_ident, ara::core::String(""));
    EXPECT_EQ(m_pncMapping[0].m_pncIdentifier, 0);
    EXPECT_EQ(m_pncMapping[0].m_physicalChannelList.size(), 0);
}

TEST_F(CNmFlatConfigReaderTest, collectSystem_pncIdentifierIsInvalid)
{
    CheckValidatorOnCall();
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();
    UdpNmClusterNormalExpectCall();

    // System
    nmPncMappingVector.emplace_back(nmPncMapping[0]);
    nmSystemVector.emplace_back(nmSystem);

    EXPECT_CALL(nmFb, System).Times(2).WillRepeatedly(Return(&nmSystemVector));

    EXPECT_CALL(*nmSystem.obj.get(), pncMapping).Times(2).WillRepeatedly(Return(&nmPncMappingVector));

    EXPECT_CALL(*nmSystem.obj.get(), pncVectorLength).WillOnce(Return(0));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorOffset).WillOnce(Return(0));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorLength_default).WillOnce(Return(0));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorOffset_default).WillOnce(Return(0));

    nmIdent1 = "PN1";
    EXPECT_CALL(*nmPncMapping[0].obj.get(), ident).Times(3).WillRepeatedly(Return(&nmIdent1));
    EXPECT_CALL(*nmPncMapping[0].obj.get(), pncIdentifier).WillOnce(Return(16));

    // CheckValidation
    EXPECT_CALL(Validator(), checkValidation(TypedEq<const ara::core::String&>(ara::core::String(CFG_PNC_IDENTIFIER)),
                                             TypedEq<uint32_t>(16))).WillOnce(Return(false));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    UdpNmClusterNormalExpectEQ();
    EXPECT_EQ(m_system.m_pncVectorLength, 0);
    EXPECT_EQ(m_system.m_pncVectorOffset, 0);

    EXPECT_EQ(m_pncMapping.size(), 1);
    EXPECT_EQ(m_pncMapping[0].m_ident, ara::core::String("PN1"));
    EXPECT_EQ(m_pncMapping[0].m_pncIdentifier, 0);
    EXPECT_EQ(m_pncMapping[0].m_physicalChannelList.size(), 0);
}

TEST_F(CNmFlatConfigReaderTest, collectSystem_ipv4AddressIsNull)
{
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();
    UdpNmClusterNormalExpectCall();

    // System
    nmNetworkEndpointVector.emplace_back(nmNetworkEndpoint);
    nmPhysicalChannelVector.emplace_back(nmPhysicalChannel);
    nmPhysicalChannelVector.emplace_back(nmPhysicalChannel);
    nmPncMappingVector.emplace_back(nmPncMapping[0]);
    nmPncMappingVector.emplace_back(nmPncMapping[1]);
    nmSystemVector.emplace_back(nmSystem);

    EXPECT_CALL(nmFb, System).Times(2).WillRepeatedly(Return(&nmSystemVector));

    EXPECT_CALL(*nmSystem.obj.get(), pncMapping).Times(2).WillRepeatedly(Return(&nmPncMappingVector));

    EXPECT_CALL(*nmSystem.obj.get(), pncVectorLength).WillOnce(Return(0));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorOffset).WillOnce(Return(0));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorLength_default).WillOnce(Return(0));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorOffset_default).WillOnce(Return(0));

    EXPECT_CALL(*nmPncMapping[0].obj.get(), physicalChannel).WillOnce(Return(nullptr));
    nmIdent1 = "PN1";
    EXPECT_CALL(*nmPncMapping[0].obj.get(), ident).Times(3).WillRepeatedly(Return(&nmIdent1));
    EXPECT_CALL(*nmPncMapping[0].obj.get(), pncIdentifier).WillOnce(Return(16));
    EXPECT_CALL(*nmPncMapping[1].obj.get(), physicalChannel).Times(2).WillRepeatedly(Return(&nmPhysicalChannelVector));
    nmIdent2 = "PN2";
    EXPECT_CALL(*nmPncMapping[1].obj.get(), ident).Times(3).WillRepeatedly(Return(&nmIdent2));
    EXPECT_CALL(*nmPncMapping[1].obj.get(), pncIdentifier).WillOnce(Return(17));

    EXPECT_CALL(*nmPhysicalChannel.obj.get(), networkEndpoint).Times(3)
                                                                .WillOnce(Return(nullptr))
                                                                .WillRepeatedly(Return(&nmNetworkEndpointVector));
    EXPECT_CALL(*nmNetworkEndpoint.obj.get(), ipv4Address).WillOnce(Return(nullptr));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    UdpNmClusterNormalExpectEQ();
    EXPECT_EQ(m_system.m_pncVectorLength, 0);
    EXPECT_EQ(m_system.m_pncVectorOffset, 0);

    EXPECT_EQ(m_pncMapping.size(), 2);
    EXPECT_EQ(m_pncMapping[0].m_ident, ara::core::String("PN1"));
    EXPECT_EQ(m_pncMapping[0].m_pncIdentifier, 16);
    EXPECT_EQ(m_pncMapping[0].m_physicalChannelList.size(), 0);
    EXPECT_EQ(m_pncMapping[1].m_ident, ara::core::String("PN2"));
    EXPECT_EQ(m_pncMapping[1].m_pncIdentifier, 17);
    EXPECT_EQ(m_pncMapping[1].m_physicalChannelList.size(), 1);
    EXPECT_EQ(m_pncMapping[1].m_physicalChannelList[0].m_networkEndpointList.size(), 1);
    EXPECT_EQ(m_pncMapping[1].m_physicalChannelList[0].m_networkEndpointList[0].m_ipv4Address, ara::core::String(""));
}

TEST_F(CNmFlatConfigReaderTest, collectSystem_ipv4AddressIsInvalid)
{
    CheckValidatorOnCall();
    MachineDesignNormalExpectCall();
    NmInstantiationNormalExpectCall();
    UdpNmClusterNormalExpectCall();

    // System
    nmNetworkEndpointVector.emplace_back(nmNetworkEndpoint);
    nmPhysicalChannelVector.emplace_back(nmPhysicalChannel);
    nmPhysicalChannelVector.emplace_back(nmPhysicalChannel);
    nmPncMappingVector.emplace_back(nmPncMapping[0]);
    nmPncMappingVector.emplace_back(nmPncMapping[1]);
    nmSystemVector.emplace_back(nmSystem);

    EXPECT_CALL(nmFb, System).Times(2).WillRepeatedly(Return(&nmSystemVector));

    EXPECT_CALL(*nmSystem.obj.get(), pncMapping).Times(2).WillRepeatedly(Return(&nmPncMappingVector));

    EXPECT_CALL(*nmSystem.obj.get(), pncVectorLength).WillOnce(Return(0));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorOffset).WillOnce(Return(0));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorLength_default).WillOnce(Return(0));
    EXPECT_CALL(*nmSystem.obj.get(), pncVectorOffset_default).WillOnce(Return(0));

    EXPECT_CALL(*nmPncMapping[0].obj.get(), physicalChannel).WillOnce(Return(nullptr));
    nmIdent1 = "PN1";
    EXPECT_CALL(*nmPncMapping[0].obj.get(), ident).Times(3).WillRepeatedly(Return(&nmIdent1));
    EXPECT_CALL(*nmPncMapping[0].obj.get(), pncIdentifier).WillOnce(Return(16));
    EXPECT_CALL(*nmPncMapping[1].obj.get(), physicalChannel).Times(2).WillRepeatedly(Return(&nmPhysicalChannelVector));
    nmIdent2 = "PN2";
    EXPECT_CALL(*nmPncMapping[1].obj.get(), ident).Times(3).WillRepeatedly(Return(&nmIdent2));
    EXPECT_CALL(*nmPncMapping[1].obj.get(), pncIdentifier).WillOnce(Return(17));

    EXPECT_CALL(*nmPhysicalChannel.obj.get(), networkEndpoint).Times(3)
                                                                .WillOnce(Return(nullptr))
                                                                .WillRepeatedly(Return(&nmNetworkEndpointVector));
    EXPECT_CALL(*nmNetworkEndpoint.obj.get(), ipv4Address).Times(3).WillRepeatedly(Return(&nmErrorStr));

    // CheckValidation
    EXPECT_CALL(Validator(), checkValidation(TypedEq<const ara::core::String&>(ara::core::String(CFG_PNC_MAPPING_IPV4_ADDRESS)),
                                             TypedEq<const ara::core::String&>(nmErrorStr))).WillOnce(Return(false));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    MachineDesignNormalExpectEQ();
    NmInstantiationNormalExpectEQ();
    UdpNmClusterNormalExpectEQ();
    EXPECT_EQ(m_system.m_pncVectorLength, 0);
    EXPECT_EQ(m_system.m_pncVectorOffset, 0);

    EXPECT_EQ(m_pncMapping.size(), 2);
    EXPECT_EQ(m_pncMapping[0].m_ident, ara::core::String("PN1"));
    EXPECT_EQ(m_pncMapping[0].m_pncIdentifier, 16);
    EXPECT_EQ(m_pncMapping[0].m_physicalChannelList.size(), 0);
    EXPECT_EQ(m_pncMapping[1].m_ident, ara::core::String("PN2"));
    EXPECT_EQ(m_pncMapping[1].m_pncIdentifier, 17);
    EXPECT_EQ(m_pncMapping[1].m_physicalChannelList.size(), 1);
    EXPECT_EQ(m_pncMapping[1].m_physicalChannelList[0].m_networkEndpointList.size(), 1);
    EXPECT_EQ(m_pncMapping[1].m_physicalChannelList[0].m_networkEndpointList[0].m_ipv4Address, ara::core::String(""));
}

TEST_F(CNmFlatConfigReaderTest, collectMachineDesign_setDefault)
{
    CheckValidatorOnCall();
    EXPECT_CALL(nmFb, NmInstantiation()).WillOnce(Return(nullptr));

    nmMdVector.emplace_back(nmMd);

    EXPECT_CALL(nmFb, MachineDesign()).Times(2).WillRepeatedly(Return(&nmMdVector));

    EXPECT_CALL(*nmMd.obj.get(), pncPrepareSleepTimer()).WillOnce(Return(0.0));
    EXPECT_CALL(*nmMd.obj.get(), pncPrepareSleepTimer_default()).WillOnce(Return(3.0));
    EXPECT_CALL(*nmMd.obj.get(), pnResetTimer()).WillOnce(Return(0.0));
    EXPECT_CALL(*nmMd.obj.get(), pnResetTimer_default()).WillOnce(Return(3.0));

    // CheckValidation
    EXPECT_CALL(Validator(), checkValidation(TypedEq<const ara::core::String&>(ara::core::String(CFG_PNC_PREPARE_SLEEP_TIMER)),
                                             TypedEq<double>(0.0))).WillOnce(Return(false));
    EXPECT_CALL(Validator(), checkValidation(TypedEq<const ara::core::String&>(ara::core::String(CFG_PN_RESET_TIMER)),
                                             TypedEq<double>(0.0))).WillOnce(Return(false));

    // Call target
    EXPECT_FALSE(m_nmFlatConfigReader->collectNmConfig(&nmFb));

    EXPECT_EQ(m_machineDesign.m_pncPrepareSleepTimer, 3.0);
    EXPECT_EQ(m_machineDesign.m_pnResetTimer, 3.0);
}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
