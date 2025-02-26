#ifndef NMCONFIGHANDLE_H_INCLUDED
#define NMCONFIGHANDLE_H_INCLUDED

#include <NmFlatConfigReader.h>

using ::testing::Return;

std::shared_ptr<NMFlatBuffer::NMEcuCfg> NM = std::make_shared<NMFlatBuffer::NMEcuCfg>();
std::shared_ptr<void> voidp_NM(NM);

namespace nm
{
class NmConfigHandle
{
public:
    NmConfigHandle(){}
    ~NmConfigHandle(){}

    void MachineDesignNormalExpectCall()
    {
        nmMdVector.emplace_back(nmMd);

        EXPECT_CALL(*NM, MachineDesign()).Times(2).WillRepeatedly(Return(&nmMdVector));

        EXPECT_CALL(*nmMd.obj.get(), pncPrepareSleepTimer()).WillOnce(Return(3.0));
        EXPECT_CALL(*nmMd.obj.get(), pncPrepareSleepTimer_default()).WillOnce(Return(3.0));
        EXPECT_CALL(*nmMd.obj.get(), pnResetTimer()).WillOnce(Return(3.0));
        EXPECT_CALL(*nmMd.obj.get(), pnResetTimer_default()).WillOnce(Return(3.0));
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

        EXPECT_CALL(*NM, NmInstantiation()).Times(2).WillRepeatedly(Return(&nmInstantiationVector));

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

    void UdpNmClusterNormalExpectCall()
    {
        nmUdpNmClusterVector.emplace_back(nmUdpNmCluster);
        nmUdpNmNodeVector.emplace_back(nmUdpNmNode);

        EXPECT_CALL(*NM, UdpNmCluster).Times(2).WillRepeatedly(Return(&nmUdpNmClusterVector));

        EXPECT_CALL(*nmUdpNmCluster.obj.get(), udpNmNode).Times(2).WillRepeatedly(Return(&nmUdpNmNodeVector));

        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmPncParticipation).WillOnce(Return(false));
        nmMultiCastAddress = "224.244.224.245";
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), ipv4MulticastIpAddress).Times(3).WillRepeatedly(Return(&nmMultiCastAddress));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), udpPort).WillOnce(Return(7700));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmCbvPosition).WillOnce(Return(1));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmCycleTime).WillOnce(Return(0.1));
        EXPECT_CALL(*nmUdpNmCluster.obj.get(), nmImmediateNmTransmissions).WillOnce(Return(70));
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

        EXPECT_CALL(*nmUdpNmNode.obj.get(), nmNodeId).WillOnce(Return(170));
        EXPECT_CALL(*nmUdpNmNode.obj.get(), allNmMessagesKeepAwake).WillOnce(Return(false));
        nmIpAddress = "192.168.111.10";
        EXPECT_CALL(*nmUdpNmNode.obj.get(), ipv4Address).Times(3).WillRepeatedly(Return(&nmIpAddress));
        EXPECT_CALL(*nmUdpNmNode.obj.get(), nmMsgCycleOffset).WillOnce(Return(0));
        EXPECT_CALL(*nmUdpNmNode.obj.get(), nmPnHandleMultipleNetworkRequests).WillOnce(Return(true));

        EXPECT_CALL(*nmUdpNmNode.obj.get(), allNmMessagesKeepAwake_default).WillOnce(Return(false));
        EXPECT_CALL(*nmUdpNmNode.obj.get(), nmMsgCycleOffset_default).WillOnce(Return(0));
        EXPECT_CALL(*nmUdpNmNode.obj.get(), nmPnHandleMultipleNetworkRequests_default).WillOnce(Return(false));
    }

    void SystemNormalExpectCall()
    {
        nmNetworkEndpointVector.emplace_back(nmNetworkEndpoint);
        nmPhysicalChannelVector.emplace_back(nmPhysicalChannel);
        nmPncMappingVector.emplace_back(nmPncMapping[0]);
        nmPncMappingVector.emplace_back(nmPncMapping[1]);
        nmSystemVector.emplace_back(nmSystem);

        EXPECT_CALL(*NM, System).Times(2).WillRepeatedly(Return(&nmSystemVector));

        EXPECT_CALL(*nmSystem.obj.get(), pncMapping).Times(2).WillRepeatedly(Return(&nmPncMappingVector));

        EXPECT_CALL(*nmSystem.obj.get(), pncVectorLength).WillOnce(Return(6));
        EXPECT_CALL(*nmSystem.obj.get(), pncVectorOffset).WillOnce(Return(2));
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

    void AllNormalExpectCall()
    {
        ::flatcfg::FlatCfg::m_Flatcfg = &stubFlatCfg;
        ara::core::Vector<ara::core::String> machineList{"Machine1"};
        EXPECT_CALL(stubFlatCfg, getSwClusterList).WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(machineList)));
        EXPECT_CALL(stubFlatCfg, load).WillOnce(Return(ara::core::Result<std::shared_ptr<void>>::FromValue(voidp_NM)));

        MachineDesignNormalExpectCall();
        NmInstantiationNormalExpectCall();
        UdpNmClusterNormalExpectCall();
        SystemNormalExpectCall();
    }

    flatcfg::testing::Stub_Flatcfg stubFlatCfg;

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

} // namespace nm

#endif
