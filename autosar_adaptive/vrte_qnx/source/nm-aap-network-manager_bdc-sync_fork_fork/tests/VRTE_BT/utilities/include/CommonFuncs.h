
#ifndef COMMON_FUNCS_H
#define COMMON_FUNCS_H

#include "CommonMacros.h"
#include "ara/nm/networkstate_proxy.h"

#include <ara/log/logger.h>
#include <cstring>
#include <fstream>
#include <iostream>

// definition of NM configuration path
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
#define CFG_PNC_VECTOR_LENGTH "pncVectorLength"
#define CFG_PNC_VECTOR_OFFSET "pncVectorOffset"
#define CFG_PNC_MAPPING "PncMapping"
#define CFG_PNC_MAPPING_IDENT "PncMapping.ident"
#define CFG_PNC_IDENTIFIER "PncMapping.pncIdentifier"
#define CFG_PHYSICAL_CHANNEL "PncMapping.physicalChannel"
#define CFG_NETWORK_ENDPOINT "PncMapping.physicalChannel.networkEndpoint"
#define CFG_PNC_MAPPING_IPV4_ADDRESS "PncMapping.physicalChannel.networkEndpoint.ipv4Address"

#define ENTRY_REPEAT_MESSAGE "entry to Repeat Message State"
#define ENTRY_NORMAL_OPERATION "entry to Normal Operation State"
#define ENTRY_READY_SLEEP "entry to Ready Sleep State"
#define ENTRY_PREPARE_BUS_SLEEP "entry to Prepare Bus Sleep Mode"
#define ENTRY_BUS_SLEEP "entry to Bus Sleep Mode"

#define ENTRY_PN_REQUESTED "entry to GNM_REQUESTED( pncIdentifier = "
#define ENTRY_PN_READY_SLEEP "entry to GNM_READY_SLEEP( pncIdentifier = "
#define ENTRY_PN_PREPARE_SLEEP "entry to GNM_PREPARE_SLEEP( pncIdentifier = "
#define ENTRY_PN_NO_COM "entry to GNM_NO_COMMUNICATION( pncIdentifier = "

#define RECEIVE_REQ_FULL_COM ":Received RequestedState: kFullCom"
#define RECEIVE_REQ_NO_COM ":Received RequestedState: kNoCom"
#define RECEIVE_CUR_FULL_COM ":Received CurrentState: kFullCom"
#define RECEIVE_CUR_NO_COM ":Received CurrentState: kNoCom"
#define SUBSCRIBE_ERR_HANDLE "not found handle(10s):"

#define SENT_MESSAGE_SUCCESS "UdpClient : successfully sent NM message"
#define RECEIVED_MESSAGE_SUCCESS "UdpServer : successfully received NM message"
#define NM_FILTER_MESSAGE "filtered the received NM messages."
#define NM_INVALID_MESSAGE "received a NM message with an invalid format."

#define NM_CHECK_SENT_MESSAGE "UdpClient : successfully sent NM message \\{ socket: [0-9]+ , "
#define NM_CHECK_RECEIVE_MESSAGE "UdpServer : successfully received NM message \\{ socket: [0-9]+ , "

#define START_NETWORK_TIMER "starting timer { name: nmNetworkTimer"
#define RESTART_NETWORK_TIMER "restarting timer { name: nmNetworkTimer"
#define EXPIRE_NETWORK_TIMER "timer expired { name: nmNetworkTimer"
#define STOP_NETWORK_TIMER "stopping timer { name: nmNetworkTimer"

#define START_REPEAT_TIMER "starting timer { name: nmRepeatMessageTimer"
#define RESTART_REPEAT_TIMER "restarting timer { name: nmRepeatMessageTimer"
#define EXPIRE_REPEAT_TIMER "timer expired { name: nmRepeatMessageTimer"

#define START_CYCLIC_TIMER "starting timer { name: nmMsgCyclicTimer"
#define RESTART_CYCLIC_TIMER "restarting timer { name: nmMsgCyclicTimer"
#define EXPIRE_CYCLIC_TIMER "timer expired { name: nmMsgCyclicTimer"
#define STOP_CYCLIC_TIMER "stopping timer { name: nmMsgCyclicTimer"

#define START_WAITBUSSLEEP_TIMER "starting timer { name: nmWaitBusSleepTimer"
#define EXPIRE_WAITBUSSLEEP_TIMER "timer expired { name: nmWaitBusSleepTimer"
#define STOP_WAITBUSSLEEP_TIMER "stopping timer { name: nmWaitBusSleepTimer"

#define REGISTER_RESET_TIMER "timer registered {name: pnResetTimer id: "
#define START_RESET_TIMER "starting timer { name: pnResetTimer , id: "
#define RESTART_RESET_TIMER "restarting timer { name: pnResetTimer , id: "
#define EXPIRE_RESET_TIMER "timer expired { name: pnResetTimer , id: "

#define REGISTER_PREPARESLEEP_TIMER "timer registered {name: pncPrepareSleepTimer id: "
#define START_PREPARESLEEP_TIMER "starting timer { name: pncPrepareSleepTimer , id: "
#define RESTART_PREPARESLEEP_TIMER "restarting timer { name: pncPrepareSleepTimer , id: "
#define EXPIRE_PREPARESLEEP_TIMER "timer expired { name: pncPrepareSleepTimer , id: "

#define NM_INITIALIZE_COMPLETED "initialize completed."
#define NM_INITIALIZE_FAILURE "initialize failure."
#define NM_TERMINATE_COMPLETED "terminate completed."
#define NM_TERMINATE_STATE "CurrentState set to kNoCom on terminate"
#define NM_ABORTED "(core dumped)"
#define NM_MACHINE_LIST_IS_EMPTY "Machine list is empty!"
#define NM_COULDNOT_GET_MACHINE_LIST "Could not get machine list!"
#define NM_CONFIG_FATAL_ENDLOG                                                                                      \
    "Failed to load the NM configuration file. Check the setting of the ECUCFG_ENV_VAR_ROOTFOLDER environment variable and " \
    "configuration file contents."
#define NM_CONFIG_COULDNOT_LOAD "could not load configuration file"
#define NM_CONFIG_PARAMETER_CANNOT_LOAD "could not load \' "
#define NM_CONFIG_PARAMETER_NOT_DEFINED " \' : parameter is not defined"
#define NM_CONFIG_PARAMETER_INVALID_VALUE " \' : value is invalid"
#define NM_CONFIG_ERR_SAME_ADDR_IN_HDL "The same address is set to the same network handle. ( "
#define NM_CONFIG_ERR_ILLEGAL_COMBINATION_OF "illegal combination of "
#define NM_CONFIG_ERR_IS_NOT_MULTIPLE_OF(configA, configB) "\' " configA " \' is not a multiple of \' " configB " \'"
#define NM_CONFIG_ERR_LESS_THAN_OR_EQUAL(configA, configB) "\' " configA " \' is less than or equal to \' " configB " \'"
#define NM_CONFIG_ERR_LESS_THAN_OR_EQUAL_TO_SUM(configA, configB, configC) "\' " configA " \' is less than or equal to the sum \' " configB " \' and \' " configC " \'"
#define NM_CONFIG_ERR_IS_INVALID_AND_VALID(configA, configB) " \' : " configA " is invalid and " configB " is valid"
#define NM_CONFIG_ERR_NMMESSAGE_PAYLOAD_CANNOT_BE_EMPTY "NM message payload cannot be empty"
#define NM_SOCKET_ERROR_ADD_MEMBERSHIP "UdpServer : error occurred while setting IP_ADD_MEMBERSHIP socket option"

#define NM_SET_NODEID "ChannelConfig[nmNodeId: "
#define NM_SET_NW_ADDRESS "-nmNetworkAddress: "
#define NM_SET_MULTI_ADDRESS "-ipv4MulticastIpAddress: "
#define NM_SET_UDPPORT "-udpPort: "
#define NM_SET_MSGCYCLETIME "-nmMsgCycleTime: "
#define NM_SET_MSGCYCLEOFFSET "-nmMsgCycleOffset: "
#define NM_SET_NWTIMEOUT "-nmNetworkTimeout: "
#define NM_SET_REPEATMESSAGETIME "-nmRepeatMessageTime: "
#define NM_SET_WAITBUSSLEEPTIME "-nmWaitBusSleepTime: "
#define NM_SET_USER_DATALENGTH "-nmUserDataLength: "
#define NM_SET_USER_DATAOFFSET "-nmUserDataOffset: "
#define NM_SET_NID_POS "-nmNidPosition: "
#define NM_SET_CBV_POS "-nmCbvPosition: "
#define NM_SET_KEEPAWAKE "-allNmMessagesKeepAwake: "
#define NM_SET_PNCPARTICIPATION "-nmPncParticipation: "
#define NM_SET_PNCVECTOR_LENGTH "-pncVectorLength: "
#define NM_SET_PNCVECTOR_OFFSET "-pncVectorOffset: "
#define NM_SET_PNCID "-pncIdentifier: "
#define NM_SET_PNCIDENT "PNConfig[ident: "
#define NM_SET_PNCPREPARESLEEPTIMER "-pncPrepareSleepTimer: "
#define NM_SET_PNRESETTIMER "-pnResetTimer: "
#define NM_SET_PHISICAL_IP "-physicalChannelIP: "
#define NM_SET_IMMEDIATE_CYCLETIME "-nmImmediateNmCycleTime: "
#define NM_SET_IMMEDIATE_TRANSMISSIONS "-nmImmediateNmTransmissions: "
#define NM_SET_PNHANDLE_MULTI_REQUEST "-nmPnHandleMultipleNetworkRequests: "

#define NM_LOG_PATH_M1 "/tmp/rb-nm.log"
#define NM_LOG_PATH_M2 "/tmp/rb-nm.log"

#define NM_SEPARATOR "___SEPARATOR___"
#define NM_NOT_FOUND "___NOTFOUND___"

using SmClientGetNewSamples = void (*)(ara::com::SamplePtr<NetworkStateType const>);

#define NM_RCV_SAMPLEPTR_CUR(hdlNum)                            \
    if (*sampleptr == NetworkStateType::kNoCom)                 \
    {                                                           \
        std::cout << #hdlNum RECEIVE_CUR_NO_COM << std::endl;   \
    }                                                           \
    else                                                        \
    {                                                           \
        std::cout << #hdlNum RECEIVE_CUR_FULL_COM << std::endl; \
    }

#define NM_RCV_SAMPLEPTR_REQ(hdlNum)                            \
    if (*sampleptr == NetworkStateType::kNoCom)                 \
    {                                                           \
        std::cout << #hdlNum RECEIVE_REQ_NO_COM << std::endl;   \
    }                                                           \
    else                                                        \
    {                                                           \
        std::cout << #hdlNum RECEIVE_REQ_FULL_COM << std::endl; \
    }

#define NM_RCV_SAMPLEPTR_CUR_STR(hdlNum)                          \
    if (*sampleptr == NetworkStateType::kNoCom)                   \
    {                                                             \
        std::cout << hdlNum << RECEIVE_CUR_NO_COM << std::endl;   \
    }                                                             \
    else                                                          \
    {                                                             \
        std::cout << hdlNum << RECEIVE_CUR_FULL_COM << std::endl; \
    }

#define NM_RCV_SAMPLEPTR_REQ_STR(hdlNum)                          \
    if (*sampleptr == NetworkStateType::kNoCom)                   \
    {                                                             \
        std::cout << hdlNum << RECEIVE_REQ_NO_COM << std::endl;   \
    }                                                             \
    else                                                          \
    {                                                             \
        std::cout << hdlNum << RECEIVE_REQ_FULL_COM << std::endl; \
    }

// file_path(I):Log file name
// pos(I):Search start position
// start_target(I):Search start target word
// end_target(I):Search end target word
// start_time(O):Time when the search start_target word was found
// end_time(O):Time when the search end_target word was found
// reverse(I):When true, search end_target first (default=false)
// pass(I):Search by ignoring the number of start_target (default=0)
void getStartStopTime(const std::string file_path,
                      std::size_t pos,
                      const std::string& start_target,
                      const std::string& end_target,
                      uint32_t& start_time,
                      uint32_t& end_time,
                      bool reverse  = false,
                      uint32_t pass = 0);
void getStartStopTime(const std::string file_path,
                      std::size_t pos,
                      const std::string& target,
                      uint32_t& start_time,
                      uint32_t& end_time,
                      bool reverse  = false,
                      uint32_t pass = 0);

// file_path(I):Log file name
// prefix(I):Search word
// pncId(I):Target PNCID
// timerId(O):Found TimerID
// pass(I):Search by ignoring the number of start_target (default=0)
bool getTimerId(const std::string file_path,
                const char* prefix,
                const char* pncId,
                std::string& timerId,
                uint32_t pass = 0);

// errLog(I):Character string to be logged with the error
void makeFatalBt(const char* errLog);
#endif // COMMON_FUNCS_H