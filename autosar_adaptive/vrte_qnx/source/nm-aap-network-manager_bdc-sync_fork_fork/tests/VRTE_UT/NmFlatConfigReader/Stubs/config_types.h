//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef CONFIG_TYPES_H_INCLUDED
#define CONFIG_TYPES_H_INCLUDED

#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <cstdlib>

// definition of NM configuration path
#define CFG_ROOT "Root"
#define CFG_MACHINE_DESIGN "MachineDesign"
#define CFG_SYSTEM "System"
#define CFG_PNC_PREPARE_SLEEP_TIMER "pncPrepareSleepTimer"
#define CFG_PN_RESET_TIMER "pnResetTimer"
#define CFG_INSTANTIATION "NmInstantiation"
#define CFG_SERVICE_INSTANCE_ID "NmInstantiation.serviceInstanceId"
#define CFG_PARTIAL_NETWORK "NmInstantiation.partialNetwork"
#define CFG_PARTIAL_NETWORK_IDENT "NmInstantiation.partialNetwork.ident"
#define CFG_VLAN "NmInstantiation.vlan"
#define CFG_VLAN_IPV4_ADDRESS "NmInstantiation.vlan.ipv4Address"
#define CFG_UDP_NM_CLUSTER "UdpNmCluster"
#define CFG_NM_PNC_PARTICIPATION "UdpNmCluster.nmPncParticipation"
#define CFG_NETWORK_CONFIG "UdpNmCluster.networkConfiguration"
#define CFG_MULTICAST_ADDRESS "UdpNmCluster.networkConfiguration.ipv4MulticastIpAddress"
#define CFG_MULTICAST_PORT "UdpNmCluster.networkConfiguration.udpPort"
#define CFG_CBV_POSITION "UdpNmCluster.nmCbvPosition"
#define CFG_IMMEDIATE_NM_CYCLE_TIME "UdpNmCluster.nmImmediateNmCycleTime"
#define CFG_IMMEDIATE_NM_TRANSMISSIONS "UdpNmCluster.nmImmediateNmTransmissions"
#define CFG_MSG_CYCLE_TIME "UdpNmCluster.nmMsgCycleTime"
#define CFG_NW_TIMEOUT "UdpNmCluster.nmNetworkTimeout"
#define CFG_NID_POSITION "UdpNmCluster.nmNidPosition"
#define CFG_REPEAT_MSG_TIME "UdpNmCluster.nmRepeatMessageTime"
#define CFG_USER_DATA_LENGTH "UdpNmCluster.nmUserDataLength"
#define CFG_USER_DATA_OFFSET "UdpNmCluster.nmUserDataOffset"
#define CFG_WAIT_BUS_SLEEP_TIME "UdpNmCluster.nmWaitBusSleepTime"
#define CFG_UDP_NM_NODE "UdpNmCluster.UdpNmNode"
#define CFG_NODE_ID "UdpNmCluster.UdpNmNode.nmNodeId"
#define CFG_ALL_NM_MESSAGES_KEEP_AWAKE "UdpNmCluster.UdpNmNode.allNmMessagesKeepAwake"
#define CFG_COMMUNICATION_CONNECTOR "UdpNmCluster.UdpNmNode.communicationConnector"
#define CFG_CONNECTOR_IPV4_ADDRESS "UdpNmCluster.UdpNmNode.communicationConnector.ipv4Address"
#define CFG_CYCLE_OFFSET "UdpNmCluster.UdpNmNode.nmMsgCycleOffset"
#define CFG_PN_HANDLE_MULTIPLE_NETWORK_REQUESTS "UdpNmCluster.UdpNmNode.nmPnHandleMultipleNetworkRequests"
#define CFG_PNC_VECTOR_LENGTH "pncVectorLength"
#define CFG_PNC_VECTOR_OFFSET "pncVectorOffset"
#define CFG_PNC_MAPPING "PncMapping"
#define CFG_PNC_MAPPING_IDENT "PncMapping.ident"
#define CFG_PNC_IDENTIFIER "PncMapping.pncIdentifier"
#define CFG_PHYSICAL_CHANNEL "PncMapping.physicalChannel"
#define CFG_NETWORK_ENDPOINT "PncMapping.physicalChannel.networkEndpoint"
#define CFG_PNC_MAPPING_IPV4_ADDRESS "PncMapping.physicalChannel.networkEndpoint.ipv4Address"

#define CFG_CONFIG_PATH_DELIMITER '.' ///< Defines the macro for the config path delimiter.
#define CFG_OFF_HEX 0x7FFFFFFF        ///< Defines the macro for hex representation of Off value in config.

namespace nm
{
//=================================================================================================
/// CMachineDesignConfig struct for "MachineDesign" config parameters
///
/// This struct contains members for setting the "MachineDesign" config parameter values.
//-------------------------------------------------------------------------------------------------
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CMachineDesignConfig
{
    double m_pncPrepareSleepTimer;
    double m_pnResetTimer;
};

//=================================================================================================
/// CPartialNetworkConfig struct for "PartialNetwork" config parameters
///
/// This struct contains members for setting the "PartialNetwork" config parameter values.
//-------------------------------------------------------------------------------------------------
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CPartialNetworkConfig
{
    /* RULECHECKER_comment(1, 1, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ara::core::String m_ident;
};

//=================================================================================================
/// CVlanConfig struct for "vlan" config parameters
///
/// This struct contains members for setting the "vlan" config parameter values.
//-------------------------------------------------------------------------------------------------
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CVlanConfig
{
    /* RULECHECKER_comment(1, 1, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ara::core::String m_ipv4Address;
};

//=================================================================================================
/// CNmInstantiationConfig struct for "NmInstantiation" config parameters
///
/// This struct contains members for setting the "NmInstantiation" config parameter values.
//-------------------------------------------------------------------------------------------------
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CNmInstantiationConfig
{
    /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    uint32_t m_serviceInstanceId;
    ara::core::Vector<CPartialNetworkConfig> m_partialNetworkList;
    ara::core::Vector<CVlanConfig> m_vlanList;
};

//=================================================================================================
/// CNetworkConfigurationConfig struct for "networkConfiguration" config parameters
///
/// This struct contains members for setting the "networkConfiguration" config parameter values.
//-------------------------------------------------------------------------------------------------
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CNetworkConfigurationConfig
{
    /* RULECHECKER_comment(1, 2, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ara::core::String m_ipv4MulticastIpAddress;
    uint32_t m_udpPort;
};

//=================================================================================================
/// CUdpNmNodeConfig struct for "UdpNmNode" config parameters
///
/// This struct contains members for setting the "UdpNmNode" config parameter values.
//-------------------------------------------------------------------------------------------------
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CUdpNmNodeConfig
{
    /* RULECHECKER_comment(1, 5, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    int32_t m_nmNodeId;
    bool m_allNmMessagesKeepAwake;
    ara::core::String m_ipv4Address;
    double m_nmMsgCycleOffset;
    bool m_nmPnHandleMultipleNetworkRequests;
};

//=================================================================================================
/// CUdpNmClusterConfig struct for "UdpNmCluster" config parameters
///
/// This struct contains members for setting the "UdpNmCluster" config parameter values.
//-------------------------------------------------------------------------------------------------
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CUdpNmClusterConfig
{
    /* RULECHECKER_comment(1, 13, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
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

//=================================================================================================
/// CSystemConfig struct for "System" config parameters
///
/// This struct contains members for setting the "System" config parameter values.
//-------------------------------------------------------------------------------------------------
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CSystemConfig
{
    uint32_t m_pncVectorLength;
    uint32_t m_pncVectorOffset;
};

//=================================================================================================
/// CNetworkEndpointConfig struct for "networkEndpoint" config parameters
///
/// This struct contains members for setting the "networkEndpoint" config parameter values.
//-------------------------------------------------------------------------------------------------
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CNetworkEndpointConfig
{
    /* RULECHECKER_comment(1, 1, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ara::core::String m_ipv4Address;
};

//=================================================================================================
/// CPhysicalChannelConfig struct for "physicalChannel" config parameters
///
/// This struct contains members for setting the "physicalChannel" config parameter values.
//-------------------------------------------------------------------------------------------------
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CPhysicalChannelConfig
{
    /* RULECHECKER_comment(1, 1, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ara::core::Vector<CNetworkEndpointConfig> m_networkEndpointList;
};

//=================================================================================================
/// CPncMappingConfig struct for "PncMapping" config parameters
///
/// This struct contains members for setting the "PncMapping" config parameter values.
//-------------------------------------------------------------------------------------------------
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CPncMappingConfig
{
    /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ara::core::String m_ident;
    uint32_t m_pncIdentifier;
    ara::core::Vector<CPhysicalChannelConfig> m_physicalChannelList;
};

} // namespace nm

#endif