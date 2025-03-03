//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

/**
 * \file
 */

#ifndef SOMEIP_JSON_STORE_H
#define SOMEIP_JSON_STORE_H

#include "config_storer.h"
#include "config_types.h"
#include "enumeration_types.h"
#include "primitive_types.h"

#include <ara/core/array.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <json/json_parser_interface.h>

constexpr static const uint32_t MAXIMUM_CALLER_DEEPNESS = 32U;
constexpr static const uint32_t MAXIMUM_STRING_SIZE     = 256U;

namespace ara
{
namespace com
{
namespace someip
{
// class config_storer;
class JsonStore final : public bosch::vrte::json::JsonStorerInterface
{
private:
    ara::core::StringView D2_CONFIG_SD                       = "service_discovery_manager";
    ara::core::StringView D2_CONFIG_AA                       = "/COMSIPGATEWAY";
    ara::core::StringView D2_CONFIG_APPLICATIONS             = "applications";
    ara::core::StringView D2_CONFIG_CLIENT_DEFINITIONS       = "client_definitions";
    ara::core::StringView D2_CONFIG_NAME                     = "name";
    ara::core::StringView D2_CONFIG_CLIENT_ID                = "client_id";
    ara::core::StringView D2_CONFIG_SERVICE_ID               = "service_id";
    ara::core::StringView D2_CONFIG_INSTANCE_ID              = "instance_id";
    ara::core::StringView D2_CONFIG_CLIENT_SERVER_OPERATIONS = "client_server_operations";
    ara::core::StringView D2_CONFIG_METHOD_ID                = "method_id";
    ara::core::StringView D2_CONFIG_SERVICE_INSTANCE_PRIO    = "service_instance_priority";
    ara::core::StringView D2_CONFIG_SERVICES                 = "services";
    ara::core::StringView D2_CONFIG_REQUIRED_SERVICES        = "required_services";
    ara::core::StringView D2_CONFIG_SERVICES_MAJOR           = "major";
    ara::core::StringView D2_CONFIG_SERVICES_MINOR           = "minor";
    ara::core::StringView D2_CONFIG_SERVICES_VLANS           = "vlans";
    ara::core::StringView D2_CONFIG_SRC_IPV4_ADDRESS         = "src_ipv4_address";
    ara::core::StringView D2_CONFIG_SRC_IPV4_ADDRESS_PRIO    = "src_ipv4_address_priority";
    ara::core::StringView D2_CONFIG_IPV4_TTL                 = "ipv4_ttl";
    ara::core::StringView D2_CONFIG_SRC_PORT                 = "src_port";
    ara::core::StringView D2_CONFIG_SRC_UNRELIABLE_PORT      = "src_unreliable_port";
    ara::core::StringView D2_CONFIG_SRC_UNRELIABLE_PORT_PRIO = "src_unreliable_port_priority";
    ara::core::StringView D2_CONFIG_SRC_RELIABLE_PORT        = "src_reliable_port";
    ara::core::StringView D2_CONFIG_SRC_RELIABLE_PORT_PRIO   = "src_reliable_port_priority";
    ara::core::StringView D2_CONFIG_KEEP_ALIVE               = "keep_alive";
    ara::core::StringView D2_CONFIG_KEEP_ALIVE_INTERVAL      = "interval";
    ara::core::StringView D2_CONFIG_KEEP_ALIVE_PROBES_MAX    = "probes_max";
    ara::core::StringView D2_CONFIG_KEEP_ALIVE_ENABLE        = "enable";
    ara::core::StringView D2_CONFIG_KEEP_ALIVE_TIME          = "time";
    ara::core::StringView D2_CONFIG_DELAY_INITIAL_OFFER      = "initial_offer";
    ara::core::StringView D2_CONFIG_DELAY_INITIAL_FIND       = "initial_find";
    ara::core::StringView D2_CONFIG_DELAY_MIN                = "minimum";
    ara::core::StringView D2_CONFIG_DELAY_MAX                = "maximum";
    ara::core::StringView D2_CONFIG_REPETITION_BASE          = "repetition_base";
    ara::core::StringView D2_CONFIG_REPETITION_MAX           = "repetition_max";
    ara::core::StringView D2_CONFIG_TTL_OFFER                = "offer_ttl";
    ara::core::StringView D2_CONFIG_TTL_FIND                 = "find_ttl";
    ara::core::StringView D2_CONFIG_CYCLIC_OFFER             = "cyclic_offer";
    ara::core::StringView D2_CONFIG_EVENTGROUPS              = "eventgroups";
    ara::core::StringView D2_CONFIG_EVENTGROUP_ID            = "eventgroup_id";
    ara::core::StringView D2_CONFIG_MULTICAST_THRESHOLD      = "multicast_threshold";
    ara::core::StringView D2_CONFIG_MULTICAST                = "multicast";
    ara::core::StringView D2_CONFIG_MULTICAST_DST_IPV4_ADDR  = "dst_ipv4_address";
    ara::core::StringView D2_CONFIG_MULTICAST_DST_PORT       = "dst_port";

    ara::core::StringView D2_CONFIG_REQUEST_RESPONSE     = "request_response";
    ara::core::StringView D2_CONFIG_REQUEST_RESPONSE_MIN = "minimum";
    ara::core::StringView D2_CONFIG_REQUEST_RESPONSE_MAX = "maximum";
    ara::core::StringView D2_CONFIG_TTL                  = "ttl";

    ara::core::StringView D2_CONFIG_SERVICE_DISCOVERY             = "service_discovery";
    ara::core::StringView D2_CONFIG_SD_SRC_IPV4_ADDRESS           = "sd_src_ipv4_address";
    ara::core::StringView D2_CONFIG_SD_DST_IPV4_MULTICAST_ADDRESS = "sd_dst_ipv4_multicast_address";
    ara::core::StringView D2_CONFIG_SD_PORT                       = "sd_port";
    ara::core::StringView D2_CONFIG_SD_PRIO                       = "sd_priority";
    ara::core::StringView D2_CONFIG_SD_NETWORK_MASK               = "network_mask";

    ara::core::StringView D2_CONFIG_EVENTS                          = "events";
    ara::core::StringView D2_CONFIG_EVENT_ID                        = "event_id";
    ara::core::StringView D2_CONFIG_EVENT_BURST_SIZE                = "event_burstSize";
    ara::core::StringView D2_CONFIG_EVENT_MAX_SEG_LEN               = "event_maximum_segment_length";
    ara::core::StringView D2_CONFIG_EVENT_SEPARATION_TIME           = "event_separation_time";
    ara::core::StringView D2_CONFIG_EVENT_SESSION_HANDLING          = "session_handling";
    ara::core::StringView D2_CONFIG_EVENT_SESSION_HANDLING_ACTIVE   = "SESSION-HANDLING-ACTIVE";
    ara::core::StringView D2_CONFIG_EVENT_SESSION_HANDLING_INACTIVE = "SESSION-HANDLING-INACTIVE";

    ara::core::StringView D2_CONFIG_METHODS                         = "methods";
    ara::core::StringView D2_CONFIG_METHOD_BURST_SIZE_REQUEST       = "method_burstSize_request";
    ara::core::StringView D2_CONFIG_METHOD_BURST_SIZE_RESPONSE      = "method_burstSize_response";
    ara::core::StringView D2_CONFIG_METHOD_MAX_SEG_LEN_REQUEST      = "method_maximum_segment_length_request";
    ara::core::StringView D2_CONFIG_METHOD_MAX_SEG_LEN_RESPONSE     = "method_maximum_segment_length_response";
    ara::core::StringView D2_CONFIG_METHOD_SEPARATION_TIME_REQUEST  = "method_separation_time_request";
    ara::core::StringView D2_CONFIG_METHOD_SEPARATION_TIME_RESPONSE = "method_separation_time_response";

    ara::core::StringView D2_CONFIG_UDP_BUFFER_SIZE_TRESH = "udp_collection_buffer_size_threshold";
    ara::core::StringView D2_CONFIG_TLS_SECURE_COM_PROPS  = "tls_secure_com_props";
    ara::core::StringView D2_CONFIG_PROTOCOL              = "protocol";
    ara::core::StringView D2_CONFIG_TLS_VERSION           = "tls_version";
    ara::core::StringView D2_CONFIG_TLS_VERSION_12        = "tls12";
    ara::core::StringView D2_CONFIG_TLS_VERSION_13        = "tls13";
    ara::core::StringView D2_CONFIG_CIPHER_SUITE_NAME     = "cipher_suite_name";
    ara::core::StringView D2_CONFIG_KEY_EXCHANGE          = "key_exchange";

    ara::core::StringView D2_CONFIG_STATIC_SD_ENABLE                  = "static_sd_enable";
    ara::core::StringView D2_CONFIG_STATIC_SD_CONFIG                  = "static_sd_config";
    ara::core::StringView D2_CONFIG_STATIC_SRC_MULTICAST_IPV4_ADDRESS = "static_sd_src_ipv4_multicast_address";
    ara::core::StringView D2_CONFIG_STATIC_SRC_MULTICAST_PORT         = "static_sd_src_multicast_port";
    ara::core::StringView D2_CONFIG_STATIC_SRC_IPV4_ADDRESS           = "static_sd_src_ipv4_address";
    ara::core::StringView D2_CONFIG_STATIC_SRC_IPV4_ADDRESS_PRIO      = "static_sd_src_ipv4_address_priority";
    ara::core::StringView D2_CONFIG_STATIC_SRC_PORT                   = "static_sd_src_port";
    ara::core::StringView D2_CONFIG_STATIC_SRC_UNRELIABLE_PORT        = "static_sd_src_unreliable_port";
    ara::core::StringView D2_CONFIG_STATIC_SRC_UNRELIABLE_PORT_PRIO   = "static_sd_src_unreliable_port_priority";
    ara::core::StringView D2_CONFIG_STATIC_SRC_RELIABLE_PORT          = "static_sd_src_reliable_port";
    ara::core::StringView D2_CONFIG_STATIC_SRC_RELIABLE_PORT_PRIO     = "static_sd_src_reliable_port_priority";
    ara::core::StringView D2_CONFIG_STATIC_SD_DESTINATION_LISTS       = "static_sd_destination_lists";
    ara::core::StringView D2_CONFIG_STATIC_DST_IPV4_ADDRESS           = "static_sd_dst_ipv4_address";
    ara::core::StringView D2_CONFIG_STATIC_DST_PORT                   = "static_sd_dst_port";
    ara::core::StringView D2_CONFIG_STATIC_DST_UNRELIABLE_PORT        = "static_sd_dst_unreliable_port";
    ara::core::StringView D2_CONFIG_STATIC_DST_RELIABLE_PORT          = "static_sd_dst_reliable_port";

    ara::core::StringView D2_CONFIG_IS_FIELD                      = "is_field";
    ara::core::StringView D2_CONFIG_IS_FIELD_DEF                  = "false";
    ara::core::StringView D2_CONFIG_IS_RELIABLE                   = "is_reliable";
    ara::core::StringView D2_CONFIG_IS_RELIABLE_DEF               = "false";
    ara::core::StringView D2_CONFIG_UDP_COLLECTION_TRIGGER        = "udp_collection_trigger";
    ara::core::StringView D2_CONFIG_UDP_COLLECTION_BUFFER_TIMEOUT = "udp_collection_buffer_timeout";

    ara::core::StringView D2_CONFIG_SERIALIZER             = "serializer";
    ara::core::StringView D2_CONFIG_SERIALIZER_SIGNALBASED = "signalBased";
    ara::core::StringView D2_CONFIG_SERIALIZER_SOMEIP      = "someip";

    ara::core::StringView D2_CONFIG_THREAD_CONFIG        = "thread_config";
    ara::core::StringView D2_CONFIG_MAX_THREADS          = "max_threads";
    ara::core::StringView D2_CONFIG_MAX_TIMERS           = "max_timers";
    ara::core::StringView D2_CONFIG_MAX_DISPATCHERS      = "max_dispatchers";
    ara::core::StringView D2_CONFIG_DISPATCH_QUEUE_LIMIT = "dispatch_queue_limit";

    ara::core::StringView D2_CONFIG_SOCKET_POLLING = "socket_polling";

    ara::core::StringView D2_CONFIG_MONITOR_LINK_STATE_PERIOD = "monitor_link_state_period";

    ara::core::StringView D2_CONFIG_METHOD_RESPONSE_TIMEOUT = "method_response_timeout";

    ara::core::StringView D2_CONFIG_MULTICAST_LOOP = "multicast_loop";

    ara::core::StringView D2_CONFIG_RECEIVED_TP             = "received_tp";
    ara::core::StringView D2_CONFIG_MAX_UDP_RX_BUF_SIZE     = "udp_maximum_receive_buffer_size";
    ara::core::StringView D2_CONFIG_UDP_CANCEL_OVERLAP_DATA = "udp_cancel_overlapped_data";
    ara::core::StringView D2_CONFIG_UDP_SEGMENT_WAIT_TIME   = "wait_timer_for_segmented_data";
    ara::core::StringView D2_CONFIG_SD_COLLECTION_TIMEOUT   = "sd_collection_timeout";

    ara::core::StringView D2_CONFIG_TX_BUFFER_SIZE_SOMEIP_MSG_MAX = "max_tx_buffer_size_for_someip_msg";

    ara::core::StringView D2_CONFIG_SUBSCRIBE_RETRY_DELAY = "subscribe_retry_delay";
    ara::core::StringView D2_CONFIG_SUBSCRIBE_RETRY_MAX   = "subscribe_retry_max";

    ara::core::StringView D2_CONFIG_SO_RCVBUF     = "so_rcv_buf";
    ara::core::StringView D2_CONFIG_SO_RCVBUF_UDP = "so_rcv_buf_for_unreliable_port";
    ara::core::StringView D2_CONFIG_SO_RCVBUF_TCP = "so_rcv_buf_for_reliable_port";

public:
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    JsonStore(e_config_app config_type, std::shared_ptr<someip_config_s> config)
        : m_config_type(config_type), m_config(config), m_config_storer(config_storer(m_config)){};
    ~JsonStore() override       = default;
    JsonStore(const JsonStore&) = delete;
    JsonStore& operator=(const JsonStore&) = delete;
    // rule of five
    JsonStore()            = delete;
    JsonStore(JsonStore&&) = delete;
    JsonStore& operator=(JsonStore&&) = delete;

    bool CreateAndEnterSubnodeArrayToObject(const char* name) noexcept override;
    bool CreateAndEnterSubnodeArrayToArray() noexcept override;
    bool CreateAndEnterSubnodeObjectToObject(const char* name) noexcept override;
    bool CreateAndEnterSubnodeObjectToArray() noexcept override;
    bool AddStringToArray(const char* value) noexcept override;
    bool AddBoolToArray(const bool value) noexcept override;
    bool AddDoubleToArray(const double value) noexcept override;
    bool AddInt32ToArray(const int32_t value) noexcept override;
    bool AddNullToArray() noexcept override;
    bool AddStringToObject(const char* name, const char* value) noexcept override;
    bool AddBoolToObject(const char* name, const bool value) noexcept override;
    bool AddDoubleToObject(const char* name, const double value) noexcept override;
    bool AddInt32ToObject(const char* name, const int32_t value) noexcept override;
    bool AddNullToObject(const char* name) noexcept override;
    bool CloseArrayAndLeaveSubnode() noexcept override;
    bool CloseObjectAndLeaveSubnode() noexcept override;

protected:
    /**
     * @brief current state of the parser. initial state is "STATE_PREFIX"
     */
    enum ParserState
    {
        STATE_PREFIX = 0,
        STATE_SD,
        STATE_AA,
        STATE_APPLICATION_ARRAY,
        STATE_APPLICATION,
        STATE_APPLICATION_CLIENT_DEFS_ARRAY,
        STATE_APPLICATION_CLIENT_DEFS,
        STATE_APPLICATION_CLIENT_SERVER_OPERATION_ARRAY,
        STATE_APPLICATION_CLIENT_SERVER_OPERATION,
        STATE_SERVICES_ARRAY,
        STATE_SERVICES_VLANS_ARRAY,
        STATE_SERVICES,
        STATE_SERVICES_VLANS,
        STATE_SERVICES_INITIAL_OFFER,
        STATE_SERVICES_REQUEST_RESPONSE,
        STATE_SERVICES_IPV4_TTL,
        STATE_SERVICES_SRC_PORT,
        STATE_SERVICES_KEEP_ALIVE,
        STATE_SERVICES_EVENTS_ARRAY,
        STATE_SERVICES_EVENTS,
        STATE_SERVICES_METHODS_ARRAY,
        STATE_SERVICES_METHODS,
        STATE_SERVICES_TLS_ARRAY,
        STATE_SERVICES_TLS,
        STATE_SERVICES_STATIC_SD_CONFIG,
        STATE_SERVICES_STATIC_SRC_PORT,
        STATE_SERVICES_STATIC_DEST_ARRAY,
        STATE_SERVICES_STATIC_DEST,
        STATE_SERVICES_STATIC_DEST_PORT,
        STATE_SERVICES_SERVICE_DISCOVERY,
        STATE_SO_RECV_BUF, //? could not find in original implementation
        STATE_SERVICES_EVENT_GROUPS_ARRAY,
        STATE_SERVICES_EVENT_GROUPS,
        STATE_SERVICES_EVENT_GROUPS_EVENT_ARRAY,
        STATE_SERVICES_EVENT_GROUPS_MULTICAST,
        STATE_REQ_SERVICES_ARRAY,
        STATE_REQ_SERVICES,
        STATE_REQ_SERVICES_VLANS_ARRAY,
        STATE_REQ_SERVICES_VLANS,
        STATE_REQ_SERVICES_INITIAL_FIND,
        STATE_REQ_SERVICES_IPV4_TTL,
        STATE_REQ_SERVICES_SRC_PORT,
        STATE_REQ_SERVICES_KEEP_ALIVE,
        STATE_REQ_SERVICES_EVENTS_ARRAY,
        STATE_REQ_SERVICES_EVENTS,
        STATE_REQ_SERVICES_METHODS_ARRAY,
        STATE_REQ_SERVICES_METHODS,
        STATE_REQ_SERVICES_TLS_ARRAY,
        STATE_REQ_SERVICES_TLS,
        STATE_REQ_SERVICES_STATIC_SD_CONFIG,
        STATE_REQ_SERVICES_STATIC_SRC_PORT,
        STATE_REQ_SERVICES_STATIC_DST_PORT,
        STATE_REQ_SERVICES_EVENT_GROUPS_ARRAY,
        STATE_REQ_SERVICES_EVENT_GROUPS,
        STATE_REQ_SERVICES_EVENT_GROUPS_EVENT_ARRAY,
        STATE_REQ_SERVICES_EVENT_GROUPS_REQUEST_RESPONSE,
        STATE_REQ_SERVICES_SERVICE_DISCOVERY,
        STATE_THREAD_CONFIG,
        STATE_RECEIVED_TP,
        STATE_SERVICES_SO_RCV_BUF,
        STATE_REQ_SERVICES_SO_RCV_BUF,
        STATE_SOCKET_POLLING
    };

    /**
     * @brief bits that holds the information if any variable is set
     */

    /**
     * @brief bits that holds the information if any variable is set from "PREFIX"
     */
    static constexpr uint32_t SD_IS_SET = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t AA_IS_SET = static_cast<uint32_t>(0x01) << 1U;

    /**
     * @brief bits that holds the information if any variable is set from "service_discovery_manager" and "/COMSIPGATEWAY"
     */
    static constexpr uint32_t APPLICATIONS_IS_SET              = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t SERVICES_IS_SET                  = static_cast<uint32_t>(0x01) << 1U;
    static constexpr uint32_t REQUIRED_SERVICES_IS_SET         = static_cast<uint32_t>(0x01) << 2U;
    static constexpr uint32_t RECEIVED_TP_IS_SET               = static_cast<uint32_t>(0x01) << 3U;
    static constexpr uint32_t MAX_TX_BUFFER_SIZE_MSG_IS_SET    = static_cast<uint32_t>(0x01) << 4U;
    static constexpr uint32_t SD_COLLECTION_TIME_OUT_IS_SET    = static_cast<uint32_t>(0x01) << 5U;
    static constexpr uint32_t THREAD_CONFIG_IS_SET             = static_cast<uint32_t>(0x01) << 6U;
    static constexpr uint32_t METHOD_RESPONSE_TIMEOUT_IS_SET   = static_cast<uint32_t>(0x01) << 7U;
    static constexpr uint32_t MULTICAST_LOOP_IS_SET            = static_cast<uint32_t>(0x01) << 8U;
    static constexpr uint32_t SOCKET_POLLING_IS_SET            = static_cast<uint32_t>(0x01) << 9U;
    static constexpr uint32_t MONITOR_LINK_STATE_PERIOD_IS_SET = static_cast<uint32_t>(0x01) << 10U;

    /**
     * @brief bits that holds the information if any variable is set from "applications"
     */
    static constexpr uint32_t NAME_IS_SET            = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t CLIENT_DEFS_IS_SET     = static_cast<uint32_t>(0x01) << 1U;
    static constexpr uint32_t CLIENT_ID_IS_SET       = static_cast<uint32_t>(0x01) << 2U;
    static constexpr uint32_t APP_SERVICE_ID_IS_SET  = static_cast<uint32_t>(0x01) << 3U;
    static constexpr uint32_t APP_INSTANCE_ID_IS_SET = static_cast<uint32_t>(0x01) << 4U;
    static constexpr uint32_t APP_MAJOR_IS_SET       = static_cast<uint32_t>(0x01) << 5U;
    static constexpr uint32_t APP_MINOR_IS_SET       = static_cast<uint32_t>(0x01) << 6U;
    static constexpr uint32_t CLIENT_SRV_OP_IS_SET   = static_cast<uint32_t>(0x01) << 7U;
    static constexpr uint32_t METHOD_ID_IS_SET       = static_cast<uint32_t>(0x01) << 8U;

    /**
     * @brief bits that holds the information if any variable is set from "services" and "req-services"
     */
    static constexpr uint32_t SERVICE_ID_IS_SET            = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t INSTANCE_ID_IS_SET           = static_cast<uint32_t>(0x01) << 1U;
    static constexpr uint32_t SERVICE_INSTANCE_PRIO_IS_SET = static_cast<uint32_t>(0x01) << 2U;
    static constexpr uint32_t MAJOR_IS_SET                 = static_cast<uint32_t>(0x01) << 3U;
    static constexpr uint32_t MINOR_IS_SET                 = static_cast<uint32_t>(0x01) << 4U;
    static constexpr uint32_t CYCLIC_OFFER_IS_SET          = static_cast<uint32_t>(0x01) << 5U;
    static constexpr uint32_t OFFER_TTL_IS_SET             = static_cast<uint32_t>(0x01) << 6U;
    static constexpr uint32_t UDP_COL_BUFF_SIZE_IS_SET     = static_cast<uint32_t>(0x01) << 7U;
    static constexpr uint32_t STATIC_SD_ENABLE_IS_SET      = static_cast<uint32_t>(0x01) << 8U;
    static constexpr uint32_t REQUEST_RESPONSE_IS_SET      = static_cast<uint32_t>(0x01) << 9U;
    static constexpr uint32_t SERVICES_SRC_PORT_IS_SET     = static_cast<uint32_t>(0x01) << 10U;
    static constexpr uint32_t SERVICES_KEEP_ALIVE_IS_SET   = static_cast<uint32_t>(0x01) << 11U;
    static constexpr uint32_t SERVICES_SD_IS_SET           = static_cast<uint32_t>(0x01) << 12U;
    static constexpr uint32_t INITIAL_FIND_IS_SET          = static_cast<uint32_t>(0x01) << 13U;
    static constexpr uint32_t STATIC_SD_CONFIG_IS_SET      = static_cast<uint32_t>(0x01) << 14U;
    static constexpr uint32_t SO_RCV_BUF_IS_SET            = static_cast<uint32_t>(0x01) << 15U;
    static constexpr uint32_t IPV4_TTL_IS_SET              = static_cast<uint32_t>(0x01) << 16U;
    static constexpr uint32_t VLANS_ARRAY_IS_SET           = static_cast<uint32_t>(0x01) << 17U;
    static constexpr uint32_t EVENTS_ARR_IS_SET            = static_cast<uint32_t>(0x01) << 18U;
    static constexpr uint32_t METHODS_ARR_IS_SET           = static_cast<uint32_t>(0x01) << 19U;
    static constexpr uint32_t EVENTGROUPS_ARR_IS_SET       = static_cast<uint32_t>(0x01) << 20U;
    static constexpr uint32_t TLS_SECURE_COM_PROPS_IS_SET  = static_cast<uint32_t>(0x01) << 21U;
    static constexpr uint32_t STATIC_SD_SRC_PORT_IS_SET    = static_cast<uint32_t>(0x01) << 22U;
    static constexpr uint32_t STATIC_DST_PORT_IS_SET       = static_cast<uint32_t>(0x01) << 23U;
    static constexpr uint32_t MULTICAST_IS_SET             = static_cast<uint32_t>(0x01) << 24U;
    static constexpr uint32_t EVENTGROUPS_EVENTS_IS_SET    = static_cast<uint32_t>(0x01) << 25U;
    static constexpr uint32_t STATIC_SD_DEST_LISTS_IS_SET  = static_cast<uint32_t>(0x01) << 26U;
    static constexpr uint32_t EVENTGROUPS_REQ_RES_IS_SET   = static_cast<uint32_t>(0x01) << 27U;
    static constexpr uint32_t STATIC_DEST_PORT_IS_SET      = static_cast<uint32_t>(0x01) << 28U;

    /**
     * @brief bits that holds the information if any variable is set from "initial_offer" and "initial_find"
     */
    static constexpr uint32_t MIN_IS_SET      = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t MAX_IS_SET      = static_cast<uint32_t>(0x01) << 1U;
    static constexpr uint32_t REP_BASE_IS_SET = static_cast<uint32_t>(0x01) << 2U;
    static constexpr uint32_t REP_MAX_IS_SET  = static_cast<uint32_t>(0x01) << 3U;

    /**
     * @brief bits that holds the information if any variable is set from " service_request_response and
     * event_groups_request_response"
     */
    static constexpr uint32_t MIN_SD_IS_SET = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t MAX_SD_IS_SET = static_cast<uint32_t>(0x01) << 1U;

    /**
     * @brief bits that holds the information if any variable is set from "src_ipv4_addresses"
     */
    static constexpr uint32_t SRC_IPV4_ADDRESS_IS_SET      = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t SRC_IPV4_ADDRESS_PRIO_IS_SET = static_cast<uint32_t>(0x01) << 1U;

    /**
     * @brief bits that holds the information if any variable is set from "services_src_port"
     */
    static constexpr uint32_t SRC_UDP_PORT_IS_SET      = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t SRC_UDP_PORT_PRIO_IS_SET = static_cast<uint32_t>(0x01) << 1U;
    static constexpr uint32_t SRC_TCP_PORT_IS_SET      = static_cast<uint32_t>(0x01) << 2U;
    static constexpr uint32_t SRC_TCP_PORT_PRIO_IS_SET = static_cast<uint32_t>(0x01) << 3U;

    /**
     * @brief bits that holds the information if any variable is set from "services_keep_alive"
     */
    static constexpr uint32_t KEEP_ALIVE_INTERVAL_IS_SET   = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t KEEP_ALIVE_PROBES_MAX_IS_SET = static_cast<uint32_t>(0x01) << 1U;
    static constexpr uint32_t KEEP_ALIVE_ENABLE_IS_SET     = static_cast<uint32_t>(0x01) << 2U;
    static constexpr uint32_t KEEP_ALIVE_TIME_IS_SET       = static_cast<uint32_t>(0x01) << 3U;

    /**
     * @brief bits that holds the information if any variable is set from "events" and "methods"
     */
    static constexpr uint32_t MTD_IS_SET            = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t IS_FIELD_IS_SET       = static_cast<uint32_t>(0x01) << 1U;
    static constexpr uint32_t IS_RELIABLE_IS_SET    = static_cast<uint32_t>(0x01) << 2U;
    static constexpr uint32_t MTD_BURST_SIZE_IS_SET = static_cast<uint32_t>(0x01) << 3U;
    static constexpr uint32_t MTD_MAX_SEG_IS_SET    = static_cast<uint32_t>(0x01) << 4U;
    static constexpr uint32_t MTD_SEP_TIME_IS_SET   = static_cast<uint32_t>(0x01) << 5U;
    static constexpr uint32_t SESSION_HAND_IS_SET   = static_cast<uint32_t>(0x01) << 6U;
    static constexpr uint32_t UDP_COL_TRIG_IS_SET   = static_cast<uint32_t>(0x01) << 7U;
    static constexpr uint32_t UDP_COL_TO_IS_SET     = static_cast<uint32_t>(0x01) << 8U;
    static constexpr uint32_t SERIALIZER_IS_SET     = static_cast<uint32_t>(0x01) << 9U;

    /**
     * @brief bits that holds the information if any variable is set from "event-groups"
     */
    static constexpr uint32_t EVT_GRP_IS_SET                  = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t EVT_GRP_MULTI_THR_IS_SET        = static_cast<uint32_t>(0x01) << 1U;
    static constexpr uint32_t IPV4_ADR_IS_SET                 = static_cast<uint32_t>(0x01) << 2U;
    static constexpr uint32_t PORT_IS_SET                     = static_cast<uint32_t>(0x01) << 3U;
    static constexpr uint32_t EVT_GRP_SUBS_RETRY_DELAY_IS_SET = static_cast<uint32_t>(0x01) << 4U;
    static constexpr uint32_t EVT_GRP_SUBS_RETRY_MAX_IS_SET   = static_cast<uint32_t>(0x01) << 5U;
    static constexpr uint32_t EVT_GRP_TTL_IS_SET              = static_cast<uint32_t>(0x01) << 6U;

    /**
     * @brief bits that holds the information if any variable is set from "tls_secure_com_props"
     */
    static constexpr uint32_t PROTOCOL_IS_SET     = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t TLS_VER_IS_SET      = static_cast<uint32_t>(0x01) << 1U;
    static constexpr uint32_t CIPHER_SUITE_IS_SET = static_cast<uint32_t>(0x01) << 2U;
    static constexpr uint32_t KEY_EXCHANGE_IS_SET = static_cast<uint32_t>(0x01) << 3U;

    /**
     * @brief bits that holds the information if any variable is set from "services_static_sd_config and
     * req_services_static_sd_config"
     */
    static constexpr uint32_t IPV4_ADR_SD_IS_SET      = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t IPV4_ADR_SD_PRIO_IS_SET = static_cast<uint32_t>(0x01) << 1U;
    static constexpr uint32_t IPV4_MULTI_ADR_IS_SET   = static_cast<uint32_t>(0x01) << 2U;
    static constexpr uint32_t IPV4_MULTI_PORT_IS_SET  = static_cast<uint32_t>(0x01) << 3U;
    static constexpr uint32_t IPV4_DST_ADR_IS_SET     = static_cast<uint32_t>(0x01) << 4U;

    /**
     * @brief bits that holds the information if any variable is set from "services_static_dst_port"
     */
    static constexpr uint32_t DST_UDP_PORT_IS_SET = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t DST_TCP_PORT_IS_SET = static_cast<uint32_t>(0x01) << 1U;

    /**
     * @brief bits that holds the information if any variable is set from "services_so_rcv_buf"
     */
    static constexpr uint32_t SO_RECV_BUF_UDP_IS_SET = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t SO_RECV_BUF_TCP_IS_SET = static_cast<uint32_t>(0x01) << 1U;

    /**
     * @brief bits that holds the information if any variable is set from "service_discovery"
     */
    static constexpr uint32_t IPV4_SD_MULTI_ADR_IS_SET = static_cast<uint32_t>(0x01) << 1U;
    static constexpr uint32_t SD_PORT_IS_SET           = static_cast<uint32_t>(0x01) << 2U;
    static constexpr uint32_t SD_PRIO_IS_SET           = static_cast<uint32_t>(0x01) << 3U;
    static constexpr uint32_t N_MASK_IS_SET            = static_cast<uint32_t>(0x01) << 4U;

    /**
     * @brief bits that holds the information if any variable is set from "thread_config"
     */
    static constexpr uint32_t MAX_THREADS_IS_SET          = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t MAX_TIMERS_IS_SET           = static_cast<uint32_t>(0x01) << 1U;
    static constexpr uint32_t MAX_DISPATCHERS_IS_SET      = static_cast<uint32_t>(0x01) << 2U;
    static constexpr uint32_t DISPATCH_QUEUE_LIMIT_IS_SET = static_cast<uint32_t>(0x01) << 3U;

    /**
     * @brief bits that holds the information if any variable is set from "socket_polling"
     */
    static constexpr uint32_t SOCKET_POLLING_TIMEOUT_IS_SET = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t SOCKET_POLLING_PERIOD_IS_SET  = static_cast<uint32_t>(0x01) << 1U;

    /**
     * @brief bits that holds the information if any variable is set from "received_tp"
     */
    static constexpr uint32_t UDP_MAX_UDP_RX_BUF_SIZE_IS_SET = static_cast<uint32_t>(0x01) << 0U;
    static constexpr uint32_t UDP_CANCEL_OVERLAP_DATA_IS_SET = static_cast<uint32_t>(0x01) << 1U;
    static constexpr uint32_t UDP_SEGMENT_WAIT_TIME_IS_SET   = static_cast<uint32_t>(0x01) << 2U;

    struct client_definition
    {
        /* RULECHECKER_comment(1, 4, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
        client_id_t client_id     = 0U;
        service_id_t service_id   = 0U;
        instance_id_t instance_id = 0U;
        ara::core::Vector<method_id_t> client_server_ops{};
    };
    struct application_info
    {
        /* RULECHECKER_comment(1, 2, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
        ara::core::String name{};
        ara::core::Vector<client_definition> client_definitions{};
    };

    /**
     * @brief currently parsed items of each parsed element. Uses bit defined above
     */
    /* RULECHECKER_comment(1, 1, check_non_private_non_pod_field, "Since these protected member variables are in fact almost equivalent to private member variables", true) */
    uint32_t m_parsed_mask = 0U;

    /**
     * @brief stack to hold older values of "m_parsed_mask"
     */
    /* RULECHECKER_comment(1, 1, check_non_private_non_pod_field, "Since these protected member variables are in fact almost equivalent to private member variables", true) */
    ara::core::Array<std::uint32_t, MAXIMUM_CALLER_DEEPNESS> m_mask_stack{};

    /**
     * @brief current state of the parsed
     */
    /* RULECHECKER_comment(1, 1, check_non_private_non_pod_field, "Since these protected member variables are in fact almost equivalent to private member variables", true) */
    ParserState m_parser_state = STATE_PREFIX;

    /**
     * @brief stack to hold older values of "m_parser_state"
     */
    /* RULECHECKER_comment(1, 1, check_non_private_non_pod_field, "Since these protected member variables are in fact almost equivalent to private member variables", true) */
    ara::core::Array<ParserState, MAXIMUM_CALLER_DEEPNESS> m_state_stack{};

    /**
     * @brief stack index
     */
    /* RULECHECKER_comment(1, 1, check_non_private_non_pod_field, "Since these protected member variables are in fact almost equivalent to private member variables", true) */
    std::size_t m_stack_index = 0;

    /**
     * @brief skipped states
     */
    /* RULECHECKER_comment(1, 1, check_non_private_non_pod_field, "Since these protected member variables are in fact almost equivalent to private member variables", true) */
    uint32_t m_skip_states = 0;

private:
    bool push_state(const ParserState new_state) noexcept;
    bool pop_state() noexcept;
    /**
     * @brief check if a bit of given bitmask was set before
     * @param[in] mask : mask
     * @return true : at least one bit of the mask was set in m_parsed_mask before
     */

    inline bool check_set_before(const uint32_t mask) const noexcept
    {
        return (m_parsed_mask & mask) != 0U;
    }

    /**
     * @brief check if all bits of a given bitmask was set
     * @param[in] required_mask : mask bits that have to be set
     * @param[in] optional_mask : mask bits that can be set or not
     * @return true -> all bits of "required_mask" are set
     */

    inline bool check_parsed_mask(const uint32_t required_mask, const uint32_t optional_mask = 0U) const noexcept
    {
        return ((m_parsed_mask & (~(optional_mask))) == required_mask);
    }

    e_config_app m_config_type;
    std::shared_ptr<someip_config_s> m_config;
    config_storer m_config_storer;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
