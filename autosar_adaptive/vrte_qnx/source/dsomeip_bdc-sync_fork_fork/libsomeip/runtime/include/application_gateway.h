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

#ifndef SOMEIP_APPLICATION_GATEWAY_H
#define SOMEIP_APPLICATION_GATEWAY_H

#include "config_manager.h"
#include "sd_runtime.h"
#include "someip_handler.h"
#include "someip_map_handler.h"
#include "someip_types.h"
#include "thread_pool.h"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <memory>
#include <mutex>
#include <primitive_types.h>
#include <thread>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \struct padded_atomic_uint8_t
 * \brief Padded atomic uint8_t struct
 */
struct alignas(uint8_t) padded_atomic_uint8_t
{
    /* RULECHECKER_comment(1, 1, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    std::atomic<uint8_t> value{};
    padded_atomic_uint8_t()
    {
        value = 0U;
    }
};

/**
 * \brief Class used as main SOMEIP domain gateway
 */
class application_gateway : public std::enable_shared_from_this<application_gateway>
{
public:
    /**
     * \brief Constructor
     * \param[in] apl_name Application name
     */
    application_gateway(const ara::core::String& apl_name);
    /**
     * \brief Destructor
     */
    virtual ~application_gateway();
    // rule of five
    /**
     * \brief This function is deleted
     */
    application_gateway() = delete;
    /**
     * \brief This function is deleted
     */
    application_gateway(const application_gateway&) = delete;
    /**
     * \brief This function is deleted
     */
    application_gateway(application_gateway&&) = delete;
    /**
     * \brief This function is deleted
     */
    application_gateway& operator=(const application_gateway&) = delete;
    /**
     * \brief This function is deleted
     */
    application_gateway& operator=(application_gateway&&) = delete;

    /**
     * \brief Initializes application gateway class
     */
    void init();
    /**
     * \brief Starts the application_gateway, sd_runtime and the dispatch thread
     */
    void start();
    /**
     * \brief Stops thread for processing queues and stops further SOME/IP
     * processing for the application
     */
    void stop();

    /**
     * \brief Function used for sending SOME/IP messages
     * \param[out] tx_msg Message to be sent
     * \return True if success, otherwise False
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool send_message(std::shared_ptr<message> tx_msg) const;

    /**
     * \brief Function used for sending offer service message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] minor_version Minor version of the service or service instance
     */
    void offer_service(service_id_t service_id,
                       instance_id_t instance_id,
                       major_version_t major_version,
                       minor_version_t minor_version);

    /**
     * \brief Function used for sending stop offer service message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] minor_version Minor version of the service or service instance
     */
    void stop_offer_service(service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major_version,
                            minor_version_t minor_version);

    /**
     * \brief Function used for sending subscribe message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] event_id Event ID  of the service or service instance
     */
    void subscribe(service_id_t service_id, instance_id_t instance_id, major_version_t major, event_id_t event_id);
    /**
     * \brief Function used for sending unsubscribe message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] event_id Event ID  of the service or service instance
     */
    void unsubscribe(service_id_t service_id, instance_id_t instance_id, major_version_t major, event_id_t event_id);

    /**
     * \brief Function used for sending find_service message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] minor_version Minor version of the service or service instance
     */
    void find_service(service_id_t service_id,
                      instance_id_t instance_id,
                      major_version_t major_version,
                      minor_version_t minor_version) const;
    /**
     * \brief Function used for sending stop find service message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] minor_version Minor version of the service or service instance
     */
    void stop_find_service(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major_version,
                           minor_version_t minor_version) const;

    /**
     * \brief Function used for registering availability handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     * \param[in] any_flag Flag indicated whether minor version of FindService is minor version or ANY
     * \param[in] handler function to be called when service is available
     */
    void register_availability_handler(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       minor_version_t minor,
                                       bool any_flag,
                                       const availability_handler_t& handler) const;
    /**
     * \brief Function used for unregistering availability handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     * \param[in] any_flag Flag indicated whether minor version of FindService is minor version or ANY
     */
    void unregister_availability_handler(service_id_t service_id,
                                         instance_id_t instance_id,
                                         major_version_t major,
                                         minor_version_t minor,
                                         bool any_flag) const;

    /**
     * \brief Function used for registering subscription handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] event Event ID  of the service or service instance
     * \param[in] handler function to be called when subscriptionstate is available
     */
    void register_subscriptionstate_handler(service_id_t service_id,
                                            instance_id_t instance_id,
                                            major_version_t major,
                                            event_id_t event,
                                            const sub_state_handler_t& handler);
    /**
     * \brief Function used for unregistering subscription handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] event Event ID  of the service or service instance
     */
    void unregister_subscriptionstate_handler(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major,
                                              event_id_t event);

    /**
     * \brief Function used for registering message handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] method_id Method ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] handler function to be called when message with the same method ID is received
     */
    static void register_message_handler(service_id_t service_id,
                                         instance_id_t instance_id,
                                         method_id_t method_id,
                                         major_version_t major,
                                         const message_handler_t& handler);
    /**
     * \brief Function used for unregistering message handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] method_id Method ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     */
    static void unregister_message_handler(service_id_t service_id,
                                           instance_id_t instance_id,
                                           method_id_t method_id,
                                           major_version_t major);

    /**
     * \brief Function used to check if service instance is available
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     */
    static bool is_available(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major,
                             minor_version_t minor);
    /**
     * \brief Function used to get all available service instances
     * \param[out] instances list of service instances
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void get_available_instances(std::shared_ptr<available_instance_map_t> instances);

private:
    void on_expiry_find_service(service_id_t service_id,
                                instance_id_t instance_id,
                                major_version_t major_version,
                                minor_version_t minor_version,
                                bool is_available,
                                bool has_expired) const;
    void on_rx_offer_service(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_version,
                             minor_version_t minor_version,
                             bool is_reboot_detected,
                             const ara::core::Map<protocol_type, endpoint_t>& ipv4_endpoints);
    void on_rx_stop_offer_service(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major_version,
                                  minor_version_t minor_version) const;
    void on_expiry_offer_service(service_id_t service_id,
                                 instance_id_t instance_id,
                                 major_version_t major_version,
                                 minor_version_t minor_version) const;

    void on_rx_subscribe_ack(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_version,
                             eventgroup_id_t eventgroup_id,
                             const endpoint_t& mcast_endpoint,
                             bool is_reboot_detected) const;
    void on_failure_to_send_subscribe(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major_version,
                                      eventgroup_id_t eventgroup_id) const;
    void on_expiry_tx_subscribe(service_id_t service_id,
                                instance_id_t instance_id,
                                major_version_t major_version,
                                eventgroup_id_t eventgroup_id) const;

    void on_rx_subscribe_nack(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major_version,
                              eventgroup_id_t eventgroup_id) const;
    void on_failure_to_send_subscribe_ack(service_id_t service_id,
                                          instance_id_t instance_id,
                                          major_version_t major_version,
                                          eventgroup_id_t eventgroup_id,
                                          const ara::core::Map<protocol_type, endpoint_t>& ipv4_endpoints) const;
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void invoke_msg_handler(std::shared_ptr<message> msg, e_serializer serializer = e_serializer::E_SOMEIP);

    void on_rx_subscribe(service_id_t service_id,
                         instance_id_t instance_id,
                         major_version_t major_version,
                         eventgroup_id_t eventgroup_id,
                         const ara::core::Map<protocol_type, endpoint_t>& ipv4_endpoints,
                         bool is_initial_data) const;
    void on_rx_unsubscribe(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major_version,
                           eventgroup_id_t eventgroup_id,
                           const ara::core::Map<protocol_type, endpoint_t>& ipv4_endpoints) const;
    void on_rx_tcp_state_request(service_id_t service_id,
                                 instance_id_t instance_id,
                                 major_version_t major_version,
                                 const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                 bool& is_connected);

    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void on_message(std::shared_ptr<message> msg, e_serializer serializer);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void on_update_tx_request_route(tx_route_key_s key, tx_request_route_ptr_t route, e_map_entry_state state) const;
    /* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void on_update_rx_request_route(const rx_route_key_s& key,
                                    rx_request_route_ptr_t route,
                                    e_map_entry_state state) const;
    void notify_availability_status(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major_version,
                                    minor_version_t minor_version,
                                    bool is_available,
                                    bool has_expired) const;
    void notify_subscription_status(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major,
                                    event_id_t event_id,
                                    bool is_subscribed) const;

    /* RULECHECKER_comment(1, 3, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_tx_request_route(std::shared_ptr<service_instance_config_s> config,
                              std::shared_ptr<ip_endpoint_sock_s> tcp_dst = nullptr,
                              std::shared_ptr<ip_endpoint_sock_s> udp_dst = nullptr) const;
    static void del_tx_request_route(service_id_t service_id, instance_id_t instance_id, major_version_t major);

    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void add_rx_request_route(std::shared_ptr<service_instance_config_s> config);
    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void del_rx_request_route(service_id_t service_id,
                                     major_version_t major,
                                     std::shared_ptr<service_instance_config_s> config);
    void load_static_config();
    /* RULECHECKER_comment(1, 4, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void set_tx_route_info(std::shared_ptr<service_instance_config_s> config,
                                  tx_request_route_ptr_t route,
                                  std::shared_ptr<ip_endpoint_sock_s> tcp_dst,
                                  std::shared_ptr<ip_endpoint_sock_s> udp_dst);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void set_tx_methods(std::shared_ptr<service_instance_config_s> config, tx_request_route_ptr_t route) const;
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void set_rx_route_info(std::shared_ptr<service_instance_config_s> config,
                                  ip_endpoint_sock_s& tcp_src,
                                  ip_endpoint_sock_s& udp_src);
    /* RULECHECKER_comment(1, 3, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void set_rx_methods(std::shared_ptr<service_instance_config_s> config,
                               rx_request_route_ptr_t tcp_route,
                               rx_request_route_ptr_t udp_route);
    void on_reboot_detected(const ip_endpoint_sock_s& udp,
                            const ip_endpoint_sock_s& tcp,
                            service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major_version,
                            minor_version_t minor_version);
    void re_subscribe_all(service_id_t service_id, instance_id_t instance_id, major_version_t major);
    /* RULECHECKER_comment(2, 2, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void start_retry_connection(protocol_type transport_protocol,
                                tx_request_route_ptr_t route_event,
                                std::shared_ptr<tx_subscribe_info> eventgroup_info,
                                const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                bool static_sd_enabled);
    /* RULECHECKER_comment(2, 3, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void initialize_subscribe_endpoints(protocol_type transport_protocol,
                                               std::shared_ptr<service_instance_config_s> r_service,
                                               ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                               std::shared_ptr<tx_subscribe_info> eventgroup_info);
    /* RULECHECKER_comment(2, 3, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void retry_connection(protocol_type transport_protocol,
                          tx_request_route_ptr_t route_event,
                          std::shared_ptr<tx_subscribe_info> eventgroup_info,
                          std::shared_ptr<eventgroup_config_s> eventgroup_cfg,
                          const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                          bool is_retry_infinite,
                          bool static_sd_enabled) const;

    ara::core::Vector<std::shared_ptr<message>> get_initial_events(service_id_t service_id,
                                                                   instance_id_t instance_id,
                                                                   major_version_t major,
                                                                   eventgroup_id_t eventgroup_id) const;
    void send_initial_events(eventgroup_id_t eventgroup_id,
                             ara::core::Vector<std::shared_ptr<message>>&& initial_events,
                             const event_endpoint_s& endpoints) const;

    void dequeue_message();
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void enqueue_message(std::shared_ptr<message> msg, e_serializer serializer);

    ara::core::String m_apl_name;

    config_manager& m_cfg_mgr;

    std::shared_ptr<someip_handler> m_someip_handler{};
    std::shared_ptr<sd_runtime> m_sd_runtime{};

    std::atomic<bool> stop_dispatch{false};
    std::atomic<bool> stop_handler{false};
    std::condition_variable m_dequeue_msg_cv{};
    std::condition_variable m_enqueue_msg_cv{};
    std::condition_variable m_handler_order_cv{};
    std::condition_variable m_handler_process_cv{};
    padded_atomic_uint8_t m_running_msg_handlers{};

    std::deque<std::pair<std::shared_ptr<message>, e_serializer>> m_dispatch_queue{};
    std::atomic<bool> m_is_handler_processed;
    std::mutex m_dispatch_mutex{};
    std::mutex m_handler_process_mutex{};

    std::mutex m_msg_handler_mutex{};
    std::condition_variable m_msg_handler_cv{};
};

inline ara::log::LogStream& operator<<(ara::log::LogStream& out, protocol_type& value)
{
    switch (value)
    {
    case protocol_type::TCP:
        out << "TCP";
        break;
    case protocol_type::UDP:
        out << "UDP";
        break;
    case protocol_type::UDP_TCP:
        out << "UDP and TCP";
        break;
    case protocol_type::INIT:
    case protocol_type::UNKNOWN:
    default:
        out << "NONE";
        break;
    }
    return out;
}

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_APPLICATION_GATEWAY_H
