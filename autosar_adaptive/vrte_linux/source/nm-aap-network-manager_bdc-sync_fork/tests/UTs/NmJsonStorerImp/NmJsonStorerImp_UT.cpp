
#include <gtest/gtest.h>

#include "Stubs/NmConfigValidator.h"
#include "Stubs/NmConfigDefaultValueProvider.h"
#include "jsonPathString.h"
#define private public
#include <NmJsonStorerImp.h>
#undef private

using namespace ::testing;
using ::testing::An;

using namespace nm;

class CNmJsonStorerImp_UT : public CNmJsonStorerImp
{
public:
    CNmJsonStorerImp_UT(const CNmConfigValidator& f_cfgValidator,
                        const CNmConfigDefaultValueProvider& f_cfgDefaultValueProvider,
                        CMachineDesignConfig& f_machineDesign,
                        ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                        ara::core::Vector<CUdpNmClusterConfig>& f_udpNmCluster,
                        CSystemConfig& f_system,
                        ara::core::Vector<CPncMappingConfig>& f_pncMapping) : CNmJsonStorerImp(f_cfgValidator,
                                                                                               f_cfgDefaultValueProvider,
                                                                                               f_machineDesign,
                                                                                               f_nmInstantiation,
                                                                                               f_udpNmCluster,
                                                                                               f_system,
                                                                                               f_pncMapping)
    {
    }
};

class CNmJsonStorerImpTest : public testing::Test
{
public:
    explicit CNmJsonStorerImpTest()
     : m_cfgValidator(),
       m_cfgDefaultValueProvider(),
       m_jsImp(m_cfgValidator,
               m_cfgDefaultValueProvider,
               m_MachineDesginCfg,
               m_nmInstantiationArray,
               m_udpNmClusterArray,
               m_systemCfg,
               m_mappingCfgArray),
        m_cfgValueInfo()
    {
    }

	virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
    }

    CNmConfigValidatorExt                     m_cfgValidator;
    CNmConfigDefaultValueProvider             m_cfgDefaultValueProvider;
    CNmJsonStorerImp_UT                       m_jsImp;
    CNmConfigValueInfo                        m_cfgValueInfo;

    struct CMachineDesignConfig               m_MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> m_nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    m_udpNmClusterArray;
    struct CSystemConfig                      m_systemCfg;
    ara::core::Vector<CPncMappingConfig>      m_mappingCfgArray;

};

TEST_F(CNmJsonStorerImpTest, CreateAndEnterSubnodeArrayToObject)
{
    bool result;
    result = m_jsImp.CreateAndEnterSubnodeArrayToObject( "abc" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_jsImp.m_currentNodePath,"abc");
    result = m_jsImp.CreateAndEnterSubnodeArrayToObject( "def" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_jsImp.m_currentNodePath,"abc.def");
}

TEST_F(CNmJsonStorerImpTest, CreateAndEnterSubnodeObjectToObject)
{
    bool result;
    result = m_jsImp.CreateAndEnterSubnodeObjectToObject( "ghi" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_jsImp.m_currentNodePath,"ghi");
    result = m_jsImp.CreateAndEnterSubnodeObjectToObject( "jkl" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_jsImp.m_currentNodePath,"ghi.jkl");
}

TEST_F(CNmJsonStorerImpTest, CreateAndEnterSubnodeObjectToArray_NmInstantiation)
{
    bool result;
    // NmInstantiation
    m_jsImp.m_currentNodePath = CS_INSTANTIATION_PATH;
    EXPECT_EQ( m_nmInstantiationArray.size(), (uint32_t)0 );
    result = m_jsImp.CreateAndEnterSubnodeObjectToArray();
    EXPECT_TRUE(result);
    EXPECT_EQ( m_nmInstantiationArray.size(), (uint32_t)1 );
    // NmInstantiation.partialNetwork
    m_jsImp.m_currentNodePath = CS_PARTIAL_NETWORK_PATH;
    EXPECT_EQ( m_nmInstantiationArray.back().m_partialNetworkList.size(), (uint32_t)0 );
    result = m_jsImp.CreateAndEnterSubnodeObjectToArray();
    EXPECT_TRUE(result);
    EXPECT_EQ( m_nmInstantiationArray.back().m_partialNetworkList.size(), (uint32_t)1 );
    // NmInstantiation.vlan
    m_jsImp.m_currentNodePath = CS_VLAN_PATH;
    EXPECT_EQ( m_nmInstantiationArray.back().m_vlanList.size(), (uint32_t)0 );
    result = m_jsImp.CreateAndEnterSubnodeObjectToArray();
    EXPECT_TRUE(result);
    EXPECT_EQ( m_nmInstantiationArray.back().m_vlanList.size(), (uint32_t)1 );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CreateAndEnterSubnodeObjectToArray_WhenCreatingPartialNetwork_InstantiationIsEmptyFail)
{
    bool result;
    // NmInstantiation
    EXPECT_EQ( m_nmInstantiationArray.size(), (uint32_t)0 );
    // NmInstantiation.partialNetwork
    m_jsImp.m_currentNodePath = CS_PARTIAL_NETWORK_PATH;
    result = m_jsImp.CreateAndEnterSubnodeObjectToArray();
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, CreateAndEnterSubnodeObjectToArray_WhenCreatingVlan_InstantiationIsEmptyFail)
{
    bool result;
    // NmInstantiation
    EXPECT_EQ( m_nmInstantiationArray.size(), (uint32_t)0 );
    // NmInstantiation.vlan
    m_jsImp.m_currentNodePath = CS_VLAN_PATH;
    result = m_jsImp.CreateAndEnterSubnodeObjectToArray();
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, CreateAndEnterSubnodeObjectToArray_UdpNmCluster)
{
    bool result;
    // UdpNmCluster
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    result = m_jsImp.CreateAndEnterSubnodeObjectToArray();
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)1 );
    // UdpNmCluster.UdpNmNode
    m_jsImp.m_currentNodePath = CS_UDP_NODE_PATH;
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.size(), (uint32_t)0 );
    result = m_jsImp.CreateAndEnterSubnodeObjectToArray();
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.size(), (uint32_t)1 );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CreateAndEnterSubnodeObjectToArray_WhenCreatingUdpNmNode_UdpNmClusterIsEmptyFail)
{
    bool result;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // UdpNmCluster.UdpNmNode
    m_jsImp.m_currentNodePath = CS_UDP_NODE_PATH;
    result = m_jsImp.CreateAndEnterSubnodeObjectToArray();
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, CreateAndEnterSubnodeObjectToArray_PncMapping)
{
    bool result;
    // PncMapping
    m_jsImp.m_currentNodePath = CS_PNC_MAPPING_PATH;
    EXPECT_EQ( m_mappingCfgArray.size(), (uint32_t)0 );
    result = m_jsImp.CreateAndEnterSubnodeObjectToArray();
    EXPECT_TRUE(result);
    EXPECT_EQ(m_mappingCfgArray.size(), (uint32_t)1 );
    // PncMapping.physicalChannel
    m_jsImp.m_currentNodePath = CS_PNC_PHY_CHANNEL_PATH;
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.size(), (uint32_t)0 );
    result = m_jsImp.CreateAndEnterSubnodeObjectToArray();
    EXPECT_TRUE(result);
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.size(), (uint32_t)1 );
    // PncMapping.physicalChannel.networkEndpoint
    m_jsImp.m_currentNodePath = CS_PNC_PHY_NW_END_PATH;
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.size(), (uint32_t)0 );
    result = m_jsImp.CreateAndEnterSubnodeObjectToArray();
    EXPECT_TRUE(result);
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.size(), (uint32_t)1 );
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CreateAndEnterSubnodeObjectToArray_WhenCreatingPhysicalChannel_PncMappingIsEmptyFail)
{
    bool result;
    EXPECT_EQ(m_mappingCfgArray.size(), (uint32_t)0 );
    // PncMapping.physicalChannel
    m_jsImp.m_currentNodePath = CS_PNC_PHY_CHANNEL_PATH;
    result = m_jsImp.CreateAndEnterSubnodeObjectToArray();
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, CreateAndEnterSubnodeObjectToArray_WhenCreatingNetworkEndpoint_PncMappingIsEmptyFail)
{
    bool result;
    EXPECT_EQ(m_mappingCfgArray.size(), (uint32_t)0 );
    // PncMapping.physicalChannel.networkEndpoint
    m_jsImp.m_currentNodePath = CS_PNC_PHY_NW_END_PATH;
    result = m_jsImp.CreateAndEnterSubnodeObjectToArray();
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, CreateAndEnterSubnodeObjectToArray_Unexpedted)
{
    bool result;
    // PncMapping
    m_jsImp.m_currentNodePath = "aaa";
    result = m_jsImp.CreateAndEnterSubnodeObjectToArray();
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, CreateAndEnterSubnodeArrayToArray_UnexpectedCall)
{
    bool result;
    // Unexpected
    result = m_jsImp.CreateAndEnterSubnodeArrayToArray();
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, CloseArrayAndLeaveSubnode_NmInstantiation_partialNetwork)
{
    bool result;
    // NmInstantiation.partialNetwork
    m_jsImp.m_currentNodePath = CS_PARTIAL_NETWORK_PATH;
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    // Test
    result = m_jsImp.CloseArrayAndLeaveSubnode();
    EXPECT_TRUE(result);
    EXPECT_EQ( m_nmInstantiationArray.back().m_partialNetworkList.size(), (uint32_t)1 );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PARTIAL_NETWORK_PATH].m_parseState, ENmConfigParseState::valid );
    // Update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_INSTANTIATION_PATH );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseArrayAndLeaveSubnode_NmInstantiation_vlan)
{
    bool result;
    // NmInstantiation.vlan
    m_jsImp.m_currentNodePath = CS_VLAN_PATH;
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_vlanList.emplace_back();
    // Test
    result = m_jsImp.CloseArrayAndLeaveSubnode();
    EXPECT_TRUE(result);
    EXPECT_EQ( m_nmInstantiationArray.back().m_vlanList.size(), (uint32_t)1 );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_VLAN_PATH].m_parseState, ENmConfigParseState::valid );
    // Update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_INSTANTIATION_PATH );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseArrayAndLeaveSubnode_NmInstantiation)
{
    bool result;
    // NmInstantiation
    m_jsImp.m_currentNodePath = CS_INSTANTIATION_PATH;
    m_nmInstantiationArray.emplace_back();
    // Test
    result = m_jsImp.CloseArrayAndLeaveSubnode();
    EXPECT_TRUE(result);
    EXPECT_EQ( m_nmInstantiationArray.size(), (uint32_t)1 );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_INSTANTIATION_PATH].m_parseState, ENmConfigParseState::valid );
    // Update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, "" );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseArrayAndLeaveSubnode_UdpNmCluster_UdpNmNode)
{
    bool result;
    // UdpNmCluster.UdpNmNode
    m_jsImp.m_currentNodePath = CS_UDP_NODE_PATH;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    // Test
    result = m_jsImp.CloseArrayAndLeaveSubnode();
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.size(), (uint32_t)1 );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_UDP_NODE_PATH].m_parseState, ENmConfigParseState::valid );
    // Update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_UDP_CLUSTER_PATH );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseArrayAndLeaveSubnode_UdpNmCluster)
{
    bool result;
    // UdpNmCluster
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    // Test
    result = m_jsImp.CloseArrayAndLeaveSubnode();
    EXPECT_TRUE(result);
    EXPECT_EQ(m_udpNmClusterArray.size(), (uint32_t)1 );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_UDP_CLUSTER_PATH].m_parseState, ENmConfigParseState::valid );
    // Update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, "" );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseArrayAndLeaveSubnode_PncMapping_physicalChannel_networkEndpoint)
{
    bool result;
    // PncMapping.physicalChannel.networkEndpoint
    m_jsImp.m_currentNodePath = CS_PNC_PHY_NW_END_PATH;
    m_mappingCfgArray.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    // Test
    result = m_jsImp.CloseArrayAndLeaveSubnode();
    EXPECT_TRUE(result);
    EXPECT_EQ(m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.size(), (uint32_t)1 );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_PHY_NW_END_PATH].m_parseState, ENmConfigParseState::valid );
    // Update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_PNC_PHY_CHANNEL_PATH );
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseArrayAndLeaveSubnode_PncMapping_physicalChannel)
{
    bool result;
    // PncMapping.physicalChannel
    m_jsImp.m_currentNodePath = CS_PNC_PHY_CHANNEL_PATH;
    m_mappingCfgArray.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.emplace_back();
    // Test
    result = m_jsImp.CloseArrayAndLeaveSubnode();
    EXPECT_TRUE(result);
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.size(), (uint32_t)1 );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_PHY_CHANNEL_PATH].m_parseState, ENmConfigParseState::valid );
    // Update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_PNC_MAPPING_PATH );
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseArrayAndLeaveSubnode_PncMapping)
{
    bool result;
    // PncMapping
    m_jsImp.m_currentNodePath = CS_PNC_MAPPING_PATH;
    m_mappingCfgArray.emplace_back();
    // Test
    result = m_jsImp.CloseArrayAndLeaveSubnode();
    EXPECT_TRUE(result);
    EXPECT_EQ( m_mappingCfgArray.size(), (uint32_t)1 );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_MAPPING_PATH].m_parseState, ENmConfigParseState::valid );
    // Update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, "" );
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseArrayAndLeaveSubnode_InvalidPathFail)
{
    bool result;
    // Invalid path
    m_jsImp.m_currentNodePath = "aaa";
    // Test
    result = m_jsImp.CloseArrayAndLeaveSubnode();
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, CloseArrayAndLeaveSubnode_PathIsNotArrayFail)
{
    bool result;
    // Path(UdpNmCluster.networkConfiguration) is Obj
    m_jsImp.m_currentNodePath = CS_NW_CONFIG_PATH;
    result = m_jsImp.CloseArrayAndLeaveSubnode();
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_Top)
{
    bool result;
    // Top path
    m_jsImp.m_currentNodePath = "";
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_NmInstantiation_partialNetwork)
{
    bool result;
    // Prepare before test
    // Without default & NmInstantiation.partialNetwork <array>
    m_jsImp.m_currentNodePath = CS_PARTIAL_NETWORK_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_IDENT_PATH].m_parseState = ENmConfigParseState::valid;
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    m_nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
    // Children's state check
    EXPECT_EQ( m_nmInstantiationArray.back().m_partialNetworkList.back().m_ident, "ID1" );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IDENT_PATH].m_parseState, ENmConfigParseState::notParsed );
    // Self state check
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PARTIAL_NETWORK_PATH].m_parseState, ENmConfigParseState::notParsed );
    // No update current path check
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_PARTIAL_NETWORK_PATH );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_NmInstantiation_vlan)
{
    bool result;
    // Prepare before test
    // Without default & NmInstantiation.vlan <array>
    m_jsImp.m_currentNodePath = CS_VLAN_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_IPV4ADDR_PATH].m_parseState = ENmConfigParseState::valid;
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_vlanList.emplace_back();
    m_nmInstantiationArray.back().m_vlanList.back().m_ipv4Address = "101.102.103.104";
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
    // Children's
    EXPECT_EQ( m_nmInstantiationArray.back().m_vlanList.back().m_ipv4Address, "101.102.103.104" );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IPV4ADDR_PATH].m_parseState, ENmConfigParseState::notParsed );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_VLAN_PATH].m_parseState, ENmConfigParseState::notParsed );
    // No update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_VLAN_PATH );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_NmInstantiation)
{
    bool result;
    // Prepare before test
    // Without default & NmInstantiation <array>
    m_jsImp.m_currentNodePath = CS_INSTANTIATION_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_SERVICE_ID_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_PARTIAL_NETWORK_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_VLAN_PATH].m_parseState = ENmConfigParseState::valid;
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_serviceInstanceId = 81;
    m_nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    m_nmInstantiationArray.back().m_vlanList.emplace_back();
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
    // Children's
    EXPECT_EQ( m_nmInstantiationArray.back().m_serviceInstanceId, (uint32_t)81 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_SERVICE_ID_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PARTIAL_NETWORK_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_VLAN_PATH].m_parseState, ENmConfigParseState::notParsed );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_INSTANTIATION_PATH].m_parseState, ENmConfigParseState::notParsed );
    // No update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_INSTANTIATION_PATH );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_UdpNmCluster_networkConfiguration )
{
    bool result;
    // Prepare before test
    // Without default & UdpNmCluster.networkConfiguration <obj>
    m_jsImp.m_currentNodePath = CS_NW_CONFIG_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_IPV4MADDR_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_UDP_PORT_PATH].m_parseState = ENmConfigParseState::valid;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_networkConfigurarionList.m_ipv4MulticastIpAddress = "231.121.122.123";
    m_udpNmClusterArray.back().m_networkConfigurarionList.m_udpPort = 8321;
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
    // Children's
    EXPECT_EQ( m_udpNmClusterArray.back().m_networkConfigurarionList.m_ipv4MulticastIpAddress, "231.121.122.123" );
    EXPECT_EQ( m_udpNmClusterArray.back().m_networkConfigurarionList.m_udpPort, (uint32_t)8321 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IPV4MADDR_PATH].m_parseState, ENmConfigParseState::valid );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_UDP_PORT_PATH].m_parseState, ENmConfigParseState::valid );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_NW_CONFIG_PATH].m_parseState, ENmConfigParseState::valid );
    // Update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_UDP_CLUSTER_PATH );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_UdpNmCluster_UdpNmNode_communicationConnector )
{
    bool result;
    // Prepare before test
    // Without default & UdpNmCluster.UdpNmNode.communicationConnector <obj>
    m_jsImp.m_currentNodePath = CS_COM_CONNECTOR_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_COM_IPV4ADDR_PATH].m_parseState = ENmConfigParseState::valid;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.back().m_ipv4Address = "104.103.102.101";
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
    // Children's
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.back().m_ipv4Address, "104.103.102.101" );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_COM_IPV4ADDR_PATH].m_parseState, ENmConfigParseState::valid );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_COM_CONNECTOR_PATH].m_parseState, ENmConfigParseState::valid );
    // Update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_UDP_NODE_PATH );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_UdpNmCluster_UdpNmNode )
{
    bool result;
    // Prepare before test
    // Without default & UdpNmCluster.UdpNmNode <array>
    m_jsImp.m_currentNodePath = CS_UDP_NODE_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_UDP_NODE_ID_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_MSG_KEEP_AWAKE_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_COM_CONNECTOR_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_COM_IPV4ADDR_PATH].m_parseState = ENmConfigParseState::valid;     // IT upd
    m_jsImp.m_parsedConfigInfoMap[CS_COM_MSG_OFFSET_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_MULTIPLE_NETWORK_REQUESTS_PATH].m_parseState = ENmConfigParseState::valid;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.back().m_nmNodeId = 11;
    m_udpNmClusterArray.back().m_udpNmNodeList.back().m_allNmMessagesKeepAwake = true;
    m_udpNmClusterArray.back().m_udpNmNodeList.back().m_ipv4Address = "104.103.102.101";
    m_udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 3.0;
    m_udpNmClusterArray.back().m_udpNmNodeList.back().m_nmPnHandleMultipleNetworkRequests = true;
    
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
    // Children's
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.back().m_nmNodeId, 11 );
    EXPECT_TRUE( m_udpNmClusterArray.back().m_udpNmNodeList.back().m_allNmMessagesKeepAwake );
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.back().m_ipv4Address, "104.103.102.101" );
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset,3.0 );
    EXPECT_TRUE( m_udpNmClusterArray.back().m_udpNmNodeList.back().m_nmPnHandleMultipleNetworkRequests );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_UDP_NODE_ID_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_MSG_KEEP_AWAKE_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_COM_CONNECTOR_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_COM_IPV4ADDR_PATH].m_parseState, ENmConfigParseState::notParsed ); // IT upd
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_COM_MSG_OFFSET_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_MULTIPLE_NETWORK_REQUESTS_PATH].m_parseState, ENmConfigParseState::notParsed );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_UDP_NODE_PATH].m_parseState, ENmConfigParseState::notParsed );
    // No update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_UDP_NODE_PATH );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_UdpNmCluster )
{
    bool result;
    // Prepare before test
    // Without default & UdpNmCluster <array>
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_PARTICIPATION_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_NW_CONFIG_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_IPV4MADDR_PATH].m_parseState = ENmConfigParseState::valid;       // IT upd
    m_jsImp.m_parsedConfigInfoMap[CS_CVB_POSITION_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_IMMEDIATE_CYCLE_TIME_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_IMMEDIATE_TRANSMISSIONS_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_MSG_CYC_TIME_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_NW_TIMEOUT_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_NID_POSITION_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_REP_MSG_TIME_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_USER_DATA_LENGTH_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_USER_DATA_OFFSET_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_BUS_SLEEP_TIME_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_UDP_NODE_PATH].m_parseState = ENmConfigParseState::valid;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_nmPncParticipation = true;
    m_udpNmClusterArray.back().m_nmCbvPosition = 0;
    m_udpNmClusterArray.back().m_nmImmediateNmCycleTime = 1.0;
    m_udpNmClusterArray.back().m_nmImmediateNmTransmissions = 2;
    m_udpNmClusterArray.back().m_nmMsgCycleTime = 2.0;
    m_udpNmClusterArray.back().m_nmNetworkTimeout = 3.0;
    m_udpNmClusterArray.back().m_nmNidPosition = 1;
    m_udpNmClusterArray.back().m_nmRepeatMessageTime = 4.0;
    m_udpNmClusterArray.back().m_nmUserDataLength = 1;
    m_udpNmClusterArray.back().m_nmUserDataOffset = 2;
    m_udpNmClusterArray.back().m_nmWaitBusSleepTime = 5.0;
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
    // Children's
    EXPECT_TRUE( m_udpNmClusterArray.back().m_nmPncParticipation );
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmCbvPosition, (int32_t)0 );
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmImmediateNmCycleTime, 1.0 );
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmImmediateNmTransmissions, (uint32_t)2 );
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmMsgCycleTime, 2.0 );
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmNetworkTimeout, 3.0 );
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmNidPosition, (int32_t)1 );
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmRepeatMessageTime, 4.0 );
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmUserDataLength, (int32_t)1 );
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmUserDataOffset, (uint32_t)2 );
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmWaitBusSleepTime, 5.0 );
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.size(), (uint32_t)1 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PARTICIPATION_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_NW_CONFIG_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IPV4MADDR_PATH].m_parseState, ENmConfigParseState::notParsed );   // IT upd
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_CVB_POSITION_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IMMEDIATE_CYCLE_TIME_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IMMEDIATE_TRANSMISSIONS_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_MSG_CYC_TIME_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_NW_TIMEOUT_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_NID_POSITION_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_REP_MSG_TIME_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_USER_DATA_LENGTH_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_USER_DATA_OFFSET_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_BUS_SLEEP_TIME_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_UDP_NODE_PATH].m_parseState, ENmConfigParseState::notParsed );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_UDP_CLUSTER_PATH].m_parseState, ENmConfigParseState::notParsed );
    // No update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_UDP_CLUSTER_PATH );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_PncMapping_physicalChannel_networkEndpoint )
{
    bool result;
    // Prepare before test
    // Without default & PncMapping.physicalChannel.networkEndpoint <array>
    m_jsImp.m_currentNodePath = CS_PNC_PHY_NW_END_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_PNC_PHY_NW_END_IPV4ADDR_PATH].m_parseState = ENmConfigParseState::valid;
    m_mappingCfgArray.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.100.101";
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
    // Children's
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address, "192.168.100.101" );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_PHY_NW_END_IPV4ADDR_PATH].m_parseState, ENmConfigParseState::notParsed );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_PHY_NW_END_PATH].m_parseState, ENmConfigParseState::notParsed );
    // No update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_PNC_PHY_NW_END_PATH );
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_PncMapping_physicalChannel )
{
    bool result;
    // Prepare before test
    // Without default & PncMapping.physicalChannel <array>
    m_jsImp.m_currentNodePath = CS_PNC_PHY_CHANNEL_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_PNC_PHY_NW_END_PATH].m_parseState = ENmConfigParseState::valid;
    m_mappingCfgArray.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
    // Children's
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.size(), (uint32_t)1 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_PHY_NW_END_PATH].m_parseState, ENmConfigParseState::notParsed );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_PHY_CHANNEL_PATH].m_parseState, ENmConfigParseState::notParsed );
    // No update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_PNC_PHY_CHANNEL_PATH );
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_PncMapping )
{
    bool result;
    // Prepare before test
    // Without default & PncMapping. <array>
    m_jsImp.m_currentNodePath = CS_PNC_MAPPING_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_PNC_MAPPING_IDENT_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_PNC_IDENTIFIER_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_PNC_PHY_CHANNEL_PATH].m_parseState = ENmConfigParseState::valid;
    m_mappingCfgArray.emplace_back();
    m_mappingCfgArray.back().m_ident = "ID1";
    m_mappingCfgArray.back().m_pncIdentifier = 11 ;
    m_mappingCfgArray.back().m_physicalChannelList.emplace_back();
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
    // Children's
    EXPECT_EQ( m_mappingCfgArray.back().m_ident, "ID1" );
    EXPECT_EQ( m_mappingCfgArray.back().m_pncIdentifier, (uint32_t)11 );
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.size(), (uint32_t)1 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_MAPPING_IDENT_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_IDENTIFIER_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_PHY_CHANNEL_PATH].m_parseState, ENmConfigParseState::notParsed );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_MAPPING_PATH].m_parseState, ENmConfigParseState::notParsed );
    // No update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_PNC_MAPPING_PATH );
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_InvalidPathFail)
{
    bool result;
    // Invalid path
    m_jsImp.m_currentNodePath = "aaa";
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_FALSE(result);
}

// ### setDefaultValue is called
TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_with_set_bool_default)
{
    bool result;
    const ara::core::String path = CS_PARTICIPATION_PATH;
    // Prepare before test
    // With bool default
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_UDP_CLUSTER_PATH].m_parseState = ENmConfigParseState::valid;
    //m_jsImp.m_parsedConfigInfoMap[CS_PARTICIPATION_PATH].m_parseState = ENmConfigParseState::notParsed;  // bool default value use
    m_jsImp.m_parsedConfigInfoMap[CS_NW_CONFIG_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_CVB_POSITION_PATH].m_parseState = ENmConfigParseState::valid;            // int32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_IMMEDIATE_CYCLE_TIME_PATH].m_parseState = ENmConfigParseState::valid;    // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_IMMEDIATE_TRANSMISSIONS_PATH].m_parseState = ENmConfigParseState::valid; // uint32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_MSG_CYC_TIME_PATH].m_parseState = ENmConfigParseState::valid;            // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_NW_TIMEOUT_PATH].m_parseState = ENmConfigParseState::valid;              // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_NID_POSITION_PATH].m_parseState = ENmConfigParseState::valid;            // int32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_REP_MSG_TIME_PATH].m_parseState = ENmConfigParseState::valid;            // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_USER_DATA_LENGTH_PATH].m_parseState = ENmConfigParseState::valid;        // int32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_USER_DATA_OFFSET_PATH].m_parseState = ENmConfigParseState::valid;        // uint32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_BUS_SLEEP_TIME_PATH].m_parseState = ENmConfigParseState::valid;          // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_UDP_NODE_PATH].m_parseState = ENmConfigParseState::valid;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<bool&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_with_set_int32_default)
{
    bool result;
    const ara::core::String path = CS_CVB_POSITION_PATH;
    // Prepare before test
    // With int32_t default
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_UDP_CLUSTER_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_PARTICIPATION_PATH].m_parseState = ENmConfigParseState::valid;  // bool default value
    m_jsImp.m_parsedConfigInfoMap[CS_NW_CONFIG_PATH].m_parseState = ENmConfigParseState::valid;
    // m_jsImp.m_parsedConfigInfoMap[CS_CVB_POSITION_PATH].m_parseState = ENmConfigParseState::notParsed;     // int32 default value use
    m_jsImp.m_parsedConfigInfoMap[CS_IMMEDIATE_CYCLE_TIME_PATH].m_parseState = ENmConfigParseState::valid;    // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_IMMEDIATE_TRANSMISSIONS_PATH].m_parseState = ENmConfigParseState::valid; // uint32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_MSG_CYC_TIME_PATH].m_parseState = ENmConfigParseState::valid;            // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_NW_TIMEOUT_PATH].m_parseState = ENmConfigParseState::valid;              // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_NID_POSITION_PATH].m_parseState = ENmConfigParseState::valid;            // int32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_REP_MSG_TIME_PATH].m_parseState = ENmConfigParseState::valid;            // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_USER_DATA_LENGTH_PATH].m_parseState = ENmConfigParseState::valid;        // int32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_USER_DATA_OFFSET_PATH].m_parseState = ENmConfigParseState::valid;        // uint32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_BUS_SLEEP_TIME_PATH].m_parseState = ENmConfigParseState::valid;          // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_UDP_NODE_PATH].m_parseState = ENmConfigParseState::valid;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<int32_t&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_with_set_double_default)
{
    bool result;
    const ara::core::String path = CS_MSG_CYC_TIME_PATH;
    // Prepare before test
    // With double default
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_UDP_CLUSTER_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_PARTICIPATION_PATH].m_parseState = ENmConfigParseState::valid;  // bool default value
    m_jsImp.m_parsedConfigInfoMap[CS_NW_CONFIG_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_CVB_POSITION_PATH].m_parseState = ENmConfigParseState::valid;            // int32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_IMMEDIATE_CYCLE_TIME_PATH].m_parseState = ENmConfigParseState::valid;    // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_IMMEDIATE_TRANSMISSIONS_PATH].m_parseState = ENmConfigParseState::valid; // uint32 default value
    // m_jsImp.m_parsedConfigInfoMap[CS_MSG_CYC_TIME_PATH].m_parseState = ENmConfigParseState::notParsed;     // double default value use
    m_jsImp.m_parsedConfigInfoMap[CS_NW_TIMEOUT_PATH].m_parseState = ENmConfigParseState::valid;              // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_NID_POSITION_PATH].m_parseState = ENmConfigParseState::valid;            // int32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_REP_MSG_TIME_PATH].m_parseState = ENmConfigParseState::valid;            // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_USER_DATA_LENGTH_PATH].m_parseState = ENmConfigParseState::valid;        // int32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_USER_DATA_OFFSET_PATH].m_parseState = ENmConfigParseState::valid;        // uint32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_BUS_SLEEP_TIME_PATH].m_parseState = ENmConfigParseState::valid;          // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_UDP_NODE_PATH].m_parseState = ENmConfigParseState::valid;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<double&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_with_set_uint32_default)
{
    bool result;
    const ara::core::String path = CS_USER_DATA_OFFSET_PATH;
    // Prepare before test
    // With uint32_t default
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_UDP_CLUSTER_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_PARTICIPATION_PATH].m_parseState = ENmConfigParseState::valid;  // bool default value
    m_jsImp.m_parsedConfigInfoMap[CS_NW_CONFIG_PATH].m_parseState = ENmConfigParseState::valid;
    m_jsImp.m_parsedConfigInfoMap[CS_CVB_POSITION_PATH].m_parseState = ENmConfigParseState::valid;            // int32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_IMMEDIATE_CYCLE_TIME_PATH].m_parseState = ENmConfigParseState::valid;    // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_IMMEDIATE_TRANSMISSIONS_PATH].m_parseState = ENmConfigParseState::valid; // uint32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_MSG_CYC_TIME_PATH].m_parseState = ENmConfigParseState::valid;            // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_NW_TIMEOUT_PATH].m_parseState = ENmConfigParseState::valid;              // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_NID_POSITION_PATH].m_parseState = ENmConfigParseState::valid;            // int32 default value
    m_jsImp.m_parsedConfigInfoMap[CS_REP_MSG_TIME_PATH].m_parseState = ENmConfigParseState::valid;            // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_USER_DATA_LENGTH_PATH].m_parseState = ENmConfigParseState::valid;        // int32 default value
    // m_jsImp.m_parsedConfigInfoMap[CS_USER_DATA_OFFSET_PATH].m_parseState = ENmConfigParseState::notParsed; // uint32 default value use
    m_jsImp.m_parsedConfigInfoMap[CS_BUS_SLEEP_TIME_PATH].m_parseState = ENmConfigParseState::valid;          // double default value
    m_jsImp.m_parsedConfigInfoMap[CS_UDP_NODE_PATH].m_parseState = ENmConfigParseState::valid;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<uint32_t&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_TRUE(result);
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_obj_with_ParameterOmittedWithoutDefault)
{
    bool result;
    // Prepare before test
    // With default & UdpNmCluster.networkConfiguration <obj>
    m_jsImp.m_currentNodePath = CS_NW_CONFIG_PATH;
//    m_jsImp.m_parsedConfigInfoMap[CS_IPV4MADDR_PATH].m_parseState = ENmConfigParseState::notParsed;   // Default value req
    m_jsImp.m_parsedConfigInfoMap[CS_UDP_PORT_PATH].m_parseState = ENmConfigParseState::valid;
    m_udpNmClusterArray.emplace_back();
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_FALSE(result);
    // Children's
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IPV4MADDR_PATH].m_parseState, ENmConfigParseState::invalid );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_UDP_PORT_PATH].m_parseState, ENmConfigParseState::valid );
    // Self
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_NW_CONFIG_PATH].m_parseState, ENmConfigParseState::invalid );
    // Update current path
    EXPECT_EQ( m_jsImp.m_currentNodePath, CS_UDP_CLUSTER_PATH );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, CloseObjectAndLeaveSubnode_array_with_ParameterOmittedWithoutDefault)
{
    bool result;
    // Prepare before test
    // With default & NmInstantiation <array>
    m_jsImp.m_currentNodePath = CS_INSTANTIATION_PATH;
    m_jsImp.m_parsedConfigInfoMap[CS_INSTANTIATION_PATH].m_parseState = ENmConfigParseState::valid;
//    m_jsImp.m_parsedConfigInfoMap[CS_SERVICE_ID_PATH].m_parseState = ENmConfigParseState::notParsed;   // Default value req
    m_nmInstantiationArray.emplace_back();
    // Test
    result = m_jsImp.CloseObjectAndLeaveSubnode();
    EXPECT_FALSE(result);
    // Children's
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_SERVICE_ID_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PARTIAL_NETWORK_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IDENT_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_VLAN_PATH].m_parseState, ENmConfigParseState::notParsed );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IPV4ADDR_PATH].m_parseState, ENmConfigParseState::notParsed );
    // Self (Does not change here)
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_INSTANTIATION_PATH].m_parseState, ENmConfigParseState::valid );
    // removed array
    EXPECT_EQ( m_nmInstantiationArray.size(), (uint32_t)0 );
}
// ###

TEST_F(CNmJsonStorerImpTest, removeArrayElement_NmInstantiation)
{
    bool result;
    const ara::core::String path = CS_INSTANTIATION_PATH;
    // NmInstantiation
    m_nmInstantiationArray.emplace_back();
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_TRUE(result);
    EXPECT_EQ( m_nmInstantiationArray.size(), (uint32_t)0 );
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_NmInstantiationIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_INSTANTIATION_PATH;
    // NmInstantiation
    EXPECT_EQ( m_nmInstantiationArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_partialNetwork)
{
    bool result;
    const ara::core::String path = CS_PARTIAL_NETWORK_PATH;
    // NmInstantiation.partialNetwork
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_TRUE(result);
    EXPECT_EQ( m_nmInstantiationArray.back().m_partialNetworkList.size(), (uint32_t)0 );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_partialNetwork_with_partialNetworkIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PARTIAL_NETWORK_PATH;
    // NmInstantiation.partialNetwork
    m_nmInstantiationArray.emplace_back();
    EXPECT_EQ( m_nmInstantiationArray.back().m_partialNetworkList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_partialNetwork_with_NmInstantiationIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PARTIAL_NETWORK_PATH;
    // NmInstantiation.partialNetwork
    EXPECT_EQ( m_nmInstantiationArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_vlan)
{
    bool result;
    const ara::core::String path = CS_VLAN_PATH;
    // NmInstantiation.vlan
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_vlanList.emplace_back();
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_TRUE(result);
    EXPECT_EQ( m_nmInstantiationArray.back().m_vlanList.size(), (uint32_t)0 );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_vlan_with_vlanIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_VLAN_PATH;
    // NmInstantiation.vlan
    m_nmInstantiationArray.emplace_back();
    EXPECT_EQ( m_nmInstantiationArray.back().m_vlanList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_vlan_with_NmInstantiationIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_VLAN_PATH;
    // NmInstantiation.vlan
    EXPECT_EQ( m_nmInstantiationArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_UdpNmCluster)
{
    bool result;
    const ara::core::String path = CS_UDP_CLUSTER_PATH;
    // UdpNmCluster
    m_udpNmClusterArray.emplace_back();
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_UdpNmCluster_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_UDP_CLUSTER_PATH;
    // UdpNmCluster
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_UdpNmNode)
{
    bool result;
    const ara::core::String path = CS_UDP_NODE_PATH;
    // UdpNmCluster.UdpNmNode
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.size(), (uint32_t)0 );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_UdpNmNode_with_UdpNmNodeIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_UDP_NODE_PATH;
    // UdpNmCluster.UdpNmNode
    m_udpNmClusterArray.emplace_back();
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_UdpNmNode_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_UDP_NODE_PATH;
    // UdpNmCluster.UdpNmNode
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_PncMapping)
{
    bool result;
    const ara::core::String path = CS_PNC_MAPPING_PATH;
    // PncMapping
    m_mappingCfgArray.emplace_back();
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_TRUE(result);
    EXPECT_EQ( m_mappingCfgArray.size(), (uint32_t)0 );
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_PncMapping_with_PncMappingIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PNC_MAPPING_PATH;
    // PncMapping
    EXPECT_EQ( m_mappingCfgArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_physicalChannel)
{
    bool result;
    const ara::core::String path = CS_PNC_PHY_CHANNEL_PATH;
    // PncMapping.physicalChannel
    m_mappingCfgArray.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.emplace_back();
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_TRUE(result);
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.size(), (uint32_t)0 );
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_physicalChannel_with_physicalChannelIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PNC_PHY_CHANNEL_PATH;
    // PncMapping.physicalChannel
    m_mappingCfgArray.emplace_back();
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
     m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_physicalChannel_with_PncMappingIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PNC_PHY_CHANNEL_PATH;
    // PncMapping.physicalChannel
    EXPECT_EQ( m_mappingCfgArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_networkEndpoint)
{
    bool result;
    const ara::core::String path = CS_PNC_PHY_NW_END_PATH;
    // PncMapping.physicalChannel.networkEndpoint
    m_mappingCfgArray.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_TRUE(result);
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.size(), (uint32_t)0 );
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_networkEndpoint_with_networkEndpointIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PNC_PHY_NW_END_PATH;
    // PncMapping.physicalChannel.networkEndpoint
    m_mappingCfgArray.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.emplace_back();
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_networkEndpoint_with_physicalChannelIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PNC_PHY_NW_END_PATH;
    // PncMapping.physicalChannel.networkEndpoint
    m_mappingCfgArray.emplace_back();
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_networkEndpoint_with_PncMappingIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PNC_PHY_NW_END_PATH;
    // PncMapping.physicalChannel.networkEndpoint
    EXPECT_EQ( m_mappingCfgArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, removeArrayElement_networkConfiguration_with_NotArrayFail)
{
    bool result;
    const ara::core::String path = CS_NW_CONFIG_PATH;
    // UdpNmCluster.networkConfiguration <obj>
    // Test
    result = m_jsImp.removeArrayElement(path);
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setDefaultValue_with_uint32_no_default)
{
    bool result;
    const ara::core::String path = CS_SERVICE_ID_PATH;
    // Prepare before test
    m_cfgValueInfo.m_isOptional = true;
    m_cfgValueInfo.m_type = ENmConfigValueType::nmUint32;
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<uint32_t&>())).WillOnce(Return( false ));
    // Test
    result = m_jsImp.setDefaultValue( path, m_cfgValueInfo );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setDefaultValue_with_string_no_default)
{
    bool result;
    const ara::core::String path = CS_IDENT_PATH;
    // Prepare before test
    m_cfgValueInfo.m_isOptional = true;
    m_cfgValueInfo.m_type = ENmConfigValueType::nmString;
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<ara::core::String&>())).WillOnce(Return( false ));
    // Test
    result = m_jsImp.setDefaultValue( path, m_cfgValueInfo );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_int32_nmCbvPosition_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_CVB_POSITION_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, (int32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_int32_nmNidPosition_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_NID_POSITION_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, (int32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_int32_nmUserDataLength_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_USER_DATA_LENGTH_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, (int32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_int32_nmNodeId_with_UdpNmNodeIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_UDP_NODE_ID_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, (int32_t)0 );
    EXPECT_FALSE(result);
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, setValue_int32_nmNodeId_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_UDP_NODE_ID_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, (int32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_int32_InvalidPathFail)
{
    bool result;
    const ara::core::String path = "aaa";
    // Test
    result = m_jsImp.setValue(path, (int32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_uint32_serviceInstanceId_with_NmInstantiationIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_SERVICE_ID_PATH;
    EXPECT_EQ( m_nmInstantiationArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, (uint32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_uint32_udpPort_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_UDP_PORT_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, (uint32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_uint32_nmImmediateNmTransmissions_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_IMMEDIATE_TRANSMISSIONS_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, (uint32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_uint32_nmUserDataOffset_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_USER_DATA_OFFSET_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, (uint32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_uint32_pncIdentifier_with_PncMappingIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PNC_IDENTIFIER_PATH;
    EXPECT_EQ( m_mappingCfgArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, (uint32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_uint32_InvalidPathFail)
{
    bool result;
    const ara::core::String path = "aaa";
    // Test
    result = m_jsImp.setValue(path, (uint32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_double_nmImmediateNmCycleTime_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_IMMEDIATE_CYCLE_TIME_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, 1.0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_double_nmMsgCycleTime_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_MSG_CYC_TIME_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, 1.0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_double_nmNetworkTimeout_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_NW_TIMEOUT_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, 1.0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_double_nmRepeatMessageTime_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_REP_MSG_TIME_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, 1.0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_double_nmWaitBusSleepTime_with_UdpNmNodeIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_BUS_SLEEP_TIME_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, 1.0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_double_nmMsgCycleOffset_with_UdpNmNodeIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_COM_MSG_OFFSET_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, 1.0 );
    EXPECT_FALSE(result);
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, setValue_double_nmMsgCycleOffset_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_COM_MSG_OFFSET_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, 1.0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_double_InvalidPathFail)
{
    bool result;
    const ara::core::String path = "aaa";
    // Test
    result = m_jsImp.setValue(path, 1.0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_bool_nmPncParticipation_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PARTICIPATION_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, true );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_bool_allNmMessagesKeepAwake_with_UdpNmNodeIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_MSG_KEEP_AWAKE_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, true );
    EXPECT_FALSE(result);
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, setValue_bool_allNmMessagesKeepAwake_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_MSG_KEEP_AWAKE_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, true );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_bool_nmPnHandleMultipleNetworkRequests_with_UdpNmNodeIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_MULTIPLE_NETWORK_REQUESTS_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, true );
    EXPECT_FALSE(result);
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, setValue_bool_nmPnHandleMultipleNetworkRequests_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_MULTIPLE_NETWORK_REQUESTS_PATH;
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, true );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_string_ident_with_partialNetworkIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_IDENT_PATH;
    const ara::core::String value = "ID1";
    m_nmInstantiationArray.emplace_back();
    EXPECT_EQ( m_nmInstantiationArray.back().m_partialNetworkList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, value );
    EXPECT_FALSE(result);
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, setValue_string_ident_with_NmInstantiationIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_IDENT_PATH;
    EXPECT_EQ( m_nmInstantiationArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, "ID1" );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_string_ipv4Address_with_vlanIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_IPV4ADDR_PATH;
    const ara::core::String value = "192.168.101.1";
    m_nmInstantiationArray.emplace_back();
    EXPECT_EQ( m_nmInstantiationArray.back().m_vlanList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, value );
    EXPECT_FALSE(result);
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, setValue_string_ipv4Address_with_nmInstantiationIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_IPV4ADDR_PATH;
    const ara::core::String value = "192.168.101.1";
    EXPECT_EQ( m_nmInstantiationArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, value );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_string_ipv4MulticastIpAddress_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_IPV4MADDR_PATH;
    const ara::core::String value = "231.121.122.123";
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, value );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_string_ipv4Address_with_UdpNmNodeIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_COM_IPV4ADDR_PATH;
    const ara::core::String value = "192.168.101.1";
    m_udpNmClusterArray.emplace_back();
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, value );
    EXPECT_FALSE(result);
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, setValue_string_ipv4Address_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_COM_IPV4ADDR_PATH;
    const ara::core::String value = "192.168.101.1";
    EXPECT_EQ( m_udpNmClusterArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, value );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_string_ident_with_UdpNmClusterIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PNC_MAPPING_IDENT_PATH;
    const ara::core::String value = "ID1";
    EXPECT_EQ( m_mappingCfgArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, value );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_string_ipv4Address_with_networkEndpointIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PNC_PHY_NW_END_IPV4ADDR_PATH;
    const ara::core::String value = "192.168.101.1";
    m_mappingCfgArray.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.emplace_back();
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, value );
    EXPECT_FALSE(result);
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, setValue_string_ipv4Address_with_physicalChannelIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PNC_PHY_NW_END_IPV4ADDR_PATH;
    const ara::core::String value = "192.168.101.1";
    m_mappingCfgArray.emplace_back();
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path,value );
    EXPECT_FALSE(result);
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, setValue_string_ipv4Address_with_PncMappingIsEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PNC_PHY_NW_END_IPV4ADDR_PATH;
    const ara::core::String value = "192.168.101.1";
    EXPECT_EQ( m_mappingCfgArray.size(), (uint32_t)0 );
    // Test
    result = m_jsImp.setValue(path, value );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, setValue_string_InvalidPathFail)
{
    bool result;
    const ara::core::String path = "aaa";
    const ara::core::String value = "bbb";
    // Test
    result = m_jsImp.setValue(path, value );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_nmCbvPosition_0)
{
    bool result;
    const ara::core::String path = CS_CVB_POSITION_PATH;
    // Prepare before test
    // nmCbvPosition = 0
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<int32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddInt32ToObject(CS_CBV_POSITION_KEY, (int32_t)0 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmCbvPosition, 0 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_CVB_POSITION_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_nmCbvPosition_1)
{
    bool result;
    const ara::core::String path = CS_CVB_POSITION_PATH;
    // Prepare before test
    // nmCbvPosition = 1
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<int32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddInt32ToObject(CS_CBV_POSITION_KEY, (int32_t)1 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmCbvPosition, 1 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_CVB_POSITION_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_nmCbvPosition_out_range_Fail)
{
    bool result;
    const ara::core::String path = CS_CVB_POSITION_PATH;
    // Prepare before test
    // nmCbvPosition = 2
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<int32_t>())).WillOnce(Return( false ));
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<int32_t&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddInt32ToObject(CS_CBV_POSITION_KEY, (int32_t)2 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_CVB_POSITION_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_nmNidPosition_0)
{
    bool result;
    const ara::core::String path = CS_NID_POSITION_PATH;
    // Prepare before test
    // nmNidPosition = 0
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<int32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddInt32ToObject(CS_NID_POSITION_KEY, (int32_t)0 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmNidPosition, 0 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_NID_POSITION_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_nmNidPosition_1)
{
    bool result;
    const ara::core::String path = CS_NID_POSITION_PATH;
    // Prepare before test
    // nmNidPosition = 1
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<int32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddInt32ToObject(CS_NID_POSITION_KEY, (int32_t)1 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmNidPosition, 1 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_NID_POSITION_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_nmUserDataLength_0)
{
    bool result;
    const ara::core::String path = CS_USER_DATA_LENGTH_PATH;
    // Prepare before test
    // nmUserDataLength = 0
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_nmUserDataLength = 1;
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<int32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddInt32ToObject(CS_USER_DATA_LENGTH_KEY, (int32_t)0 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmUserDataLength, 0 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_USER_DATA_LENGTH_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_nmNodeId)
{
    bool result;
    const ara::core::String path = CS_UDP_NODE_ID_PATH;
    // Prepare before test
    // nmNodeId = 255
    m_jsImp.m_currentNodePath = CS_UDP_NODE_PATH;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<int32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddInt32ToObject(CS_UDP_NODE_ID_KEY, (int32_t)255 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.back().m_nmNodeId, 255 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_UDP_NODE_ID_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_invalid_path_fail)
{
    bool result;
    // Test
    result = m_jsImp.AddInt32ToObject("aaa", (int32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_invalid_parseState_fail)
{
    bool result;
    const ara::core::String path = CS_CVB_POSITION_PATH;
    // Prepare before test
    // nmCbvPosition = 0
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    m_jsImp.m_parsedConfigInfoMap[CS_CVB_POSITION_PATH].m_parseState = ENmConfigParseState::valid;
    // Test
    result = m_jsImp.AddInt32ToObject(CS_CBV_POSITION_KEY, (int32_t)0 );
    EXPECT_FALSE(result);
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_CVB_POSITION_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_specify_floating_point_for_int32_fail)
{
    bool result;
    const ara::core::String path = CS_CVB_POSITION_PATH;
    // Prepare before test
    // nmCbvPosition = 0.1
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<int32_t&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddDoubleToObject(CS_CBV_POSITION_KEY, 0.1 );
    EXPECT_TRUE(result);
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_specify_floating_point_for_uint32_fail)
{
    bool result;
    const ara::core::String path = CS_SERVICE_ID_PATH;
    // Prepare before test
    // NmInstantiation.serviceInstanceId = 0.1
    m_jsImp.m_currentNodePath = CS_INSTANTIATION_PATH;
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_serviceInstanceId = 1;
    // Test
    result = m_jsImp.AddDoubleToObject( CS_SERVICE_ID_KEY, 0.1 );
    EXPECT_FALSE(result);
    EXPECT_EQ( m_nmInstantiationArray.back().m_serviceInstanceId, (uint32_t)1 );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_specify_string_for_int32_fail)
{
    bool result;
    const ara::core::String path = CS_IDENT_PATH;
    // Prepare before test
    // NmInstantiation.partialNetwork.ident = "ID1"
    m_jsImp.m_currentNodePath = CS_PARTIAL_NETWORK_PATH;
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    m_nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "aaa";
    // Test
    result = m_jsImp.addNumericValueToObject<uint32_t>( CS_IDENT_KEY, 0 );
    EXPECT_FALSE(result);
    EXPECT_EQ( m_nmInstantiationArray.back().m_partialNetworkList.back().m_ident, "aaa" );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_uint32_serviceInstanceId)
{
    bool result;
    const ara::core::String path = CS_SERVICE_ID_PATH;
    // Prepare before test
    // NmInstantiation.serviceInstanceId = 1
    m_jsImp.m_currentNodePath = CS_INSTANTIATION_PATH;
    m_nmInstantiationArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<uint32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddInt32ToObject(CS_SERVICE_ID_KEY, (int32_t)1 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_nmInstantiationArray.back().m_serviceInstanceId, (uint32_t)1 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_SERVICE_ID_PATH].m_parseState, ENmConfigParseState::valid );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_uint32_networkConfiguration_udpPort)
{
    bool result;
    const ara::core::String path = CS_UDP_PORT_PATH;
    // Prepare before test
    // UdpNmCluster.networkConfiguration.udpPort = 8001
    m_jsImp.m_currentNodePath = CS_NW_CONFIG_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<uint32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddInt32ToObject(CS_UDP_PORT_KEY, (int32_t)8001 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_networkConfigurarionList.m_udpPort, (uint32_t)8001 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_UDP_PORT_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_uint32_nmImmediateNmTransmissions)
{
    bool result;
    const ara::core::String path = CS_IMMEDIATE_TRANSMISSIONS_PATH;
    // Prepare before test
    // UdpNmCluster.nmImmediateNmTransmissions = 1
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<uint32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddInt32ToObject(CS_IMMEDIATE_TRANSMISSIONS_KEY, (int32_t)1 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmImmediateNmTransmissions, (uint32_t)1 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IMMEDIATE_TRANSMISSIONS_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_uint32_nmUserDataOffset)
{
    bool result;
    const ara::core::String path = CS_USER_DATA_OFFSET_PATH;
    // Prepare before test
    // UdpNmCluster.nmUserDataOffset = 1
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<uint32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddInt32ToObject(CS_USER_DATA_OFFSET_KEY, (int32_t)1 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmUserDataOffset, (uint32_t)1 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_USER_DATA_OFFSET_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_uint32_pncVectorLength)
{
    bool result;
    const ara::core::String path = CS_PNC_VECTOR_LENGTH_PATH;
    // Prepare before test
    // pncVectorLength = 4
    m_jsImp.m_currentNodePath = "";
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<uint32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddInt32ToObject(CS_PNC_VECTOR_LENGTH_KEY, (int32_t)4 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_systemCfg.m_pncVectorLength, (uint32_t)4 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_VECTOR_LENGTH_PATH].m_parseState, ENmConfigParseState::valid );
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_uint32_pncVectorOffset)
{
    bool result;
    const ara::core::String path = CS_PNC_VECTOR_OFFSET_PATH;
    // Prepare before test
    // pncVectorOffset = 3
    m_jsImp.m_currentNodePath = "";
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<uint32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddInt32ToObject(CS_PNC_VECTOR_OFFSET_KEY, (int32_t)3 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_systemCfg.m_pncVectorOffset, (uint32_t)3 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_VECTOR_OFFSET_PATH].m_parseState, ENmConfigParseState::valid );
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToObject_uint32_PncMapping_pncIdentifier)
{
    bool result;
    const ara::core::String path = CS_PNC_IDENTIFIER_PATH;
    // Prepare before test
    // PncMapping.pncIdentifier = 33
    m_jsImp.m_currentNodePath = CS_PNC_MAPPING_PATH;
    m_mappingCfgArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<uint32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddInt32ToObject(CS_PNC_IDENTIFIER_KEY, (int32_t)33 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_mappingCfgArray.back().m_pncIdentifier, (uint32_t)33 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_IDENTIFIER_PATH].m_parseState, ENmConfigParseState::valid );
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddDoubleToObject_pncPrepareSleepTimer)
{
    bool result;
    const ara::core::String path = CS_PREPARE_SLEEP_TIMER_PATH;
    // Prepare before test
    // pncPrepareSleepTimer = 1.0
    m_jsImp.m_currentNodePath = "";
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<double>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddDoubleToObject(CS_PREPARE_SLEEP_TIMER_KEY, 1.0 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_MachineDesginCfg.m_pncPrepareSleepTimer, 1.0 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PREPARE_SLEEP_TIMER_PATH].m_parseState, ENmConfigParseState::valid );
}

TEST_F(CNmJsonStorerImpTest, AddDoubleToObject_pnResetTimer)
{
    bool result;
    const ara::core::String path = CS_RESET_TIMER_PATH;
    // Prepare before test
    // pnResetTimer = 6.5
    m_jsImp.m_currentNodePath = "";
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<double>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddDoubleToObject(CS_RESET_TIMER_KEY, 6.5 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_MachineDesginCfg.m_pnResetTimer, 6.5 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_RESET_TIMER_PATH].m_parseState, ENmConfigParseState::valid );
}

TEST_F(CNmJsonStorerImpTest, AddDoubleToObject_nmImmediateNmCycleTime)
{
    bool result;
    const ara::core::String path = CS_IMMEDIATE_CYCLE_TIME_PATH;
    // Prepare before test
    // UdpNmCluster.nmImmediateNmCycleTime = 1.1
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<double>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddDoubleToObject(CS_IMMEDIATE_CYCLE_TIME_KEY, 1.1 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmImmediateNmCycleTime, 1.1 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IMMEDIATE_CYCLE_TIME_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddDoubleToObject_nmMsgCycleTime)
{
    bool result;
    const ara::core::String path = CS_MSG_CYC_TIME_PATH;
    // Prepare before test
    // UdpNmCluster.nmMsgCycleTime = 3.3
    m_jsImp.m_parsedConfigInfoMap[CS_MSG_CYC_TIME_PATH].m_parseState = ENmConfigParseState::notParsed;
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    // Test
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<double>())).WillOnce(Return( true ));
    result = m_jsImp.AddDoubleToObject(CS_MSG_CYC_TIME_KEY, 3.3 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmMsgCycleTime, 3.3 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_MSG_CYC_TIME_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddDoubleToObject_nmNetworkTimeout)
{
    bool result;
    const ara::core::String path = CS_NW_TIMEOUT_PATH;
    // Prepare before test
    // UdpNmCluster.nmNetworkTimeout = 4.4
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<double>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddDoubleToObject(CS_NW_TIMEOUT_KEY, 4.4 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmNetworkTimeout, 4.4 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_NW_TIMEOUT_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddDoubleToObject_nmRepeatMessageTime)
{
    bool result;
    const ara::core::String path = CS_REP_MSG_TIME_PATH;
    // Prepare before test
    // UdpNmCluster.nmRepeatMessageTime = 5.5
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<double>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddDoubleToObject(CS_REP_MSG_TIME_KEY, 5.5 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmRepeatMessageTime, 5.5 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_REP_MSG_TIME_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddDoubleToObject_nmWaitBusSleepTime)
{
    bool result;
    const ara::core::String path = CS_BUS_SLEEP_TIME_PATH;
    // Prepare before test
    // UdpNmCluster.nmWaitBusSleepTime = 6.6
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<double>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddDoubleToObject(CS_BUS_SLEEP_TIME_KEY, 6.6 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmWaitBusSleepTime, 6.6 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_BUS_SLEEP_TIME_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddDoubleToObject_nmMsgCycleOffset)
{
    bool result;
    const ara::core::String path = CS_COM_MSG_OFFSET_PATH;
    // Prepare before test
    // UdpNmCluster.UdpNmNode.nmMsgCycleOffset = 0.0
    m_jsImp.m_currentNodePath = CS_UDP_NODE_PATH;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<double>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddDoubleToObject(CS_COM_MSG_OFFSET_KEY, 0.0 );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset, 0.0 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_COM_MSG_OFFSET_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_partialNetwork_ident)
{
    bool result;
    const ara::core::String path = CS_IDENT_PATH;
    // Prepare before test
    // NmInstantiation.partialNetwork.ident = "PNID1"
    m_jsImp.m_currentNodePath = CS_PARTIAL_NETWORK_PATH;
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<const ara::core::String&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddStringToObject(CS_IDENT_KEY, "PNID1" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_nmInstantiationArray.back().m_partialNetworkList.back().m_ident, "PNID1" );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IDENT_PATH].m_parseState, ENmConfigParseState::valid );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_vlan_ipv4Address )
{
    bool result;
    const ara::core::String path = CS_IPV4ADDR_PATH;
    // Prepare before test
    // NmInstantiation.vlan.ipv4Address = "101.102.103.104"
    m_jsImp.m_currentNodePath = CS_VLAN_PATH;
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_vlanList.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<const ara::core::String&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddStringToObject(CS_IPV4ADDR_KEY, "101.102.103.104" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_nmInstantiationArray.back().m_vlanList.back().m_ipv4Address, "101.102.103.104" );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IPV4ADDR_PATH].m_parseState, ENmConfigParseState::valid );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_networkConfiguration_ipv4MulticastIpAddress )
{
    bool result;
    const ara::core::String path = CS_IPV4MADDR_PATH;
    // Prepare before test
    // UdpNmCluster.networkConfiguration.ipv4MulticastIpAddress = "231.121.122.123"
    m_jsImp.m_currentNodePath = CS_NW_CONFIG_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<const ara::core::String&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddStringToObject(CS_IPV4MADDR_KEY, "231.121.122.123" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_networkConfigurarionList.m_ipv4MulticastIpAddress, "231.121.122.123" );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IPV4MADDR_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_communicationConnector_ipv4Address )
{
    bool result;
    const ara::core::String path = CS_COM_IPV4ADDR_PATH;
    // Prepare before test
    // UdpNmCluster.UdpNmNode.communicationConnector.ipv4Address = "116.126.127.128"
    m_jsImp.m_currentNodePath = CS_COM_CONNECTOR_PATH;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<const ara::core::String&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddStringToObject(CS_COM_IPV4ADDR_KEY, "116.126.127.128" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_udpNmNodeList.back().m_ipv4Address, "116.126.127.128" );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_COM_IPV4ADDR_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_PncMapping_ident)
{
    bool result;
    const ara::core::String path = CS_PNC_MAPPING_IDENT_PATH;
    // Prepare before test
    // PncMapping.ident = "PNCID2"
    m_jsImp.m_currentNodePath = CS_PNC_MAPPING_PATH;
    m_mappingCfgArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<const ara::core::String&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddStringToObject(CS_PNC_MAPPING_IDENT_KEY, "PNCID2" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_mappingCfgArray.back().m_ident, "PNCID2" );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_MAPPING_IDENT_PATH].m_parseState, ENmConfigParseState::valid );
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_networkEndpoint_ipv4Address)
{
    bool result;
    const ara::core::String path = CS_PNC_PHY_NW_END_IPV4ADDR_PATH;
    // Prepare before test
    // PncMapping.physicalChannel.networkEndpoint.ipv4Address = "116.126.127.128"
    m_jsImp.m_currentNodePath = CS_PNC_PHY_NW_END_PATH;
    m_mappingCfgArray.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.emplace_back();
    m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<const ara::core::String&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddStringToObject(CS_PNC_PHY_NW_END_IPV4ADDR_KEY, "116.126.127.128" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address, "116.126.127.128" );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PNC_PHY_NW_END_IPV4ADDR_PATH].m_parseState, ENmConfigParseState::valid );
    m_mappingCfgArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_uint32_hex_serviceInstanceId)
{
    bool result;
    const ara::core::String path = CS_SERVICE_ID_PATH;
    // Prepare before test
    // NmInstantiation.serviceInstanceId = "0x01"
    m_jsImp.m_currentNodePath = CS_INSTANTIATION_PATH;
    m_nmInstantiationArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<uint32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddStringToObject(CS_SERVICE_ID_KEY, "0x01" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_nmInstantiationArray.back().m_serviceInstanceId, (uint32_t)1 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_SERVICE_ID_PATH].m_parseState, ENmConfigParseState::valid );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_uint32_hex_serviceInstanceIdEmptyFail)
{
    bool result;
    const ara::core::String path = CS_SERVICE_ID_PATH;
    // Prepare before test
    // NmInstantiation.serviceInstanceId = ""
    m_jsImp.m_currentNodePath = CS_INSTANTIATION_PATH;
    m_nmInstantiationArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<uint32_t>())).Times(0);
    // Test
    result = m_jsImp.AddStringToObject(CS_SERVICE_ID_KEY, "" );
    EXPECT_FALSE(result);
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_SERVICE_ID_PATH].m_parseState, ENmConfigParseState::invalid );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_int32_hex_CbvPosition)
{
    bool result;
    const ara::core::String path = CS_CVB_POSITION_PATH;
    // Prepare before test
    // UdpNmCluster.nmCbvPosition = "0x01"
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<int32_t>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddStringToObject(CS_CBV_POSITION_KEY , "0x01" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_udpNmClusterArray.back().m_nmCbvPosition, (int32_t)1 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_CVB_POSITION_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_int32_hex_CbvPositionEmptyFail)
{
    bool result;
    const ara::core::String path = CS_CVB_POSITION_PATH;
    // Prepare before test
    // UdpNmCluster.nmCbvPosition = ""
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<int32_t>())).Times(0);
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<int32_t&>())).WillOnce(Return( true ));
    // Test (default value will be set)
    result = m_jsImp.AddStringToObject(CS_CBV_POSITION_KEY , "" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_CVB_POSITION_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_int32_hex_CbvPositionOverflowFail)
{
    bool result;
    const ara::core::String path = CS_CVB_POSITION_PATH;
    // Prepare before test
    // UdpNmCluster.nmCbvPosition = "0xFFFFFFFFFFFFFFFFF"
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<int32_t>())).Times(0);
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<int32_t&>())).WillOnce(Return( true ));
    // Test (default value will be set)
    result = m_jsImp.AddStringToObject(CS_CBV_POSITION_KEY , "0xFFFFFFFFFFFFFFFFF" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_CVB_POSITION_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_double_hex_PrepareSleepTimer)
{
    bool result;
    const ara::core::String path = CS_PREPARE_SLEEP_TIMER_PATH;
    // Prepare before test
    // pncPrepareSleepTimer = "0x05"
    m_jsImp.m_currentNodePath = "";
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<double>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddStringToObject(CS_PREPARE_SLEEP_TIMER_KEY , "0x05" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_MachineDesginCfg.m_pncPrepareSleepTimer,  5.0 );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PREPARE_SLEEP_TIMER_PATH].m_parseState, ENmConfigParseState::valid );
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_double_hex_PrepareSleepTimerEmptyFail)
{
    bool result;
    const ara::core::String path = CS_PREPARE_SLEEP_TIMER_PATH;
    // Prepare before test
    // pncPrepareSleepTimer = """
    m_jsImp.m_currentNodePath = "";
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<double>())).Times(0);
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<double&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddStringToObject(CS_PREPARE_SLEEP_TIMER_KEY , "" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PREPARE_SLEEP_TIMER_PATH].m_parseState, ENmConfigParseState::valid );
}

TEST_F(CNmJsonStorerImpTest, isHex_double_hex_PrepareSleepTimerOtherThanNumbersFail)
{
    bool result;
    const ara::core::String path = CS_PREPARE_SLEEP_TIMER_PATH;
    // Prepare before test
    // pncPrepareSleepTimer = """
    m_jsImp.m_currentNodePath = "";
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<double>())).Times(0);
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<double&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddStringToObject(CS_PREPARE_SLEEP_TIMER_KEY , "0xGHQ" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PREPARE_SLEEP_TIMER_PATH].m_parseState, ENmConfigParseState::valid );
}

TEST_F(CNmJsonStorerImpTest, isHex_double_hex_PrepareSleepTimerOtherThanHexdecFail)
{
    bool result;
    const ara::core::String path = CS_PREPARE_SLEEP_TIMER_PATH;
    // Prepare before test
    // pncPrepareSleepTimer = """
    m_jsImp.m_currentNodePath = "";
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<double>())).Times(0);
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<double&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddStringToObject(CS_PREPARE_SLEEP_TIMER_KEY , "0x" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PREPARE_SLEEP_TIMER_PATH].m_parseState, ENmConfigParseState::valid );
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_bool_nmPncParticipation_UnacceptableTypeFail)
{
    bool result;
    const ara::core::String path = CS_PARTICIPATION_PATH;
    // Prepare before test
    // UdpNmCluster.nmPncParticipation "true"
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<bool>())).Times(0);
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<bool&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddStringToObject(CS_PARTICIPATION_KEY, "true" );
    EXPECT_TRUE(result);
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PARTICIPATION_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_InvalidPathFail)
{
    bool result;
    const ara::core::String path = CS_SERVICE_ID_PATH;
    // Prepare before test
    // NmInstantiation.aaa = "bbb"
    m_jsImp.m_currentNodePath = CS_INSTANTIATION_PATH;
    m_nmInstantiationArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<const ara::core::String&>())).Times(0);
    // Test
    result = m_jsImp.AddStringToObject("aaa", "bbb" );
    EXPECT_FALSE(result);
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_partialNetwork_ident_ParsedFail)
{
    bool result;
    const ara::core::String path = CS_IDENT_PATH;
    // Prepare before test
    // NmInstantiation.partialNetwork.ident = "PNID1"
    m_jsImp.m_currentNodePath = CS_PARTIAL_NETWORK_PATH;
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    m_jsImp.m_parsedConfigInfoMap[CS_IDENT_PATH].m_parseState = ENmConfigParseState::valid;
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<const ara::core::String&>())).Times(0);
    // Test
    result = m_jsImp.AddStringToObject(CS_IDENT_KEY, "PNID1" );
    EXPECT_FALSE(result);
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_IDENT_PATH].m_parseState, ENmConfigParseState::valid );
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddStringToObject_partialNetwork_ident_valueNullFail)
{
    bool result;
    const ara::core::String path = CS_IDENT_PATH;
    // Prepare before test
    // NmInstantiation.partialNetwork.ident = nullptr
    m_jsImp.m_currentNodePath = CS_PARTIAL_NETWORK_PATH;
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<const ara::core::String&>())).Times(0);
    // Test
    result = m_jsImp.AddStringToObject(CS_IDENT_KEY, nullptr );
    EXPECT_FALSE(result);
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddBoolToObject_nmPncParticipation_true)
{
    bool result;
    const ara::core::String path = CS_PARTICIPATION_PATH;
    // Prepare before test
    // UdpNmCluster.nmPncParticipation true
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<bool>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddBoolToObject(CS_PARTICIPATION_KEY, true );
    EXPECT_TRUE(result);
    EXPECT_TRUE( m_udpNmClusterArray.back().m_nmPncParticipation );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PARTICIPATION_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddBoolToObject_nmPncParticipation_false)
{
    bool result;
    const ara::core::String path = CS_PARTICIPATION_PATH;
    // Prepare before test
    // UdpNmCluster.nmPncParticipation true
    m_jsImp.m_currentNodePath = CS_UDP_CLUSTER_PATH;
    m_udpNmClusterArray.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<bool>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddBoolToObject(CS_PARTICIPATION_KEY, false );
    EXPECT_TRUE(result);
    EXPECT_FALSE( m_udpNmClusterArray.back().m_nmPncParticipation );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_PARTICIPATION_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddBoolToObject_allNmMessagesKeepAwake_true)
{
    bool result;
    const ara::core::String path = CS_MSG_KEEP_AWAKE_PATH;
    // Prepare before test
    // UdpNmCluster.UdpNmNode.allNmMessagesKeepAwake true
    m_jsImp.m_currentNodePath = CS_UDP_NODE_PATH;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<bool>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddBoolToObject(CS_MSG_KEEP_AWAKE_KEY, true );
    EXPECT_TRUE(result);
    EXPECT_TRUE( m_udpNmClusterArray.back().m_udpNmNodeList.back().m_allNmMessagesKeepAwake );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_MSG_KEEP_AWAKE_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddBoolToObject_allNmMessagesKeepAwake_false)
{
    bool result;
    const ara::core::String path = CS_MSG_KEEP_AWAKE_PATH;
    // Prepare before test
    // UdpNmCluster.UdpNmNode.allNmMessagesKeepAwake false
    m_jsImp.m_currentNodePath = CS_UDP_NODE_PATH;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<bool>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddBoolToObject(CS_MSG_KEEP_AWAKE_KEY, false );
    EXPECT_TRUE(result);
    EXPECT_FALSE( m_udpNmClusterArray.back().m_udpNmNodeList.back().m_allNmMessagesKeepAwake );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_MSG_KEEP_AWAKE_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}
TEST_F(CNmJsonStorerImpTest, AddBoolToObject_nmPnHandleMultipleNetworkRequests_true)
{
    bool result;
    const ara::core::String path = CS_MULTIPLE_NETWORK_REQUESTS_PATH;
    // Prepare before test
    // UdpNmCluster.UdpNmNode.nmPnHandleMultipleNetworkRequests true
    m_jsImp.m_currentNodePath = CS_UDP_NODE_PATH;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<bool>())).WillOnce(Return( true ));

    // Test
    result = m_jsImp.AddBoolToObject(CS_MULTIPLE_NETWORK_REQUESTS_KEY, true );
    EXPECT_TRUE(result);
    EXPECT_TRUE( m_udpNmClusterArray.back().m_udpNmNodeList.back().m_nmPnHandleMultipleNetworkRequests );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_MULTIPLE_NETWORK_REQUESTS_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddBoolToObject_nmPnHandleMultipleNetworkRequests_false)
{
    bool result;
    const ara::core::String path = CS_MULTIPLE_NETWORK_REQUESTS_PATH;
    // Prepare before test
    // UdpNmCluster.UdpNmNode.nmPnHandleMultipleNetworkRequests false
    m_jsImp.m_currentNodePath = CS_UDP_NODE_PATH;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<bool>())).WillOnce(Return( true ));

    // Test
    result = m_jsImp.AddBoolToObject(CS_MULTIPLE_NETWORK_REQUESTS_KEY, false );
    EXPECT_TRUE(result);
    EXPECT_FALSE( m_udpNmClusterArray.back().m_udpNmNodeList.back().m_nmPnHandleMultipleNetworkRequests );
    EXPECT_EQ( m_jsImp.m_parsedConfigInfoMap[CS_MULTIPLE_NETWORK_REQUESTS_PATH].m_parseState, ENmConfigParseState::valid );
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddBoolToObject_invaliPathFail)
{
    bool result;
    const ara::core::String path = CS_MSG_KEEP_AWAKE_PATH;
    // Prepare before test
    // UdpNmCluster.UdpNmNode.allNmMessagesKeepAwake false
    m_jsImp.m_currentNodePath = CS_UDP_NODE_PATH;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<bool>())).Times(0);
    // Test
    result = m_jsImp.AddBoolToObject("aaa", true );
    EXPECT_FALSE(result);
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddBoolToObject_allNmMessagesKeepAwake_stateIsNotNotParsedFail)
{
    bool result;
    const ara::core::String path = CS_MSG_KEEP_AWAKE_PATH;
    // Prepare before test
    // UdpNmCluster.UdpNmNode.allNmMessagesKeepAwake true
    m_jsImp.m_currentNodePath = CS_UDP_NODE_PATH;
    m_udpNmClusterArray.emplace_back();
    m_udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    m_jsImp.m_parsedConfigInfoMap[CS_MSG_KEEP_AWAKE_PATH].m_parseState = ENmConfigParseState::invalid;
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<bool>())).Times(0);
    // Test
    result = m_jsImp.AddBoolToObject(CS_MSG_KEEP_AWAKE_KEY, true );
    EXPECT_FALSE(result);
    m_udpNmClusterArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddBoolToObject_ident_UnacceptableTypeFailHasNoDefaultValue)
{
    bool result;
    const ara::core::String path = CS_IDENT_PATH;
    // Prepare before test
    // NmInstantiation.partialNetwork.ident = false
    m_jsImp.m_currentNodePath = CS_PARTIAL_NETWORK_PATH;
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<bool>())).Times(0);
    // Test
    result = m_jsImp.AddBoolToObject(CS_IDENT_KEY, false);
    EXPECT_FALSE(result);
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddBoolToObject_ident_UnacceptableTypeFailHasDefaultValue)
{
    bool result;
    const ara::core::String path = CS_PREPARE_SLEEP_TIMER_PATH;
    // Prepare before test
    // pncPrepareSleepTimer = false
    m_jsImp.m_currentNodePath = "";
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<bool>())).Times(0);
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<double&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.AddBoolToObject(CS_PREPARE_SLEEP_TIMER_KEY, false);
    EXPECT_TRUE(result);
}

TEST_F(CNmJsonStorerImpTest, AddBoolToObject_nameIsNullFail)
{
    bool result;
    const ara::core::String path = CS_IDENT_PATH;
    // Prepare before test
    // NmInstantiation.partialNetwork.(*nullptr) = false
    m_jsImp.m_currentNodePath = CS_PARTIAL_NETWORK_PATH;
    m_nmInstantiationArray.emplace_back();
    m_nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    EXPECT_CALL( m_cfgValidator, checkValidation(path, An<bool>())).Times(0);
    // Test
    result = m_jsImp.AddBoolToObject(nullptr, false );
    EXPECT_FALSE(result);
    m_nmInstantiationArray.clear();
}

TEST_F(CNmJsonStorerImpTest, AddNullToObject_AlwaysTrue)
{
    bool result;
    result = m_jsImp.AddNullToObject( "aaa" );
    EXPECT_TRUE(result);
}

TEST_F(CNmJsonStorerImpTest, AddInt32ToArray_UnexpectedCall)
{
    bool result;
    result = m_jsImp.AddInt32ToArray( (int32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, AddDoubleToArray_UnexpectedCall)
{
    bool result;
    result = m_jsImp.AddDoubleToArray( 0.0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, AddStringToArray_UnexpectedCall)
{
    bool result;
    result = m_jsImp.AddStringToArray( "aaa" );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, AddBoolToArray_UnexpectedCall)
{
    bool result;
    result = m_jsImp.AddBoolToArray( true );
    EXPECT_FALSE(result);
}

TEST_F(CNmJsonStorerImpTest, AddNullToArray_UnexpectedCall)
{
    bool result;
    result = m_jsImp.AddNullToArray();
    EXPECT_TRUE(result);
}

TEST_F(CNmJsonStorerImpTest, complementUnspecifiedConfigs_pncPrepareSleepTimer)
{
    bool result;
    const ara::core::String path = CS_PREPARE_SLEEP_TIMER_PATH;
    // Prepare before test
    // Set pncPrepareSleepTimer default
    for ( auto& parsedConfigInfo : m_jsImp.m_parsedConfigInfoMap)
    {
        if( parsedConfigInfo.first != CS_PREPARE_SLEEP_TIMER_PATH ) {
            parsedConfigInfo.second.m_parseState = ENmConfigParseState::valid;
        }
    }
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<double&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.complementUnspecifiedConfigs();
    EXPECT_TRUE(result);
}

TEST_F(CNmJsonStorerImpTest, complementUnspecifiedConfigs_pnResetTimer)
{
    bool result;
    const ara::core::String path = CS_RESET_TIMER_PATH;
    // Prepare before test
    // Set pnResetTimer default
    for ( auto& parsedConfigInfo : m_jsImp.m_parsedConfigInfoMap)
    {
        if( parsedConfigInfo.first != CS_RESET_TIMER_PATH ) {
            parsedConfigInfo.second.m_parseState = ENmConfigParseState::valid;
        }
    }
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<double&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.complementUnspecifiedConfigs();
    EXPECT_TRUE(result);
}

TEST_F(CNmJsonStorerImpTest, complementUnspecifiedConfigs_pncVectorLength)
{
    bool result;
    const ara::core::String path = CS_PNC_VECTOR_LENGTH_PATH;
    // Prepare before test
    // Set pncVectorLength default
    for ( auto& parsedConfigInfo : m_jsImp.m_parsedConfigInfoMap)
    {
        if( parsedConfigInfo.first != CS_PNC_VECTOR_LENGTH_PATH ) {
            parsedConfigInfo.second.m_parseState = ENmConfigParseState::valid;
        }
    }
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<uint32_t&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.complementUnspecifiedConfigs();
    EXPECT_TRUE(result);
}

TEST_F(CNmJsonStorerImpTest, complementUnspecifiedConfigs_pncVectorOffset)
{
    bool result;
    const ara::core::String path = CS_PNC_VECTOR_OFFSET_PATH;
    // Prepare before test
    // Set pncVectorOffset default
    for ( auto& parsedConfigInfo : m_jsImp.m_parsedConfigInfoMap)
    {
        if( parsedConfigInfo.first != CS_PNC_VECTOR_OFFSET_PATH ) {
            parsedConfigInfo.second.m_parseState = ENmConfigParseState::valid;
        }
    }
    EXPECT_CALL( m_cfgDefaultValueProvider, getDefaultValue(path, An<uint32_t&>())).WillOnce(Return( true ));
    // Test
    result = m_jsImp.complementUnspecifiedConfigs();
    EXPECT_TRUE(result);
}

TEST_F(CNmJsonStorerImpTest, getChildPath_invalidTypeFail)
{
    const ara::core::String path = CS_PREPARE_SLEEP_TIMER_PATH;
    ara::core::Vector<const ara::core::String*> childPathArray;
    // Test
    m_jsImp.getChildPath(path, (uint16_t)1, childPathArray);
    EXPECT_EQ( childPathArray.size(), (uint32_t)0 );
}

TEST_F(CNmJsonStorerImpTest, startsWith_ComparisonTargetShortFail)
{
    bool result;
    const ara::core::String target_path = CS_RESET_TIMER_KEY;
    const ara::core::String parent_path = CS_INSTANTIATION_PATH;
    // Test
    result = m_jsImp.startsWith(target_path, parent_path);
    EXPECT_FALSE( result );
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
