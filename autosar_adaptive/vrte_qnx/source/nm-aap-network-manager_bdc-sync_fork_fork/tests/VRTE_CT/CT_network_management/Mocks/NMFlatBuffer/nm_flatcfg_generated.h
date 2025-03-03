#ifndef FLATBUFFERS_GENERATED_NMFLATCFG_NMFLATBUFFER_H_
#define FLATBUFFERS_GENERATED_NMFLATCFG_NMFLATBUFFER_H_

#include "gmock/gmock.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/core/result.h"
#include "flatcfg/flatcfg_error.h"

namespace flatbuffers {
// Stub for flatbuffers::XXX
typedef ara::core::String String;

namespace vrte {

struct NM {
    NM(){

    }
};
}  // namespace vrte

template<typename T>
using Vector = std::vector<T>;
template<typename T>
struct Offset
{
    Offset()
    {
        obj = std::make_shared<T>();
    }

    T* operator->()
    {
        return obj.get();
    }
    std::shared_ptr<T> obj;
};
}  // namespace flatbuffers


////////////////////////////////////////////////////////////
// Stub for flatcfg.h
// FlatCfg(const flatbuffers::vrte::NM&)
// Since the argument is no longer a template, it needs to be defined in the middle
namespace flatcfg
{
namespace testing
{
class Stub_Flatcfg
{
public:
    MOCK_METHOD0(getSwClusterList, ara::core::Result<ara::core::Vector<ara::core::String>>());

    MOCK_METHOD1(load, ara::core::Result<std::shared_ptr<void>>(const ara::core::String& SwClusterName));
};

} // namespace testing

class FlatCfg
{
public:
    FlatCfg(const flatbuffers::vrte::NM&)
    {
    }
    ara::core::Result<ara::core::Vector<ara::core::String>> getSwClusterList()
    {
        return m_Flatcfg->getSwClusterList();
    }
    ara::core::Result<std::shared_ptr<void>> load(const ara::core::String& SwClusterName)
    {
        return m_Flatcfg->load(SwClusterName);
    }

    static testing::Stub_Flatcfg* m_Flatcfg;
};

} // namespace flatcfg

namespace NMFlatBuffer
{
class MachineDesign
{
public:
    MachineDesign(){}
    MOCK_CONST_METHOD0(pncPrepareSleepTimer, double());
    MOCK_CONST_METHOD0(pnResetTimer, double());
    MOCK_CONST_METHOD0(pncPrepareSleepTimer_default, double());
    MOCK_CONST_METHOD0(pnResetTimer_default, double());
};
class Vlan
{
public:
    Vlan(){}
    MOCK_CONST_METHOD0(ipv4Address, const flatbuffers::String*());
};
class PartialNetwork
{
public:
    PartialNetwork(){}
    MOCK_CONST_METHOD0(ident, const flatbuffers::String*());
};
class NmNetworkHandle
{
public:
    NmNetworkHandle(){}
    MOCK_CONST_METHOD0(vlan, const flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::Vlan>>*());
    MOCK_CONST_METHOD0(partialNetwork, const flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::PartialNetwork>>*());
    MOCK_CONST_METHOD0(instanceId, uint32_t());
};
class NmInstantiation
{
public:
    NmInstantiation(){}
    NmInstantiation(const NmInstantiation&){}
    MOCK_CONST_METHOD0(networkHandle, const flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::NmNetworkHandle>>*());
};
class UdpNmNode
{
public:
    UdpNmNode(){}
    MOCK_CONST_METHOD0(nmNodeId, int32_t());
    MOCK_CONST_METHOD0(allNmMessagesKeepAwake, bool());
    MOCK_CONST_METHOD0(ipv4Address, const flatbuffers::String*());
    MOCK_CONST_METHOD0(nmMsgCycleOffset, double());
    MOCK_CONST_METHOD0(nmPnHandleMultipleNetworkRequests, bool());

    MOCK_CONST_METHOD0(allNmMessagesKeepAwake_default, bool());
    MOCK_CONST_METHOD0(nmMsgCycleOffset_default, double());
    MOCK_CONST_METHOD0(nmPnHandleMultipleNetworkRequests_default, bool());
};
class UdpNmCluster
{
public:
    UdpNmCluster(){}
    MOCK_CONST_METHOD0(udpNmNode, const flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::UdpNmNode>>*());

    MOCK_CONST_METHOD0(nmPncParticipation, bool());
    MOCK_CONST_METHOD0(ipv4MulticastIpAddress, const flatbuffers::String*());
    MOCK_CONST_METHOD0(udpPort, uint32_t());
    MOCK_CONST_METHOD0(nmCbvPosition, int32_t());
    MOCK_CONST_METHOD0(nmImmediateNmCycleTime, double());
    MOCK_CONST_METHOD0(nmImmediateNmTransmissions, uint32_t());
    MOCK_CONST_METHOD0(nmMsgCycleTime, double());
    MOCK_CONST_METHOD0(nmNetworkTimeout, double());
    MOCK_CONST_METHOD0(nmNidPosition, int32_t());
    MOCK_CONST_METHOD0(nmRepeatMessageTime, double());
    MOCK_CONST_METHOD0(nmUserDataLength, int32_t());
    MOCK_CONST_METHOD0(nmUserDataOffset, uint32_t());
    MOCK_CONST_METHOD0(nmWaitBusSleepTime, double());

    MOCK_CONST_METHOD0(nmPncParticipation_default, bool());
    MOCK_CONST_METHOD0(nmCbvPosition_default, int32_t());
    MOCK_CONST_METHOD0(nmImmediateNmCycleTime_default, double());
    MOCK_CONST_METHOD0(nmImmediateNmTransmissions_default, uint32_t());
    MOCK_CONST_METHOD0(nmMsgCycleTime_default, double());
    MOCK_CONST_METHOD0(nmNetworkTimeout_default, double());
    MOCK_CONST_METHOD0(nmNidPosition_default, int32_t());
    MOCK_CONST_METHOD0(nmRepeatMessageTime_default, double());
    MOCK_CONST_METHOD0(nmUserDataLength_default, int32_t());
    MOCK_CONST_METHOD0(nmUserDataOffset_default, uint32_t());
    MOCK_CONST_METHOD0(nmWaitBusSleepTime_default, double());
};
class NetworkEndpoint
{
public:
    NetworkEndpoint(){}
    MOCK_CONST_METHOD0(ipv4Address, const flatbuffers::String*());
};
class PhysicalChannel
{
public:
    PhysicalChannel(){}
    MOCK_CONST_METHOD0(networkEndpoint, const flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::NetworkEndpoint>>*());
};
class PncMapping
{
public:
    PncMapping(){}
    MOCK_CONST_METHOD0(physicalChannel, const flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::PhysicalChannel>>*());
    MOCK_CONST_METHOD0(ident, const flatbuffers::String*());
    MOCK_CONST_METHOD0(pncIdentifier, uint32_t());
};
class System
{
public:
    System(){}
    MOCK_CONST_METHOD0(pncMapping, const flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::PncMapping>>*());
    MOCK_CONST_METHOD0(pncVectorLength, uint32_t());
    MOCK_CONST_METHOD0(pncVectorOffset, uint32_t());

    MOCK_CONST_METHOD0(pncVectorLength_default, uint32_t());
    MOCK_CONST_METHOD0(pncVectorOffset_default, uint32_t());
};
class NMEcuCfg
{
public:
    NMEcuCfg(){}
    MOCK_CONST_METHOD0(MachineDesign, const flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::MachineDesign>>*());
    MOCK_CONST_METHOD0(NmInstantiation, const flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::NmInstantiation>>*());
    MOCK_CONST_METHOD0(UdpNmCluster, const flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::UdpNmCluster>>*());
    MOCK_CONST_METHOD0(System, const flatbuffers::Vector<flatbuffers::Offset<NMFlatBuffer::System>>*());
};

inline const NMFlatBuffer::NMEcuCfg *GetNMEcuCfg(const void *buf) {
    return (const NMEcuCfg*)buf;
}

}  // namespace NMFlatBuffer


#endif  // FLATBUFFERS_GENERATED_NMFLATCFG_NMFLATBUFFER_H_
