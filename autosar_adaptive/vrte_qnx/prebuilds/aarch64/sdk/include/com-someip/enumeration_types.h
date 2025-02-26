//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#ifndef SOMEIP_ENUMERATION_TYPES_H
#define SOMEIP_ENUMERATION_TYPES_H

#include <cstdint>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \enum entry_type
 * \brief Entries supported
 */
enum class entry_type : uint8_t
{
    FIND_SERVICE       = 0x00U,
    OFFER_SERVICE      = 0x01U,
    SUBS_EVENT_GRP     = 0x06U,
    SUBS_EVENT_GRP_ACK = 0x07U
};

/**
 * \enum option_type
 * \brief Options supported
 */
enum class option_type : uint8_t
{
    CONFIGURATION  = 0x1U,
    LOAD_BALANCING = 0x2U,
    IPv4_ENDPOINT  = 0x4U,
    IPv4_MULTICAST = 0x14U,
    UNKNOWN        = 0xFFU
};

/**
 * \enum allowed_option_type
 * \brief Allowed options
 */
enum class allowed_option_type : uint8_t
{
    CONFIGURATION  = 0x00U,
    LOAD_BALANCING = 0x01U,
    ENDPOINT       = 0x03U,
    MULTICAST      = 0x04U,
    UNKNOWN        = 0xFFU
};

/**
 * \enum protocol_type
 * \brief Protocol types supported
 */
enum class protocol_type : uint8_t
{
    INIT    = 0x00U,
    TCP     = 0x06U,
    UDP     = 0x11U,
    UDP_TCP = (protocol_type::TCP | protocol_type::UDP),
    UNKNOWN = 0xFFU
};

/**
 * \enum IdType
 * \brief Types of IDs supported
 */
enum class IdType : uint8_t
{
    METHOD_ID = 0x1U,
    EVENT_ID,
    GENERAL_ID = 0xFFU
};

/**
 * \enum e_timer_type
 * \brief Timers supported
 */
enum class e_timer_type : uint8_t
{
    TIMER_INIT_TYPE,
    SINGLE_SHOT_TIMER,
    PERIODIC_TIMER
};

/**
 * \enum e_link_status
 * \brief Link statuses supported
 */
enum class e_link_status : uint8_t
{
    CLS_INIT,
    CLS_LINK_UP,
    CLS_LINK_DOWN
};

/**
 * \enum e_subscriber_state
 * \brief Subscriber states supported
 */
enum class e_subscriber_state : uint8_t
{
    PENDING,
    SUBSCRIBED,
    UNSUBSCRIBED
};

/**
 * \enum e_event_state
 * \brief Event states supported
 */
enum class e_event_state : uint8_t
{
    TCP_UNICAST_ONLY,
    UDP_UNICAST_ONLY,
    UDP_MULTICAST_ONLY,
    CANNOT_SEND
};

/**
 * \enum e_message_type
 * \brief Message types supported
 */
enum class e_message_type : uint8_t
{
    REQUEST              = 0x00U, // A request expecting a response
    REQUEST_NO_RETURN    = 0x01U, // A fire & forget request
    NOTIFICATION         = 0x02U, // A request notification/event callback expecting no response
    RESPONSE             = 0x80U, // The response message
    ERROR                = 0x81U, // The response containing the error
    TP_REQUEST           = 0x20U, // A TP request expecting a response
    TP_REQUEST_NO_RETURN = 0x21U, // A TP fire & forget request
    TP_NOTIFICATION      = 0x22U, // A TP request notification/event callback expecting no response
    TP_RESPONSE          = 0xa0U, // The TP response message
    TP_ERROR             = 0xa1U  // The TP response containing an error
};

/**
 * \enum e_return_code
 * \brief Return codes supported
 */
enum class e_return_code : uint8_t
{
    E_OK                      = 0x00U, // No error occurred
    E_NOT_OK                  = 0x01U, // An unspecified error occurred
    E_UNKNOWN_SERVICE         = 0x02U, // The requested Service ID is unknown
    E_UNKNOWN_METHOD          = 0x03U, // The requested Method ID is unknown. Service ID is known
    E_NOT_READY               = 0x04U, // Service ID and Method ID are known. Application not running
    E_NOT_REACHABLE           = 0x05U, // System running the service is not reachable
    E_TIMEOUT                 = 0x06U, // A timeout occurred
    E_WRONG_PROTOCOL_VERSION  = 0x07U, // Version of SOME/IP protocol not supported
    E_WRONG_INTERFACE_VERSION = 0x08U, // Interface version mismatch
    E_MALFORMED_MESSAGE       = 0x09U, // Deserialization error, so that payload cannot be deserialized
    E_WRONG_MESSAGE_TYPE      = 0x0AU, // An unexpected message type was received
    E_E2E_REPEATED            = 0x0BU, // Repeated E2E calculation error
    E_E2E_WRONG_SEQUENCE      = 0x0CU, // Wrong E2E sequence error
    E_E2E                     = 0x0DU, // Not further specified E2E error
    E_E2E_NOT_AVAILABLE       = 0x0EU, // E2E not available
    E_E2E_NO_NEW_DATA         = 0x0FU, // No new data for E2E calculation present
    E_UNKNOWN_EVENT           = 0x10U, // The requested Event ID is unknown. Service ID is known
    E_WRONG_SRC_ADDRESS       = 0x11U, // Source address mismatch
};

/**
 * \brief Configuration type
 *
 */
enum class e_config_app : uint8_t
{
    AA = 0x00U, /**< Configuration for AA */
    SD          /**< Configuration for SD */
};

/**
 * \brief Configuration error codes
 *
 */
enum class E_Error_Code : uint8_t
{
    E_OK = 0x00U,     /**< No error occurred */
    E_NOT_DEFINED,    /**< Parameter is not defined */
    E_NOT_SET,        /**< Value is not set */
    E_IS_ZERO,        /**< Value is set to 0 */
    E_EMPTY,          /**< Array is empty (Size is 0) */
    E_INVALID_VALUE,  /**< Value is invalid */
    E_OUT_OF_RANGE,   /**< Value is out of range */
    E_CANNOT_OPEN,    /**< Config file cannot be opened */
    E_INVALID_FORMAT, /**< Config file format is invalid */
    E_INVALID_IPV4_TX /**< IPv4 transmission protocol invalid */
};

/**
 * \enum e_config_id_type
 * \brief Configuration ID types supported
 */
enum class e_config_id_type : uint8_t
{
    E_UNDEFINED = 0x00U,
    E_INT       = 0x01U,
    E_HEX
};

/**
 * \enum e_config_num_type
 * \brief Config num types supported
 */
enum class e_config_num_type : uint8_t
{
    E_MAJOR = 0x00U,
    E_REPETITION_MAX,
    E_MULTICAST_THRESHOLD,
    E_ACCU_TRIGGER,
    E_COLLECT_TRIGGER,
    E_PORT = 0x10U,
    E_TP_SEGMENT_LEN,
    E_ACCU_BUFFER_THRESHOLD,
    E_TTL   = 0x20U,
    E_MINOR = 0x30U,
    E_UDP_MAX_RCV_BUFFER,
    E_UDP_TP_WAIT_TIME
};

/**
 * \enum e_socket_type
 * \brief Socket types supported
 */
enum class e_socket_type : uint8_t
{
    UDP           = 0x00U,
    UDP_MULTICAST = 0x01U,
    TCP_CLIENT    = 0x02U,
    TCP_SERVER    = 0x03U,
    UNKNOWN       = 0xFFU,
};

/**
 * \enum e_launch_flag
 * \brief Launch types supported
 */
enum class e_launch_flag : uint8_t
{
    NEW_PORT_LAUNCH    = 0x01U, // case: new    ip port && new    service instance
    SHARED_PORT_LAUNCH = 0x02U, // case: opened ip port && new    service instance
    PORT_LAUNCHED      = 0x03U, // case: opened ip port && opened service instance
    DONT_LAUNCH        = 0xFFU,
    DEFAULT            = 0x00U
};

/**
 * \enum e_session_flag
 * \brief Session flags supported
 */
enum class e_session_flag : uint8_t
{
    E_FOUND     = 0x01U, // id is found in the map
    E_NOT_FOUND = 0x02U, // id is not found in the map
    E_MAX_SIZE  = 0x03U, // maximum size of the map is reached
};

/**
 * \enum e_send_trigger
 * \brief Send trigger types supported
 */
enum class e_send_trigger : uint8_t
{
    NORMAL                = 0x01U,
    TP_CALLBACK           = 0x02U,
    ACCUMULATION_CALLBACK = 0x03U
};

/**
 * \enum e_transport_protocol
 * \brief Transport protocols supported
 */
enum class e_transport_protocol : uint8_t
{
    TCP_UNICAST_ONLY,
    UDP_UNICAST_ONLY,
    UDP_MULTICAST_ONLY,
    CANNOT_SEND
};

/**
 * \enum thread_state
 * \brief Thread states supported
 */
enum class thread_state : uint8_t
{
    E_IN_USE     = 0x00U,
    E_AVAILABLE  = 0x01U,
    E_FOR_RETURN = 0x02U
};

/**
 * \enum e_serializer
 * \brief Serializers supported
 */
enum class e_serializer : uint8_t
{
    E_SOMEIP      = 0x0U,
    E_SIGNALBASED = 0x1U
};

/**
 * \enum e_config_ipv4
 * \brief IPv4 configurations supported
 */
enum class e_config_ipv4 : uint8_t
{
    E_UNICAST   = 0x0U,
    E_MULTICAST = 0x1U,
    E_NETMASK   = 0x3U
};

/**
 * \enum e_availability_status
 * \brief Availability statuses supported
 */
enum class e_availability_status : uint8_t
{
    E_FIND_TTL_EXPIRED  = 0x0U,
    E_OFFER_TTL_EXPIRED = 0x1U,
    E_UPDATED           = 0x3U
};

/**
 * \enum e_link_state_type
 * \brief Link state types supported
 */
enum class e_link_state_type : uint8_t
{
    E_LINK_UP      = 0x00U,
    E_LINK_DOWN    = 0x01U,
    E_LINK_UNKNOWN = 0x02U
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
