//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef JSONPATHSTRING_H_INCLUDED
#define JSONPATHSTRING_H_INCLUDED

#define CS_PREPARE_SLEEP_TIMER_KEY        "pncPrepareSleepTimer"
#define CS_RESET_TIMER_KEY                "pnResetTimer"
#define CS_SERVICE_ID_KEY                 "serviceInstanceId"
#define CS_PARTIAL_NETWORK_KEY            "partialNetwork"
#define CS_IDENT_KEY                      "ident"
#define CS_IPV4ADDR_KEY                   "ipv4Address"
#define CS_PARTICIPATION_KEY              "nmPncParticipation"
#define CS_IPV4MADDR_KEY                  "ipv4MulticastIpAddress"
#define CS_UDP_PORT_KEY                   "udpPort"
#define CS_CBV_POSITION_KEY               "nmCbvPosition"
#define CS_IMMEDIATE_CYCLE_TIME_KEY       "nmImmediateNmCycleTime"
#define CS_IMMEDIATE_TRANSMISSIONS_KEY    "nmImmediateNmTransmissions"
#define CS_MSG_CYC_TIME_KEY               "nmMsgCycleTime"
#define CS_NW_TIMEOUT_KEY                 "nmNetworkTimeout"
#define CS_NID_POSITION_KEY               "nmNidPosition"
#define CS_REP_MSG_TIME_KEY               "nmRepeatMessageTime"
#define CS_USER_DATA_LENGTH_KEY           "nmUserDataLength"
#define CS_USER_DATA_OFFSET_KEY           "nmUserDataOffset"
#define CS_BUS_SLEEP_TIME_KEY             "nmWaitBusSleepTime"
#define CS_UDP_NODE_ID_KEY                "nmNodeId"
#define CS_MSG_KEEP_AWAKE_KEY             "allNmMessagesKeepAwake"
#define CS_MULTIPLE_NETWORK_REQUESTS_KEY  "nmPnHandleMultipleNetworkRequests"
#define CS_COM_IPV4ADDR_KEY               "ipv4Address"
#define CS_COM_MSG_OFFSET_KEY             "nmMsgCycleOffset"
#define CS_PNC_VECTOR_LENGTH_KEY          "pncVectorLength"
#define CS_PNC_VECTOR_OFFSET_KEY          "pncVectorOffset"
#define CS_PNC_MAPPING_IDENT_KEY          "ident"
#define CS_PNC_IDENTIFIER_KEY             "pncIdentifier"
#define CS_PNC_PHY_NW_END_IPV4ADDR_KEY    "ipv4Address"
#define CS_PREPARE_SLEEP_TIMER_PATH       CS_PREPARE_SLEEP_TIMER_KEY                                  //   double opt=true
#define CS_RESET_TIMER_PATH               CS_RESET_TIMER_KEY                                          //   double opt=true
#define CS_INSTANTIATION_PATH             "NmInstantiation"                                           // array    opt=false
#define CS_SERVICE_ID_PATH                CS_INSTANTIATION_PATH "." CS_SERVICE_ID_KEY                 //   uint32 opt=false
#define CS_PARTIAL_NETWORK_PATH           CS_INSTANTIATION_PATH "." CS_PARTIAL_NETWORK_KEY            // array    opt=true
#define CS_IDENT_PATH                     CS_PARTIAL_NETWORK_PATH "." CS_IDENT_KEY                    //   string opt=false
#define CS_VLAN_PATH                      CS_INSTANTIATION_PATH ".vlan"                               // array    opt=true
#define CS_IPV4ADDR_PATH                  CS_VLAN_PATH "." CS_IPV4ADDR_KEY                            //   string opt=false
#define CS_UDP_CLUSTER_PATH               "UdpNmCluster"                                              // array    opt=false
#define CS_PARTICIPATION_PATH             CS_UDP_CLUSTER_PATH "." CS_PARTICIPATION_KEY                //   bool   opt=true
#define CS_NW_CONFIG_PATH                 CS_UDP_CLUSTER_PATH ".networkConfiguration"                 // obj      opt=false
#define CS_IPV4MADDR_PATH                 CS_NW_CONFIG_PATH "." CS_IPV4MADDR_KEY                      //   string opt=false
#define CS_UDP_PORT_PATH                  CS_NW_CONFIG_PATH "." CS_UDP_PORT_KEY                       //   uint32 opt=false
#define CS_CVB_POSITION_PATH              CS_UDP_CLUSTER_PATH "." CS_CBV_POSITION_KEY                 //   int32  opt=true
#define CS_IMMEDIATE_CYCLE_TIME_PATH      CS_UDP_CLUSTER_PATH "." CS_IMMEDIATE_CYCLE_TIME_KEY         //   double opt=true
#define CS_IMMEDIATE_TRANSMISSIONS_PATH   CS_UDP_CLUSTER_PATH "." CS_IMMEDIATE_TRANSMISSIONS_KEY      //   uint32 opt=true
#define CS_MSG_CYC_TIME_PATH              CS_UDP_CLUSTER_PATH "." CS_MSG_CYC_TIME_KEY                 //   double opt=true
#define CS_NW_TIMEOUT_PATH                CS_UDP_CLUSTER_PATH "." CS_NW_TIMEOUT_KEY                   //   double opt=true
#define CS_NID_POSITION_PATH              CS_UDP_CLUSTER_PATH "." CS_NID_POSITION_KEY                 //   int32  opt=true
#define CS_REP_MSG_TIME_PATH              CS_UDP_CLUSTER_PATH "." CS_REP_MSG_TIME_KEY                 //   double opt=true
#define CS_USER_DATA_LENGTH_PATH          CS_UDP_CLUSTER_PATH "." CS_USER_DATA_LENGTH_KEY             //   int32  opt=true
#define CS_USER_DATA_OFFSET_PATH          CS_UDP_CLUSTER_PATH "." CS_USER_DATA_OFFSET_KEY             //   uint32 opt=true
#define CS_BUS_SLEEP_TIME_PATH            CS_UDP_CLUSTER_PATH "." CS_BUS_SLEEP_TIME_KEY               //   double opt=true
#define CS_UDP_NODE_PATH                  CS_UDP_CLUSTER_PATH ".UdpNmNode"                            // array    opt=false
#define CS_UDP_NODE_ID_PATH               CS_UDP_NODE_PATH "." CS_UDP_NODE_ID_KEY                     //   int32  opt=false
#define CS_MSG_KEEP_AWAKE_PATH            CS_UDP_NODE_PATH "." CS_MSG_KEEP_AWAKE_KEY                  //   bool   opt=true
#define CS_MULTIPLE_NETWORK_REQUESTS_PATH CS_UDP_NODE_PATH "." CS_MULTIPLE_NETWORK_REQUESTS_KEY       //   bool   opt=true
#define CS_COM_CONNECTOR_PATH             CS_UDP_NODE_PATH ".communicationConnector"                  // obj      opt=false
#define CS_COM_IPV4ADDR_PATH              CS_COM_CONNECTOR_PATH "." CS_COM_IPV4ADDR_KEY               //   string opt=false
#define CS_COM_MSG_OFFSET_PATH            CS_UDP_NODE_PATH "." CS_COM_MSG_OFFSET_KEY                  //   double opt=false
#define CS_PNC_VECTOR_LENGTH_PATH         CS_PNC_VECTOR_LENGTH_KEY                                    //   uint32 opt=true
#define CS_PNC_VECTOR_OFFSET_PATH         CS_PNC_VECTOR_OFFSET_KEY                                    //   uint32 opt=true
#define CS_PNC_MAPPING_PATH               "PncMapping"                                                // array    opt=true
#define CS_PNC_MAPPING_IDENT_PATH         CS_PNC_MAPPING_PATH "." CS_PNC_MAPPING_IDENT_KEY            //   string opt=false
#define CS_PNC_IDENTIFIER_PATH            CS_PNC_MAPPING_PATH "." CS_PNC_IDENTIFIER_KEY               //   uint32 opt=false
#define CS_PNC_PHY_CHANNEL_PATH           CS_PNC_MAPPING_PATH ".physicalChannel"                      // array    opt=false
#define CS_PNC_PHY_NW_END_PATH            CS_PNC_PHY_CHANNEL_PATH ".networkEndpoint"                  // array    opt=false
#define CS_PNC_PHY_NW_END_IPV4ADDR_PATH   CS_PNC_PHY_NW_END_PATH "." CS_PNC_PHY_NW_END_IPV4ADDR_KEY   //   string opt=false

#endif
