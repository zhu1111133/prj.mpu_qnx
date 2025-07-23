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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DOIP_TYPES_H
#define DOIP_TYPES_H


/* RULECHECKER_comment(1, 1, check_hash_macro,
      "Rule only advisory: # operator needed here in order to form a string for _Pragma.
      This will not lead to problems with operator precedence in this case.", true); */
#define _STRINGIFY( x )   #x

//! @brief Convert the parameter into a C string literal.
#define STRINGIFY( x )    _STRINGIFY( x )

//! @name Annotations for code coverage tools
//! @{
#ifdef __CTC__
#define WRITE_COVERAGE_DATA()   _Pragma(STRINGIFY(CTC APPEND))
#else // __CTC__
#define WRITE_COVERAGE_DATA()
#endif // __CTC__
//! @}

#ifndef DOIP_ASSERT
#include <assert.h>
#define DOIP_ASSERT( a )   do { if( !( a ) ) { WRITE_COVERAGE_DATA();assert( a ); } } while( false )
#endif

#include <dia_Logger.h>

#define DOIP_ASSERT_RETURN( a )               do { if( !( a ) ) { WRITE_COVERAGE_DATA();assert( a );return; } } while( false )
#define DOIP_ASSERT_RETURN_VAL( a, retVal )   do { if( !( a ) ) { WRITE_COVERAGE_DATA();assert( a );return retVal; } } while( false )


#include <string>
#include <map>
#include <list>

namespace dia {

namespace doip {

//msg header structure, length of header = 8 byte
// +---------------+-------------------+-----------+-------------+--------------+
// |ProtocolVersion|Inv ProtocolVersion|PayloadType|PayloadLength|PayloadContent|
// +---------------+-------------------+-----------+-------------+--------------+
// | 1 Byte        | 1 Byte            | 2 Byte    | 4 Byte      | n Byte       |
// +---------------+-------------------+-----------+-------------+--------------+
#define DOIP_MSG_POS_PROTOCOL_VERSION                     0U
#define DOIP_MSG_SIZE_PROTOCOL_VERSION                    1U
#define DOIP_MSG_POS_INV_PROTOCOL_VERSION                 1U //(DOIP_MSG_POS_PROTOCOL_VERSION+DOIP_MSG_SIZE_PROTOCOL_VERSION)
#define DOIP_MSG_SIZE_INV_PROTOCOL_VERSION                1U
#define DOIP_MSG_POS_PAYLOAD_TYPE                         2U //(DOIP_MSG_POS_INV_PROTOCOL_VERSION+DOIP_MSG_SIZE_INV_PROTOCOL_VERSION)
#define DOIP_MSG_SIZE_PAYLOAD_TYPE                        2U
#define DOIP_MSG_POS_PAYLOAD_LENGTH                       4U //(DOIP_MSG_POS_PAYLOAD_TYPE+DOIP_MSG_SIZE_PAYLOAD_TYPE)
#define DOIP_MSG_SIZE_PAYLOAD_LENGTH                      4U
#define DOIP_MSG_POS_CONTENT                              8U //(DOIP_MSG_POS_PAYLOAD_LENGTH+DOIP_MSG_SIZE_PAYLOAD_LENGTH)

#define DOIP_HEADER_SIZE                                  DOIP_MSG_POS_CONTENT

//payload types
#define DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK             0x0000U
#define DOIP_PAYLOAD_TYPE_VEHICLE_ID_REQ                  0x0001U
#define DOIP_PAYLOAD_TYPE_VEHICLE_ID_EID_REQ              0x0002U
#define DOIP_PAYLOAD_TYPE_VEHICLE_ID_VIN_REQ              0x0003U
#define DOIP_PAYLOAD_TYPE_VEHICLE_ID_RESP                 0x0004U
#define DOIP_PAYLOAD_TYPE_ROUTING_ACTIVATION_REQ          0x0005U
#define DOIP_PAYLOAD_TYPE_ALIVE_CHECK_REQ                 0x0007U
#define DOIP_PAYLOAD_TYPE_ALIVE_CHECK_RESP                0x0008U
#define DOIP_PAYLOAD_TYPE_ENTITY_STATUS_REQ               0x4001U
#define DOIP_PAYLOAD_TYPE_ENTITY_STATUS_RESP              0x4002U
#define DOIP_PAYLOAD_TYPE_DIAG_POWERMODE_REQ              0x4003U
#define DOIP_PAYLOAD_TYPE_DIAG_POWERMODE_RESP             0x4004U
#define DOIP_PAYLOAD_TYPE_DIAG_MSG                        0x8001U
#define DOIP_PAYLOAD_TYPE_DIAG_MSG_ACK                    0x8002U
#define DOIP_PAYLOAD_TYPE_DIAG_MSG_NACK                   0x8003U
#define DOIP_PAYLOAD_TYPE_INVALID                         0xFFFFU

//payload length
#define DOIP_PAYLOAD_LENGTH_VEHICLE_ID_REQ                0x00000000U
#define DOIP_PAYLOAD_LENGTH_VEHICLE_ID_EID_REQ            0x00000006U
#define DOIP_PAYLOAD_LENGTH_VEHICLE_ID_VIN_REQ            0x00000011U
#define DOIP_PAYLOAD_LENGTH_VEHICLE_ID_RESP_33            0x00000021U
#define DOIP_PAYLOAD_LENGTH_VEHICLE_ID_RESP_32            0x00000020U
#define DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_REQ_7      0x00000007U
#define DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_REQ_11     0x0000000BU
#define DOIP_PAYLOAD_LENGTH_ALIVE_CHECK_RESP              0x00000002U
#define DOIP_PAYLOAD_LENGTH_ALIVE_CHECK_REQ               0x00000000U
#define DOIP_PAYLOAD_LENGTH_ENTITY_STATUS_REQ             0x00000000U

#define DOIP_PAYLOAD_LENGTH_ENTITY_STATUS_RESP_LONG       0x00000007U
#define DOIP_PAYLOAD_LENGTH_ENTITY_STATUS_RESP_SHORT      0x00000003U

#define DOIP_PAYLOAD_LENGTH_DIAG_POWERMODE_REQ            0x00000000U
#define DOIP_PAYLOAD_LENGTH_DIAG_POWERMODE_RESP           0x00000001U
#define DOIP_PAYLOAD_LENGTH_DIAG_MSG_MIN                  0x00000004U
#define DOIP_PAYLOAD_LENGTH_GENERIC_HEADER_ACK_MIN        0x00000005U
#define DOIP_PAYLOAD_LENGTH_GENERIC_HEADER_NACK_MIN       0x00000005U
#define DOIP_PAYLOAD_LENGTH_GENERIC_HEADER_NACK           0x00000001U

//negative acknowledge codes
#define DOIP_NACK_PROTOCOL_INFO_INCORRECT                 0x00U
#define DOIP_NACK_UNKNOWN_PAYLOAD_TYPE                    0x01U
#define DOIP_NACK_MSG_TOO_LARGE                           0x02U
#define DOIP_NACK_OUT_OF_MEMORY                           0x03U
#define DOIP_NACK_INVALID_PAYLOAD_LENGTH                  0x04U

//protocol version
#define DOIP_PROTOCOL_VERSION_DEFAULT                     0xFFU
#define DOIP_PROTOCOL_VERSION_DEFAULT_INV                 0x00U //(~DOIP_PROTOCOL_VERSION_DEFAULT)

//further action
#define DOIP_FURTHER_ACTION_NOT_REQUIRED                  0x00U
#define DOIP_FURTHER_ACTION_ROUTING_ACTIVATION_REQUIRED   0x10U

/* VIN & GID synchronized */
#define DOIP_VIN_GID_SYNCHRONIZED                         0x00U
#define DOIP_VIN_GID_NOT_SYNCHRONIZED                     0x10U

/* VIN & GID sync state */
#define DOIP_GIDSYNC_IDLE                                 0x00U
#define DOIP_GIDSYNC_PENDING                              0x01U
#define DOIP_GIDSYNC_SUCCESS                              0x02U

//UDP port range acc. to ISO13400-2 [DoIP-135]
#define DOIP_UDP_PORT_MIN                                 0xC000U
#define DOIP_UDP_PORT_MAX                                 0xFFFFU

#define DOIP_UDP_PORT_DISCOVERY                           13400U //0x3458
#define DOIP_TCP_PORT_DATA                                13400U
#define DOIP_UNIX_PORT_DATA                               33400U
#define DOIP_UDP_DISCOVERY_REPETITIONEN                   03U

typedef enum
{
   DOIP_GATEWAY = 0x00U,
   DOIP_NODE    = 0x01U
} DoIP_NodeType;

/* UDP connection state */
#define DOIP_UDP_IDLE                      0x00U
#define DOIP_UDP_DISCOVERY                 0x01U

/* UDP queue state*/
#define DOIP_UDP_DATA_EMPTY                0x00U
#define DOIP_UDP_DATA_RECEIVED             0x01U
#define DOIP_UDP_DATA_PROCESSED            0x02U
#define DOIP_UDP_DATA_READY                0x03U
#define DOIP_UDP_DATA_WAITING_POWER_MODE   0x04U

/**
 **************************************************************************************************
 * macro to suppress QAC warnings for unused parameters
 **************************************************************************************************
 */

#define DOIP_GA_RESPCODE_INVALID_PROTOCOL              0x00U
#define DOIP_GA_RESPCODE_PAYLOAD_TYPE_UNSUPPORTED      0x01U
#define DOIP_GA_RESPCODE_EXCEEDS_MAX_REQ_BYTES         0x02U
#define DOIP_GA_RESPCODE_SOR_EXCEEDS_DOIP_BUFFER       0x03U
#define DOIP_GA_RESPCODE_INVALID_PAYLOAD_LENGTH_TYPE   0x04U

#define DOIP_E_UNINIT                                  0x01
#define DOIP_E_PARAM_POINTER                           0x02
#define DOIP_E_INVALID_PDU_SDU_ID                      0x03
#define DOIP_E_INVALID_PARAMETER                       0x04
#define DOIP_E_INIT_FAILED                             0X05
#define DOIP_E_PENDING                                 0x0A //10
#define DOIP_E_ACTIVAITON_LINE                         0x10

#define DOIP_E_NOT_SUPPORTED                           0xFD
#define DOIP_E_ASSERT                                  0xFE
#define DOIP_E_SHOULD_NOT_REACH                        0xFF


#define DOIP_NOT_READY                                 0
#define DOIP_READY                                     1
#define DOIP_NOT_SUPPORTED                             2

// \todo move these values to class DoIP_Connection and transform them to an enum class
#define DOIP_DM_ACKCODE_SUCCESS                        0x00U

#define DOIP_DM_NACKCODE_INVALID_SA                    0x02U
#define DOIP_DM_NACKCODE_UNKNOWN_TA                    0x03U
#define DOIP_DM_NACKCODE_MSG_TOO_LARGE                 0x04U
#define DOIP_DM_NACKCODE_OUT_OF_MEM                    0x05U
#define DOIP_DM_NACKCODE_TA_UNREACHABLE                0x06U
#define DOIP_DM_NACKCODE_UNKNOWN_NET                   0x07U
#define DOIP_DM_NACKCODE_TP_ERROR                      0x08U

#define DOIP_DM_NACKCODE_UNDEFINED                     0xFFU
// end todo

constexpr uint16_t DOIP_TESTER_ADDRESS_INIT { 0xFFFFU };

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
   DoIP_ChannelType type;           //!< type of channel used to reach the target
   uint16_t         targetSA;       //!< address of the target
   uint32_t         targetBaseAddr; //!< e.g. for IsoTp NormalFixed
   uint16_t         targetAddrExt;  //!< e.g. for IsoTp NormalFixed
   uint8_t          busNumber;      //!< bus number to reach the target
};

struct DoIP_RoutingActivationCfg
{
   DoIP_RoutingActivationCfg()
      : bAuthRequ( false )
   {
   }

   bool                                    bAuthRequ; // indicate that authentication is required for the route
   std::list<DoIP_RoutingActivationTarget> targetCfg; // list of all targets that can be reached by this route
};


struct DoIP_TesterCfg
{
   DoIP_TesterCfg( uint16_t numEchoBytesDiagAckNack_ = 0U, uint8_t priority_ = 0U )
      : numEchoBytesDiagAckNack( numEchoBytesDiagAckNack_ ),
        priority( priority_ )
   {
   }

   uint16_t                                     numEchoBytesDiagAckNack; //!< Minimum number of bytes which are sent back to the tester from the original diagnostic message which is currently being ACK / NACK. According to DoIP big enough to store 0x1999.9999.9999.9999
   uint8_t                                      priority;                //!< Priority of this Tester


   //! define a route (routeNumber or actNum) and the channels (DoIP_RoutingActivationCfg) that belong to the route
   //! map<routeNumber, DoIP_RoutingActivationCfg>
   std::map<uint8_t, DoIP_RoutingActivationCfg> oRouteActCfg {};
};

struct DoIPLocalCfg
{
   uint8_t     doIpProtocolVersion { 0U };                     //!< DoIP protocol version
   uint8_t     doIpProtocolVersionInv { 0U };                  //!< DoIP protocol version (inverted)
   std::string ethInterfaceName { "" };                        //!< Ethernet Name of the target ECU.
   uint8_t     busNumber { 0U };                               //!< It specifies the number of the ethernet bus.
   uint16_t    portNumber { 0U };                              //!< DoIP UDP port or TCP port for unsecure communication.
   uint16_t    localTargetSA { 0U };                           //!< Address of the diagnostic server.
   std::string eid { "" };                                     //!< Entity Identification, usually corresponds to the MAC address. Its length is 2 bytes and the range goes from 0x00 to 0xFF.
   std::string gid { "" };                                     //!< Group Identification
   std::string vin { "" };                                     //!< Vehicle Identification Number.
   bool        m_bUseOemSpecificRoutingActRespBytes { false }; //!< Use 13 bytes if this is true and 9 bytes otherwise for response message of RoutingActivation.
   bool        m_bUseGIDVINStatusByte { false };               //!< We will use 33 bytes if this is true and 32 bytes otherwise for vehicle announcement message.
   uint32_t    aliveCheckResponseTimeout { 0U };               //!< This timeout specifies the maximum time that a DoIP entity waits for an alive check response after having written an alive check request on the TCP DATA socket. Thus, the timer elapses if the underlying TCP stack is unable to deliver the alive check request message. (Unit: ms).
   uint32_t    generalInactivityTime { 0U };                   //!< This timeout specifies the maximum time of inactivity on a TCP DATA socket (no data received or sent) before it is closed by the DoIP entity. The value is in ms.
   uint32_t    initialInactivityTime { 0U };                   //!< This timeout specifies the maximum time of inactivity directly after a TCP DATA socket is established. After the specified time without routing activation, the TCP DATA socket is closed by the DoIP entity. The value is in ms.
   uint32_t    initialVehicleAnnouncementTime { 0U };          //!< This timing parameter specifies the initial time that a DoIP entity waits until it responds to a vehicle identification request and the time that a DoIP entity waits until it transmits a vehicle announcement message after a valid IP address is configured.
   //!< The value of this timing parameter shall be determined randomly between the minimum and the maximum value. Value range from 0 to 500 ms.
   uint32_t    vehicleAnnouncementInterval { 0U };             //!< This timing parameter specifies the time between the vehicle announcement messages that are sent by the DoIP entities after a valid IP address has been configured. This value is in ms.
   uint8_t     vehicle_Announcement_Repetition { 0U };         //!< This parameter specifies the number of vehicle announcement messages, which are sent by the DoIP entity, after the configuration of a valid IP address.
   uint32_t    tcpBufferSize { 0U };                           //!< It is the maximum buffer size of DoIP messages.
   uint32_t    tcpMaxMessageSize { 0U };                       //!< It is the maximum size of DoIP messages that can be accepted by the diagnostic server.
   uint32_t    udpBufferSize { 0U };
};

} // namespace doip

} // namespace dia

#endif // DOIP_TYPES_H
