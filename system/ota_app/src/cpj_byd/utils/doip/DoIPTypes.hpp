/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DOIP_TYPES_H
#define DOIP_TYPES_H

#ifndef DOIP_ASSERT
#include <assert.h>
#define DOIP_ASSERT(a) assert(a)
#endif

#define DOIP_ASSERT_RETURN(a) \
    do {                      \
        if (!(a)) {           \
            assert(a);        \
            return;           \
        }                     \
    } while (false)
#define DOIP_ASSERT_RETURN_VAL(a, retVal) \
    do {                                  \
        if (!(a)) {                       \
            assert(a);                    \
            return retVal;                \
        }                                 \
    } while (false)

#include "typesdefine.hpp"
#include <string>
#include <map>
#include <list>

//msg header structure
#define DOIP_MSG_POS_PROTOCOL_VERSION 0U
#define DOIP_MSG_SIZE_PROTOCOL_VERSION 1U
#define DOIP_MSG_POS_INV_PROTOCOL_VERSION 1U  //(DOIP_MSG_POS_PROTOCOL_VERSION+DOIP_MSG_SIZE_PROTOCOL_VERSION)
#define DOIP_MSG_SIZE_INV_PROTOCOL_VERSION 1U
#define DOIP_MSG_POS_PAYLOAD_TYPE 2U  //(DOIP_MSG_POS_INV_PROTOCOL_VERSION+DOIP_MSG_SIZE_INV_PROTOCOL_VERSION)
#define DOIP_MSG_SIZE_PAYLOAD_TYPE 2U
#define DOIP_MSG_POS_PAYLOAD_LENGTH 4U  //(DOIP_MSG_POS_PAYLOAD_TYPE+DOIP_MSG_SIZE_PAYLOAD_TYPE)
#define DOIP_MSG_SIZE_PAYLOAD_LENGTH 4U
#define DOIP_MSG_POS_CONTENT 8U  //(DOIP_MSG_POS_PAYLOAD_LENGTH+DOIP_MSG_SIZE_PAYLOAD_LENGTH)

#define DOIP_HEADER_SIZE DOIP_MSG_POS_CONTENT

#define DOIP_ALIVECHECK_BUFFERSIZE (DOIP_HEADER_SIZE + DOIP_PAYLOAD_LENGTH_ALIVE_CHECK_RESP)

//payload types
#define DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK 0x0000U
#define DOIP_PAYLOAD_TYPE_VEHICLE_ID_REQ 0x0001U
#define DOIP_PAYLOAD_TYPE_VEHICLE_ID_EID_REQ 0x0002U
#define DOIP_PAYLOAD_TYPE_VEHICLE_ID_VIN_REQ 0x0003U
#define DOIP_PAYLOAD_TYPE_VEHICLE_ID_RESP 0x0004U
#define DOIP_PAYLOAD_TYPE_ROUTING_ACTIVATION_REQ 0x0005U
#define DOIP_PAYLOAD_TYPE_ROUTING_ACTIVATION_RESP 0x0006U
#define DOIP_PAYLOAD_TYPE_ALIVE_CHECK_REQ 0x0007U
#define DOIP_PAYLOAD_TYPE_ALIVE_CHECK_RESP 0x0008U
#define DOIP_PAYLOAD_TYPE_ENTITY_STATUS_REQ 0x4001U
#define DOIP_PAYLOAD_TYPE_ENTITY_STATUS_RESP 0x4002U
#define DOIP_PAYLOAD_TYPE_DIAG_POWERMODE_REQ 0x4003U
#define DOIP_PAYLOAD_TYPE_DIAG_POWERMODE_RESP 0x4004U
#define DOIP_PAYLOAD_TYPE_DIAG_MSG 0x8001U
#define DOIP_PAYLOAD_TYPE_DIAG_MSG_ACK 0x8002U
#define DOIP_PAYLOAD_TYPE_DIAG_MSG_NACK 0x8003U

//payload length
#define DOIP_PAYLOAD_LENGTH_VEHICLE_ID_REQ 0x00000000U
#define DOIP_PAYLOAD_LENGTH_VEHICLE_ID_EID_REQ 0x00000006U
#define DOIP_PAYLOAD_LENGTH_VEHICLE_ID_VIN_REQ 0x00000011U
#define DOIP_PAYLOAD_LENGTH_VEHICLE_ID_RESP_33 0x00000021U
#define DOIP_PAYLOAD_LENGTH_VEHICLE_ID_RESP_32 0x00000020U
#define DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_REQ_7 0x00000007U
#define DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_REQ_11 0x0000000BU
#define DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_RESP_9 0x00000009U
#define DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_RESP_13 0x0000000DU
#define DOIP_PAYLOAD_LENGTH_ALIVE_CHECK_RESP 0x00000002U
#define DOIP_PAYLOAD_LENGTH_ALIVE_CHECK_REQ 0x00000000U
#define DOIP_PAYLOAD_LENGTH_ENTITY_STATUS_REQ 0x00000000U

#define DOIP_PAYLOAD_LENGTH_ENTITY_STATUS_RESP_LONG 0x00000007U
#define DOIP_PAYLOAD_LENGTH_ENTITY_STATUS_RESP_SHORT 0x00000003U

#define DOIP_PAYLOAD_LENGTH_DIAG_POWERMODE_REQ 0x00000000U
#define DOIP_PAYLOAD_LENGTH_DIAG_POWERMODE_RESP 0x00000001U
#define DOIP_PAYLOAD_LENGTH_DIAG_MSG_MIN 0x00000004U
#define DOIP_PAYLOAD_LENGTH_GENERIC_HEADER_ACK_MIN 0x00000005U
#define DOIP_PAYLOAD_LENGTH_GENERIC_HEADER_NACK_MIN 0x00000005U
#define DOIP_PAYLOAD_LENGTH_GENERIC_HEADER_NACK 0x00000001U

//negative acknowledge codes
#define DOIP_NACK_PROTOCOL_INFO_INCORRECT 0x00U
#define DOIP_NACK_UNKNOWN_PAYLOAD_TYPE 0x01U
#define DOIP_NACK_MSG_TOO_LARGE 0x02U
#define DOIP_NACK_OUT_OF_MEMORY 0x03U
#define DOIP_NACK_INVALID_PAYLOAD_LENGTH 0x04U

//protocol version
#define DOIP_PROTOCOL_VERSION_DEFAULT 0xFFU
#define DOIP_PROTOCOL_VERSION_DEFAULT_INV 0x00U  //(~DOIP_PROTOCOL_VERSION_DEFAULT)

//further action
#define DOIP_FURTHER_ACTION_NOT_REQUIRED 0x00U
#define DOIP_FURTHER_ACTION_ROUTING_ACTIVATION_REQUIRED 0x10U

/* VIN & GID synchronized */
#define DOIP_VIN_GID_SYNCHRONIZED 0x00U
#define DOIP_VIN_GID_NOT_SYNCHRONIZED 0x10U

/* VIN & GID sync state */
#define DOIP_GIDSYNC_IDLE 0x00U
#define DOIP_GIDSYNC_PENDING 0x01U
#define DOIP_GIDSYNC_SUCCESS 0x02U

//routing activation types
#define DOIP_ROUTING_ACTIVATION_TYPE_DEFAULT 0x00U
#define DOIP_ROUTING_ACTIVATION_TYPE_WWH_OBD 0x01U
#define DOIP_ROUTING_ACTIVATION_TYPE_CENTRAL_SECURITY 0xE0U

//UDP port range acc. to ISO13400-2 [DoIP-135]
#define DOIP_UDP_PORT_MIN 0xC000U
#define DOIP_UDP_PORT_MAX 0xFFFFU

#define DOIP_UDP_PORT_DISCOVERY 13400U  //0x3458
#define DOIP_TCP_PORT_DATA 13400U
#define DOIP_UNIX_PORT_DATA 33400U
#define DOIP_UDP_DISCOVERY_REPETITIONEN 03U

typedef enum
{
    DOIP_GATEWAY = 0x00U,
    DOIP_NODE = 0x01U
} DoIP_NodeType;

/* Socket connection state */
#define DOIP_CON_OFFLINE 0x00U
#define DOIP_CON_OFFLINE_OPEN_REQUESTED 0x01U
#define DOIP_CON_ONLINE 0x02U
#define DOIP_CON_ONLINE_CLOSE_NEEDED 0x03U
#define DOIP_CON_ONLINE_CLOSE_REQUESTED 0x04U
#define DOIP_CON_ONLINE_SYNCCLOSE_REQUESTED 0x05U

/* UDP connection state */
#define DOIP_UDP_IDLE 0x00U
#define DOIP_UDP_DISCOVERY 0x01U

/* UDP queue state*/
#define DOIP_UDP_DATA_EMPTY 0x00U
#define DOIP_UDP_DATA_RECEIVED 0x01U
#define DOIP_UDP_DATA_PROCESSED 0x02U
#define DOIP_UDP_DATA_READY 0x03U
#define DOIP_UDP_DATA_WAITING_POWER_MODE 0x04U

/* TCP connection state */
#define DOIP_TCP_IDLE 0x00U
#define DOIP_TCP_RX_LOCK 0x01U
#define DOIP_TCP_RX_RECEIVING 0x02U
#define DOIP_TCP_RX_READY2SEND 0x03U
#define DOIP_TCP_RX_WAIT4CONFIRMATION 0x04U
#define DOIP_TCP_TX_LOCK 0x05U
#define DOIP_TCP_TX_WAIT2SEND 0x06U
#define DOIP_TCP_TX_SENDING 0x07U
#define DOIP_TCP_TX_WAIT4CONFIRMATION 0x08U

/**
 **************************************************************************************************
 * macro to suppress QAC warnings for unused parameters
 **************************************************************************************************
 */

#define DOIP_GA_RESPCODE_INVALID_PROTOCOL 0x00U
#define DOIP_GA_RESPCODE_PAYLOAD_TYPE_UNSUPPORTED 0x01U
#define DOIP_GA_RESPCODE_EXCEEDS_MAX_REQ_BYTES 0x02U
#define DOIP_GA_RESPCODE_SOR_EXCEEDS_DOIP_BUFFER 0x03U
#define DOIP_GA_RESPCODE_INVALID_PAYLOAD_LENGTH_TYPE 0x04U

#define DOIP_E_UNINIT 0x01
#define DOIP_E_PARAM_POINTER 0x02
#define DOIP_E_INVALID_PDU_SDU_ID 0x03
#define DOIP_E_INVALID_PARAMETER 0x04
#define DOIP_E_INIT_FAILED 0X05
#define DOIP_E_PENDING 0x0A  //10
#define DOIP_E_ACTIVAITON_LINE 0x10

#define DOIP_E_NOT_SUPPORTED 0xFD
#define DOIP_E_ASSERT 0xFE
#define DOIP_E_SHOULD_NOT_REACH 0xFF

#define DOIP_NOT_READY 0
#define DOIP_READY 1
#define DOIP_NOT_SUPPORTED 2

#define DOIP_ALIVECHECK_IDLE 0x00U
#define DOIP_ALIVECHECK_REQUESTED 0x01U
#define DOIP_ALIVECHECK_READY2SEND 0x02U
#define DOIP_ALIVECHECK_WAIT4CONFIRMATION 0x03U
#define DOIP_ALIVECHECK_WAIT4RESPONSE 0x04U
#define DOIP_ALIVECHECK_RECEIVED 0x05U

#define DOIP_DM_ACKCODE_SUCCESS 0x00U

#define DOIP_DM_NACKCODE_INVALID_SA 0x02U
#define DOIP_DM_NACKCODE_UNKNOWN_TA 0x03U
#define DOIP_DM_NACKCODE_MSG_TOO_LARGE 0x04U
#define DOIP_DM_NACKCODE_OUT_OF_MEM 0x05U
#define DOIP_DM_NACKCODE_TA_UNREACHABLE 0x06U
#define DOIP_DM_NACKCODE_UNKNOWN_NET 0x07U
#define DOIP_DM_NACKCODE_TP_ERROR 0x08U

#define DOIP_DM_NACKCODE_UNDEFINED 0xFFU

constexpr uint32_t DOIP_MIN(uint32_t a, uint32_t b)
{
    return (((a) < (b)) ? (a) : (b));
}

constexpr uint32_t DOIP_MAX(uint32_t a, uint32_t b)
{
    return (((a) > (b)) ? (a) : (b));
}

#define DOIP_CHANNEL_TX_IDLE 0x00U
#define DOIP_CHANNEL_TX_LOCK 0x01U
#define DOIP_CHANNEL_TX_READY2SEND 0x02U
#define DOIP_CHANNEL_TX_SENDING 0x03U
#define DOIP_CHANNEL_TX_WAIT4CONFIRMATION 0x04U

typedef enum
{
    DOIP_LOCAL = 0,

    DOIP_CAN_NORMAL,
    DOIP_CAN_EXTENDED,
    DOIP_CAN_MIXED,
    DOIP_CAN_NORMAL_FIXED,
    DOIP_CAN_REMOTE_NORMAL,
    DOIP_CAN_REMOTE_EXTENDED,
    DOIP_CAN_REMOTE_MIXED,
    DOIP_CAN_REMOTE_NORMAL_FIXED,

    DOIP_UDS_CAN_NORMALFIXED,
    DOIP_UDS_CAN_NORMAL,
    DOIP_UDS_CAN_MIXED,
    DOIP_UDS_CAN_EXTENDED,
    DOIP_KWP_CAN_NORMALFIXED,
    DOIP_KWP_CAN_NORMAL,
    DOIP_KWP_CAN_MIXED,
    DOIP_KWP_CAN_EXTENDED,
    DOIP_UDS_CAN_REMOTE_NORMALFIXED,
    DOIP_UDS_CAN_REMOTE_NORMAL,
    DOIP_UDS_CAN_REMOTE_MIXED,
    DOIP_UDS_CAN_REMOTE_EXTENDED,
    DOIP_KWP_CAN_REMOTE_NORMALFIXED,
    DOIP_KWP_CAN_REMOTE_NORMAL,
    DOIP_KWP_CAN_REMOTE_MIXED,
    DOIP_KWP_CAN_REMOTE_EXTENDED,

    DOIP_J1939,
    DOIP_J1939_DM,
} DoIP_ChannelType;

struct DoIP_RoutingActivationTarget
{
    DoIP_ChannelType type;    // type of channel used to reach the target
    uint16_t targetSA;        // address of the target
    uint32_t targetBaseAddr;  //e.g. for IsoTp NormalFixed
    uint16_t targetAddrExt;   //e.g. for IsoTp NormalFixed
    uint8_t busNumber;        // busnumber to reach the target
};

struct DoIP_RoutingActivationCfg
{
    DoIP_RoutingActivationCfg()
        : bAuthRequ(false)
    {
    }

    bool bAuthRequ;                                     // indicate that authentication is required for the route
    std::list<DoIP_RoutingActivationTarget> targetCfg;  // list of all targets that can be reached by this route
};

struct DoIP_TesterCfg
{
    DoIP_TesterCfg(uint16_t numByteDiagAckNack_ = 0U, uint8_t priority_ = 0U)
        : numByteDiagAckNack(numByteDiagAckNack_), priority(priority_)
    {
    }

    uint16_t numByteDiagAckNack;  //according to DoIP big enough to store 0x1999.9999.9999.9999
    uint8_t priority;
    // define a route (routeNumber or actNum) and the channels (DoIP_RoutingActivationCfg) that belong to the route
    //map<routeNumber, DoIP_RoutingActivationCfg>
    std::map<uint8_t, DoIP_RoutingActivationCfg> oRouteActCfg{};
};

struct DoIPLocalCfg
{
    uint8_t doIpProtocolVersion;
    uint8_t doIpProtocolVersionInv;
    std::string ethInterfaceName;
    uint8_t busNumber;
    uint16_t portNumber;
    uint16_t localTargetSA;
    std::string eid;
    std::string gid;
    std::string vin;
    bool m_bUseOemSpecificRoutingActRespBytes;
    bool m_bUseGIDVINStatusByte;
    uint32_t aliveCheckResponseTimeout;
    uint32_t generalInactivityTime;
    uint32_t initialInactivityTime;
    uint32_t initialVehicleAnnouncementTime;
    uint32_t vehicleAnnouncementInterval;
    uint8_t vehicle_Announcement_Repetition;
    uint32_t tcpBufferSize;
    uint32_t tcpMaxRequestSize;
    uint32_t udpBufferSize;
};

struct DoIP_TCPConnectionStatemachine
{
    DoIP_TCPConnectionStatemachine()
        : state(DOIP_TCP_IDLE), payloadLength(0), payloadType(0)
    {
    }

    uint8_t state;
    uint32_t payloadLength;
    uint16_t payloadType;
};

#define DOIP_ROUTINGACTIVATION_BUFFERSIZE (DOIP_HEADER_SIZE + DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_RESP_13)

struct DoIP_RoutingActivationMessage
{
    uint16_t testerAddress;
    uint8_t activationType;
    uint8_t iso[4];
    uint8_t oem[4];
    bool hasOem;
};

struct DoIP_RoutingActivation
{
    uint16_t routingActivationSA{0U};  // address of tester
    uint8_t routingActivationBuffer[DOIP_ROUTINGACTIVATION_BUFFERSIZE]{};
    uint8_t routingActivationType{0U};
    uint8_t routingActivationStatus{0U};  //TODO rename
    uint8_t routingActivationOemBufferReq[4]{};
    uint8_t routingActivationOemBufferResp[4]{};
    uint8_t routingActivationState{0U};
    DoIP_RoutingActivationMessage rx;
};

#endif  // DOIP_TYPES_H
