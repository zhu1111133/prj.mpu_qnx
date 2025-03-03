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

#ifndef SOMEIP_CONFIGURATION_STORER_H
#define SOMEIP_CONFIGURATION_STORER_H

#include "config_types.h"
#include "enumeration_types.h"

#define D_CONFIG_APPLICATIONS "applications"
#define D_CONFIG_NAME "name"
#define D_CONFIG_CLIENT_DEFINITIONS "client_definitions"
#define D_CONFIG_CLIENT_ID "client_id"
#define D_CONFIG_SERVICE_ID "service_id"
#define D_CONFIG_INSTANCE_ID "instance_id"
#define D_CONFIG_CLIENT_SERVER_OPERATIONS "client_server_operations"
#define D_CONFIG_METHOD_ID "method_id"
#define D_CONFIG_SERVICES "services"
#define D_CONFIG_REQUIRED_SERVICES "required_services"
#define D_CONFIG_SERVICE_INSTANCE_PRIO "service_instance_priority"
#define D_CONFIG_SERVICES_MAJOR "major"
#define D_CONFIG_SERVICES_MINOR "minor"
#define D_CONFIG_SRC_IPV4_ADDRESS "src_ipv4_address"
#define D_CONFIG_SRC_IPV4_ADDRESS_PRIO "src_ipv4_address_priority"
#define D_CONFIG_IPV4_TTL "ipv4_ttl"
#define D_CONFIG_SRC_PORT "src_port"
#define D_CONFIG_SRC_UNRELIABLE_PORT "src_unreliable_port"
#define D_CONFIG_SRC_UNRELIABLE_PORT_PRIO "src_unreliable_port_priority"
#define D_CONFIG_SRC_RELIABLE_PORT "src_reliable_port"
#define D_CONFIG_SRC_RELIABLE_PORT_PRIO "src_reliable_port_priority"
#define D_CONFIG_KEEP_ALIVE "keep_alive"
#define D_CONFIG_KEEP_ALIVE_INTERVAL "interval"
#define D_CONFIG_KEEP_ALIVE_PROBES_MAX "probes_max"
#define D_CONFIG_KEEP_ALIVE_ENABLE "enable"
#define D_CONFIG_KEEP_ALIVE_TIME "time"
#define D_CONFIG_SRC_PORT_MAX 0xFFFF
#define D_CONFIG_SRC_PORT_DEF 0
#define D_CONFIG_DELAY_INITIAL_OFFER "initial_offer"
#define D_CONFIG_DELAY_INITIAL_FIND "initial_find"
#define D_CONFIG_DELAY_MIN "minimum"
#define D_CONFIG_DELAY_MAX "maximum"
#define D_CONFIG_REPETITION_BASE "repetition_base"
#define D_CONFIG_REPETITION_MAX "repetition_max"
#define D_CONFIG_TTL_OFFER "offer_ttl"
#define D_CONFIG_TTL_OFFER_DEF D_UMEDIUMINT_MAX_RANGE
#define D_CONFIG_TTL_FIND "find_ttl"
#define D_CONFIG_TTL_FIND_DEF D_UMEDIUMINT_MAX_RANGE
#define D_CONFIG_CYCLIC_OFFER "cyclic_offer"
#define D_CONFIG_EVENTGROUPS "eventgroups"
#define D_CONFIG_EVENTGROUP_ID "eventgroup_id"
#define D_CONFIG_MULTICAST_THRESHOLD "multicast_threshold"
#define D_CONFIG_MULTICAST_THRESHOLD_DEF 0
#define D_CONFIG_MULTICAST "multicast"
#define D_CONFIG_MULTICAST_DST_IPV4_ADDR "dst_ipv4_address"
#define D_CONFIG_MULTICAST_DST_PORT "dst_port"
#define D_CONFIG_MULTICAST_DST_PORT_MAX 0xFFFF
#define D_CONFIG_MULTICAST_DST_PORT_DEF 0

#define D_CONFIG_SUBSCRIBE_RETRY_DELAY "subscribe_retry_delay"
#define D_CONFIG_SUBSCRIBE_RETRY_DELAY_DEF static_cast<uint32_t>(10)
#define D_CONFIG_SUBSCRIBE_RETRY_MAX "subscribe_retry_max"

#define D_CONFIG_EVENTS "events"
#define D_CONFIG_EVENT_ID "event_id"
#define D_CONFIG_EVENT_BURST_SIZE "event_burstSize"
#define D_CONFIG_EVENT_BURST_SIZE_MIN static_cast<uint32_t>(1)
#define D_CONFIG_EVENT_BURST_SIZE_DEF static_cast<uint32_t>(1)
#define D_CONFIG_EVENT_BURST_SIZE_MAX static_cast<uint32_t>(4294967294)
#define D_CONFIG_EVENT_MAX_SEG_LEN "event_maximum_segment_length"
#define D_CONFIG_EVENT_MAX_SEG_LEN_DEF 1392
#define D_CONFIG_EVENT_MAX_SEG_LEN_CEIL 1392
#define D_CONFIG_EVENT_SEPARATION_TIME "event_separation_time"
#define D_CONFIG_EVENT_SEPARATION_TIME_DEF 0
#define D_CONFIG_EVENT_SESSION_HANDLING "session_handling"
#define D_CONFIG_EVENT_SESSION_HANDLING_ACTIVE "SESSION-HANDLING-ACTIVE"
#define D_CONFIG_EVENT_SESSION_HANDLING_INACTIVE "SESSION-HANDLING-INACTIVE"

#define D_CONFIG_METHODS "methods"
#define D_CONFIG_METHOD_BURST_SIZE_REQUEST "method_burstSize_request"
#define D_CONFIG_METHOD_BURST_SIZE_RESPONSE "method_burstSize_response"
#define D_CONFIG_METHOD_BURST_SIZE_MIN static_cast<uint32_t>(1)
#define D_CONFIG_METHOD_BURST_SIZE_DEF static_cast<uint32_t>(1)
#define D_CONFIG_METHOD_BURST_SIZE_MAX static_cast<uint32_t>(4294967294)
#define D_CONFIG_METHOD_MAX_SEG_LEN_REQUEST "method_maximum_segment_length_request"
#define D_CONFIG_METHOD_MAX_SEG_LEN_RESPONSE "method_maximum_segment_length_response"
#define D_CONFIG_METHOD_MAX_SEG_LEN_DEF 1392
#define D_CONFIG_METHOD_MAX_SEG_LEN_CEIL 1392
#define D_CONFIG_METHOD_SEPARATION_TIME_REQUEST "method_separation_time_request"
#define D_CONFIG_METHOD_SEPARATION_TIME_RESPONSE "method_separation_time_response"
#define D_CONFIG_METHOD_SEPARATION_TIME_DEF static_cast<uint32_t>(0)

#define D_CONFIG_IS_FIELD "is_field"
#define D_CONFIG_IS_FIELD_DEF "false"
#define D_CONFIG_IS_RELIABLE "is_reliable"
#define D_CONFIG_IS_RELIABLE_DEF "false"
#define D_CONFIG_UDP_COLLECTION_TRIGGER "udp_collection_trigger"
#define D_CONFIG_UDP_COLLECTION_TRIGGER_DEF 0
#define D_CONFIG_UDP_COLLECTION_BUFFER_TIMEOUT "udp_collection_buffer_timeout"
#define D_CONFIG_UDP_COLLECTION_BUFFER_TIMEOUT_DEF 0

#define D_CONFIG_REQUEST_RESPONSE "request_response"
#define D_CONFIG_REQUEST_RESPONSE_MIN "minimum"
#define D_CONFIG_REQUEST_RESPONSE_MAX "maximum"
#define D_CONFIG_TTL "ttl"
#define D_CONFIG_TTL_DEF D_UMEDIUMINT_MAX_RANGE

#define D_CONFIG_UDP_BUFFER_SIZE_TRESH "udp_collection_buffer_size_threshold"
#define D_CONFIG_UDP_BUFFER_SIZE_TRESH_DEF static_cast<uint16_t>(1400)
#define D_CONFIG_TLS_SECURE_COM_PROPS "tls_secure_com_props"
#define D_CONFIG_PROTOCOL "protocol"
#define D_CONFIG_TLS_VERSION "tls_version"
#define D_CONFIG_TLS_VERSION_12 "tls12"
#define D_CONFIG_TLS_VERSION_13 "tls13"
#define D_CONFIG_CIPHER_SUITE_NAME "cipher_suite_name"
#define D_CONFIG_KEY_EXCHANGE "key_exchange"

#define D_CONFIG_STATIC_SD_ENABLE "static_sd_enable"
#define D_CONFIG_STATIC_SD_ENABLE_DEF "false"
#define D_CONFIG_STATIC_SD_CONFIG "static_sd_config"
#define D_CONFIG_STATIC_SRC_MULTICAST_IPV4_ADDRESS "static_sd_src_ipv4_multicast_address"
#define D_CONFIG_STATIC_SRC_MULTICAST_PORT "static_sd_src_multicast_port"
#define D_CONFIG_STATIC_SRC_IPV4_ADDRESS "static_sd_src_ipv4_address"
#define D_CONFIG_STATIC_SRC_IPV4_ADDRESS_PRIO "static_sd_src_ipv4_address_priority"
#define D_CONFIG_STATIC_SRC_PORT "static_sd_src_port"
#define D_CONFIG_STATIC_SRC_UNRELIABLE_PORT "static_sd_src_unreliable_port"
#define D_CONFIG_STATIC_SRC_UNRELIABLE_PORT_PRIO "static_sd_src_unreliable_port_priority"
#define D_CONFIG_STATIC_SRC_RELIABLE_PORT "static_sd_src_reliable_port"
#define D_CONFIG_STATIC_SRC_RELIABLE_PORT_PRIO "static_sd_src_reliable_port_priority"
#define D_CONFIG_STATIC_SRC_PORT_MAX 0xFFFF
#define D_CONFIG_STATIC_SRC_PORT_DEF 0
#define D_CONFIG_STATIC_SD_DESTINATION_LISTS "static_sd_destination_lists"
#define D_CONFIG_STATIC_DST_IPV4_ADDRESS "static_sd_dst_ipv4_address"
#define D_CONFIG_STATIC_DST_PORT "static_sd_dst_port"
#define D_CONFIG_STATIC_DST_UNRELIABLE_PORT "static_sd_dst_unreliable_port"
#define D_CONFIG_STATIC_DST_RELIABLE_PORT "static_sd_dst_reliable_port"
#define D_CONFIG_STATIC_DST_PORT_MAX 0xFFFF
#define D_CONFIG_STATIC_DST_PORT_DEF 0

#define D_CONFIG_SERVICE_DISCOVERY "service_discovery"
#define D_CONFIG_SD_SRC_IPV4_ADDRESS "sd_src_ipv4_address"
#define D_CONFIG_SD_DST_IPV4_MULTICAST_ADDRESS "sd_dst_ipv4_multicast_address"
#define D_CONFIG_SD_PORT "sd_port"
#define D_CONFIG_SD_PRIO "sd_priority"
#define D_CONFIG_SD_NETWORK_MASK "network_mask"
#define D_CONFIG_SD_PORT_MAX 0xFFFF
#define D_CONFIG_SD_PORT_DEF static_cast<uint16_t>(30490)
#define D_CONFIG_SD_NETWORK_MASK_DEF "255.255.255.0"

#define D_CONFIG_RECEIVED_TP "received_tp"
#define D_CONFIG_MAX_UDP_RX_BUF_SIZE "udp_maximum_receive_buffer_size"
#define D_CONFIG_DEF_UDP_RX_BUF_SIZE static_cast<uint32_t>(1)
#define D_CONFIG_UDP_CANCEL_OVERLAP_DATA "udp_cancel_overlapped_data"
#define D_CONFIG_UDP_SEGMENT_WAIT_TIME "wait_timer_for_segmented_data"
#define D_CONFIG_DEF_UDP_SEGMENT_WAIT_TIME static_cast<uint32_t>(180000)
#define D_CONFIG_SD_COLLECTION_TIMEOUT "sd_collection_timeout"
#define D_CONFIG_SD_COLLECTION_TIMEOUT_DEF static_cast<uint32_t>(0)
#define D_CONFIG_TX_BUFFER_SIZE_SOMEIP_MSG_MAX "max_tx_buffer_size_for_someip_msg"
#define D_CONFIG_TX_BUFFER_SIZE_SOMEIP_MSG_DEF static_cast<uint32_t>(100)
#define D_CONFIG_METHOD_RESPONSE_TIMEOUT "method_response_timeout"
#define D_CONFIG_METHOD_RESPONSE_TIMEOUT_DEF static_cast<uint32_t>(1000)
#define D_CONFIG_METHOD_RESPONSE_TIMEOUT_MIN static_cast<uint32_t>(1)
#define D_CONFIG_METHOD_RESPONSE_TIMEOUT_MAX static_cast<uint32_t>(std::numeric_limits<uint32_t>::max())
#define D_CONFIG_SOCKET_POLLING_TIMEOUT "socket_polling_timeout"
#define D_CONFIG_SOCKET_POLLING_TIMEOUT_DEF static_cast<uint32_t>(0)
#define D_CONFIG_SOCKET_POLLING_TIMEOUT_MIN static_cast<uint32_t>(0)
#define D_CONFIG_SOCKET_POLLING_TIMEOUT_MAX static_cast<uint32_t>(std::numeric_limits<uint32_t>::max())
#define D_CONFIG_SOCKET_POLLING_PERIOD "socket_polling_period"
#define D_CONFIG_SOCKET_POLLING_PERIOD_DEF static_cast<uint32_t>(100)
#define D_CONFIG_SOCKET_POLLING_PERIOD_MIN static_cast<uint32_t>(0)
#define D_CONFIG_SOCKET_POLLING_PERIOD_MAX static_cast<uint32_t>(std::numeric_limits<uint32_t>::max())
#define D_CONFIG_MULTICAST_LOOP "multicast_loop"
#define D_CONFIG_MULTICAST_LOOP_DEF "false"
#define D_CONFIG_MONITOR_LINK_STATE_PERIOD "monitor_link_state_period"
#define D_CONFIG_MONITOR_LINK_STATE_PERIOD_DEF static_cast<uint32_t>(1)
#define D_CONFIG_MONITOR_LINK_STATE_PERIOD_MIN static_cast<uint32_t>(1)
#define D_CONFIG_MONITOR_LINK_STATE_PERIOD_MAX static_cast<uint32_t>(std::numeric_limits<uint32_t>::max())

#define D_CONFIG_SO_RCVBUF "so_rcv_buf"
#define D_CONFIG_SO_RCVBUF_UDP "so_rcv_buf_for_unreliable_port"
#define D_CONFIG_SO_RCVBUF_TCP "so_rcv_buf_for_reliable_port"
#define D_CONFIG_SO_RCVBUF_DEF static_cast<uint32_t>(0)

#define D_CONFIG_THREAD_CONFIG "thread_config"
#define D_CONFIG_MAX_THREADS "max_threads"
#define D_CONFIG_MIN_THREAD_COUNT static_cast<uint8_t>(64)
#define D_CONFIG_MAX_THREAD_COUNT static_cast<uint8_t>(255)
#define D_CONFIG_DEF_THREAD_COUNT_AA D_CONFIG_MAX_THREAD_COUNT
#define D_CONFIG_DEF_THREAD_COUNT_SD D_CONFIG_MAX_THREAD_COUNT
#define D_CONFIG_MAX_TIMERS "max_timers"
#define D_CONFIG_MIN_TIMER_COUNT static_cast<uint8_t>(16)
#define D_CONFIG_MAX_TIMER_COUNT static_cast<uint8_t>(255)
#define D_CONFIG_DEF_TIMER_COUNT_AA D_CONFIG_MAX_TIMER_COUNT
#define D_CONFIG_DEF_TIMER_COUNT_SD D_CONFIG_MAX_TIMER_COUNT
#define D_CONFIG_MAX_DISPATCHERS "max_dispatchers"
#define D_CONFIG_MIN_DISPATCHER_COUNT static_cast<uint8_t>(16)
#define D_CONFIG_MAX_DISPATCHER_COUNT static_cast<uint8_t>(255)
#define D_CONFIG_DEF_DISPATCHER_COUNT D_CONFIG_MAX_DISPATCHER_COUNT
#define D_CONFIG_DISPATCH_QUEUE_LIMIT "dispatch_queue_limit"
#define D_CONFIG_MIN_DISPATCH_QUEUE_LIMIT static_cast<uint32_t>(100)
#define D_CONFIG_MAX_DISPATCH_QUEUE_LIMIT static_cast<uint32_t>(4294967295)
#define D_CONFIG_DEF_DISPATCH_QUEUE_LIMIT D_CONFIG_MIN_DISPATCH_QUEUE_LIMIT
#define D_CONFIG_MIN_VLAN_PRIORITY uint8_t(0)
#ifdef _QNX_
#    define D_CONFIG_MAX_VLAN_PRIORITY uint8_t(7)
#else
#    define D_CONFIG_MAX_VLAN_PRIORITY uint8_t(6)
#endif

#define D_CONFIG_SERIALIZER "serializer"
#define D_CONFIG_SERIALIZER_SIGNALBASED "signalBased"
#define D_CONFIG_SERIALIZER_SOMEIP "someip"

namespace ara
{
namespace com
{
namespace someip
{
struct client_defs_t
{
    /* RULECHECKER_comment(1, 6, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    uint16_t client_id     = 0U;
    uint16_t service_id    = 0U;
    uint16_t instance_id   = 0U;
    uint8_t major_version  = 0U;
    uint32_t minor_version = 0U;
    ara::core::Vector<uint16_t> method_ids{};
};

struct tls_values
{
    /* RULECHECKER_comment(1, 4, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ara::core::String protocol{};
    ara::core::String version{};
    ara::core::String cipher_suite{};
    ara::core::String key_exchange{};
};

enum service_type
{
    SERVICES = 0,
    REQUIRED_SERVICES
};

class config_storer
{
    // Member Variables

public:
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    config_storer(std::shared_ptr<someip_config_s> config_local);
    ~config_storer()
    {
    }
    // rule of five
    config_storer()                     = delete;
    config_storer(const config_storer&) = default;
    config_storer(config_storer&&)      = default;
    config_storer& operator=(const config_storer&) = delete;
    config_storer& operator=(config_storer&&) = delete;

    void init_configuration(e_config_app& p_config_type);
    /**
     * \brief Set default values for top-level optional configuration parameters.
     *
     */
    void add_config_default_values() const;

    // applications
    void init_application();
    bool add_application_value(ara::core::StringView& name, const char* value) const;
    void store_application() const;
    void init_client_defs();
    bool add_application_client_def() const;
    // services
    void init_services(service_type p_service_type);
    bool add_services_value(ara::core::StringView& name, const char* value) const;
    bool store_services();
    void init_services_initial_offer_find();
    bool add_services_initial_offer_find_value(ara::core::StringView& name, const char* value) const; // name load
    bool store_services_initial_offer_find() const;                                                   // name add
    bool add_services_request_response_value(ara::core::StringView& name, const char* value) const;
    bool add_services_src_address(const char* value) const;
    bool add_services_src_port_value(ara::core::StringView& name, const char* value) const;
    bool add_services_keep_alive_value(ara::core::StringView& name, const char* value) const;
    bool add_services_sd_value(ara::core::StringView& name, const char* value) const;
    bool add_services_static_sd_value(ara::core::StringView& name, const char* value) const;
    bool add_services_so_rcv_value(ara::core::StringView& name, const char* value) const;
    bool add_services_ipv4_ttl_value(ara::core::StringView& name, const char* value) const;
    bool add_services_vlan_priority(ara::core::StringView& name, const char* value) const;
    bool init_services_event();
    bool add_services_event_value(ara::core::StringView& name, const char* value) const;
    bool store_services_event() const;
    bool init_services_method();
    bool add_services_method_value(ara::core::StringView& name, const char* value) const;
    bool store_services_method() const;
    bool init_services_vlan();
    bool add_services_vlan_value(ara::core::StringView& name, const char* value) const;
    bool store_services_vlan() const;
    bool init_services_eventgroup();
    bool add_services_eventgroup_value(ara::core::StringView& name, const char* value) const;
    bool add_services_eventgroup_event(const char* value) const;
    bool store_services_eventgroup() const;
    void init_services_static_sd_dst_list();
    bool add_services_static_sd_dst_list_value(ara::core::StringView& name, const char* value) const; // name load
    bool store_services_static_sd_dst_list() const;                                                   // name add
    void init_services_tls_props();
    bool add_services_static_tls_props_value(ara::core::StringView& name, const char* value) const; // name load
    bool store_services_static_tls_props() const;                                                   // name add
    // other
    bool add_thread_config_value(ara::core::StringView& name, const char* value) const;
    bool add_received_tp_value(ara::core::StringView& name, const char* value) const;
    bool add_max_msg_buffer_size_value(ara::core::StringView& name, const char* value) const;
    bool add_sd_collection_timeout_value(ara::core::StringView& name, const char* value) const;
    void set_aa_ipv4_ttl() const;
    void set_sd_ipv4_ttl() const;
    void set_aa_keep_alive() const;
    void set_aa_vlan_priority() const;
    void set_sd_vlan_priority() const;
    bool verify_static_sd_enable() const;
    /**
     * \brief Add multicast_loop parameter value if present in config.
     *
     * \param[in] name multicast_loop configuration
     * \param[in] value string representation of enabling or disabling multicast_loop
     * \return true always; in case of invalid value, use the default value instead.
     */
    bool add_multicast_loop_value(ara::core::StringView& name, const char* value) const;
    /**
     * \brief Add method_response_timeout parameter value if present in config.
     *
     * \param[in] name method_response_timeout
     * \param[in] value string representation of the decimal uint32_t value (in seconds)
     * \return true always; in case of invalid value, use the default value instead.
     */
    bool add_method_response_timeout_value(ara::core::StringView& name, const char* value) const;
    /**
     * @brief Add socket polling value if present in config.
     * 
     * @param name "socket_polling_timeout" or "socket_polling_period"
     * @param value string representation of the decimal uint32_t value (in milliseconds)
     * @return true always; in case of invalid value, use the default value instead. 
     */
    bool add_socket_polling_timeout_value(ara::core::StringView& name, const char* value) const;
     /**
     * @brief Add monitor link state period value if is present in config.
     * 
     * @param name "monitor_link_state_period"
     * @param value string representation of the decimal uint32_t value (in seconds)
     * @return true always; in case of invalid value, use the default value instead. 
     */
    bool add_monitor_link_state_period_value(ara::core::StringView& name, const char* value) const;

    // utility functions
    template<typename T>
    static T convert_string_to_num(const ara::core::String& p_id_str, e_config_id_type p_id_type);

    static E_Error_Code load_protocol(const char* str_value, protocol_type& value);
    static E_Error_Code load_segment_length(const char* str_value, uint16_t& value);
    static E_Error_Code load_session_handling(const char* str_value, bool& value);
    static E_Error_Code load_serializer(const char* str_value, e_serializer& value);

    static E_Error_Code get_string_value(const char* str_value, ara::core::String& value);
    template<typename T>
    static E_Error_Code get_num_value(const char* str_value, T min, T max, T def_value, T& value);
    template<typename T>
    static E_Error_Code get_time_value(const char* str_value, T def_value, config_param_s<T>& value);
    static E_Error_Code get_bool_value(const char* str_value, bool& value);
    static E_Error_Code get_addr_value(const char* str_value,
                                       ara::core::String& value,
                                       e_config_ipv4 ipv4_type = e_config_ipv4::E_UNICAST);
    static ara::core::String get_error_string(E_Error_Code error_code);

private:
    service_type m_service_type = service_type::SERVICES;
    e_config_app m_config_type  = e_config_app::AA;
    std::shared_ptr<someip_config_s> m_config{};

    std::shared_ptr<application_s> m_app_cfg{};
    std::shared_ptr<client_def_map_t> m_client_ids{};
    std::shared_ptr<client_defs_t> m_client_def{};

    std::shared_ptr<service_instance_config_s> m_srv_cfg{};
    std::shared_ptr<initial_delay_s> m_delay_cfg{};
    std::shared_ptr<source_endpoint_s> m_endpoint{};
    std::shared_ptr<event_config_s> m_event{};
    std::shared_ptr<method_config_s> m_method{};
    std::shared_ptr<eventgroup_config_s> m_eventgroup{};
    std::shared_ptr<vlans_element_s> m_vlan{};
    std::shared_ptr<tls_values> m_tls{};
    std::shared_ptr<socket_options> m_socket_option{};
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
