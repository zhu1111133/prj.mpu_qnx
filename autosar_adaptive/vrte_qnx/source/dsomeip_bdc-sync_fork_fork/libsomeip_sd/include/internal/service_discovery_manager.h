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

#ifndef SOMEIP_SD_MANAGER_H
#define SOMEIP_SD_MANAGER_H

#include "config_manager.h"
#include "defines.h"
#include "sd_map_handler.h"
#include "sd_message_factory.h"
#include "someip_utility.h"
#include "udp_handler.h"

#include <ara/core/map.h>
#include <ara/core/string.h>

namespace ara
{
namespace com
{
namespace someip
{
using lg_find_ttl_expiry_cbk_t
    = std::function<void(service_id_t, instance_id_t, major_version_t, minor_version_t, const ara::core::String&)>;
using lg_offer_ttl_expiry_cbk_t = std::function<void(service_id_t, instance_id_t, major_version_t, minor_version_t)>;
using lg_availability_cbk_t
    = std::function<void(service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool, option_arr_t&)>;
using lg_server_subscription_cbk_t = std::function<
    void(service_id_t, instance_id_t, eventgroup_id_t, major_version_t, bool, bool, option_arr_t&, bool, bool)>;
using lg_client_subscription_cbk_t = std::function<
    void(service_id_t, instance_id_t, eventgroup_id_t, major_version_t, bool, bool, option_arr_t&, bool, bool)>;
using lg_request_tcp_state_cbk_t
    = std::function<void(service_id_t, instance_id_t, major_version_t, eventgroup_id_t, option_arr_t&)>;
using udp_instance_val_t     = ara::core::Map<service_instance_t, bool>;
using udp_instance_map_t     = ara::core::Map<ip_endpoint_t, udp_instance_val_t>;
using offered_service_list_t = ara::core::Vector<offer_service_keys_s>;
using link_callback_called_map_t = ara::core::Map<service_instance_s, std::atomic<bool>>;
/**
 * \brief Message class used for methods needed for service discovery
 */
class service_discovery_manager
{
public:
    /**
     * \brief Gets instance of service_discovery_manager
     * \return service_discovery_manager instance
     */
    static service_discovery_manager& get();
    /**
     * \brief initialization for service_discovery_manager
     * \return always true
     */
    bool init();
    /**
     * \brief sets udp message callback, starts all udp multicast connection
     */
    void start();
    /**
     * \brief stops all active sending of offer and find, clears all session ids,
     * close all udp multicast connections
     */
    void stop();
    /**
     * \brief Function to set application name of local someip application
     * \param[in] app_name application name of local someip application
     */
    void set_apl_name(const ara::core::String& app_name);
    /**
     * \brief Function invoked from local_gateway to trigger sending of find service
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     * \param[in] send_find Bool value to send find service
     */
    void local_find_service(service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major,
                            minor_version_t minor,
                            bool send_find);
    /**
     * \brief Function invoked from local_gateway to trigger stop find service process
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     */
    void local_stop_find_service(service_id_t service_id,
                                 instance_id_t instance_id,
                                 major_version_t major,
                                 minor_version_t minor);
    /**
     * \brief Function invoked from local_gateway to trigger sending of offer service
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     */
    void local_offer_service(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major,
                             minor_version_t minor);
    /**
     * \brief Function invoked from local_gateway to trigger sending stop offer service
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     */
    void local_stop_offer_service(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major,
                                  minor_version_t minor);
    /**
     * \brief Function for retrying of subscribe
     * \param[in] tx_subscribe Contains subscribe information
     * \param[in] subscriber Struct that contains local someip client information
     */
    /* RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void retry_subscribe(std::shared_ptr<tx_subscribe> tx_subscribe, std::shared_ptr<local_subscriber_s> subscriber);
    /**
     * \brief Function invoked from local_gateway to trigger sending subscribe message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] src_endpoint source endpoint of the local someip application
     */
    void local_subscribe(service_id_t service_id,
                         instance_id_t instance_id,
                         major_version_t major,
                         eventgroup_id_t eventgroup_id,
                         const source_endpoint_s& src_endpoint);
    /**
     * \brief Function invoked from local_gateway to trigger sending of unsubscribe message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] src_endpoint source endpoint of the local someip application
     */
    void local_unsubscribe(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major,
                           eventgroup_id_t eventgroup_id,
                           const source_endpoint_s& src_endpoint);
    /**
     * \brief Sends Subscribe response based on TCP status
     * \param[in] service_id    Unique identifier of the service
     * \param[in] instance_id   Unique identifier of the service instance
     * \param[in] major         Major version of the service
     * \param[in] eventgroup_id Unique identifier of the eventgroup
     * \param[in] endpoints     Eventgroup endpoints
     * \param[in] suback        Flag to determine whether SubAck or SubNack is returned
     */
    void send_subscribe_response(service_id_t service_id,
                                 instance_id_t instance_id,
                                 major_version_t major,
                                 eventgroup_id_t eventgroup_id,
                                 const event_endpoint_s& endpoints,
                                 bool suback);
    /**
     * \brief Function invoked when link status of Comm is changed
     * \param[in] p_link_status e_link_status indicates link status of COMM
     */
    void on_change_link_status(e_link_status p_link_status);
    /**
     * \brief Set callback to local_gateway for find TTL expired
     * \param[in] cbk lg_find_ttl_expiry_cbk callback function of local_gateway
     */
    void set_find_ttl_expiry_cbk(const lg_find_ttl_expiry_cbk_t& cbk);
    /**
     * \brief Set callback to local_gateway for Offer TTL expired
     * \param[in] cbk lg_offer_ttl_expiry_cbk_t callback function of local_gateway
     */
    void set_offer_ttl_expiry_cbk(const lg_offer_ttl_expiry_cbk_t& cbk);
    /**
     * \brief Set callback to local_gateway for changed in availability of service
     * \param[in] cbk lg_availability_cbk_t callback function of local_gateway
     */
    void set_availability_cbk(const lg_availability_cbk_t& cbk);
    /**
     * \brief Set callback to local_gateway for subscription state change in local someip client
     * \param[in] cbk lg_client_subscription_cbk_t callback function of local_gateway
     */
    void set_client_subscribe_cbk(const lg_client_subscription_cbk_t& cbk);
    /**
     * \brief Set callback to local_gateway for subscription state change in remote someip client
     * \param[in] cbk lg_server_subscription_cbk_t  callback function of local_gateway
     */
    void set_server_subscribe_cbk(const lg_server_subscription_cbk_t& cbk);
    /**
     * \brief Sets the callback function for requesting TCP connection status
     * \param[in] cbk callback function
     */
    void set_request_tcp_state_cbk(const lg_request_tcp_state_cbk_t& cbk);

private:
    service_discovery_manager();
    ara::core::String m_apl_name;
    bool process_unicast_init(const ip_endpoint_t& src,
                              const ip_endpoint_t& dst,
                              service_id_t service,
                              instance_id_t instance,
                              major_version_t major);
    void on_offer_ttl_expire(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major,
                             minor_version_t minor);
    void on_find_ttl_expire(service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major,
                            minor_version_t minor);
    void on_subscribe_client_ttl_expire(service_id_t service_id,
                                        instance_id_t instance_id,
                                        major_version_t major,
                                        eventgroup_id_t eventgroup_id,
                                        const source_endpoint_s& src_endpoint);
    void on_subscribe_server_ttl_expire(service_id_t service_id,
                                        instance_id_t instance_id,
                                        major_version_t major,
                                        eventgroup_id_t eventgroup_id,
                                        const event_endpoint_s& event_endpoint);
    void on_send_multicast_offer(service_id_t service_id,
                                 instance_id_t instance_id,
                                 major_version_t major,
                                 minor_version_t minor);
    void on_send_unicast_offer(service_id_t service_id,
                               instance_id_t instance_id,
                               major_version_t major,
                               minor_version_t minor,
                               const ip_endpoint_t& dst_endpoint);
    void on_send_find_service(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major,
                              minor_version_t minor);

    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
    void on_rx_udp_msg(const ip_endpoint_t& src_endpoint,
                       const ip_endpoint_t& dst_endpoint,
                       ara::core::Vector<uint8_t> received_msg_vec);

    void on_udp_link_state_change(const service_instance_t service_instance, e_link_state_type link_state);

    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void create_multicast_offer(std::shared_ptr<tx_offer_service> tx_offer);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void create_unicast_offer(std::shared_ptr<tx_offer_service> tx_offer, const ip_endpoint_t& dst_endpoint);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void create_find_message(std::shared_ptr<tx_find_service> tx_find);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void create_stop_offer_message(std::shared_ptr<tx_offer_service> tx_offer);
    /* RULECHECKER_comment(1, 3, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void create_unsubscribe_message(std::shared_ptr<tx_subscribe> tx_subscribe,
                                           std::shared_ptr<local_subscriber_s> subscriber,
                                           std::shared_ptr<message_sd_impl> sd_message_obj);
    /* RULECHECKER_comment(1, 3, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void create_subscribe_message(std::shared_ptr<tx_subscribe> tx_subscribe,
                                         std::shared_ptr<local_subscriber_s> subscriber,
                                         std::shared_ptr<message_sd_impl> sd_message_obj);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void create_subscribe_ack_message(eventgroup_entry_ptr_t eventgroup_entry,
                                      const ip_endpoint_t& multicast_endpoint,
                                      const ip_endpoint_t& src_endpoint,
                                      const ip_endpoint_t& dst_endpoint,
                                      const event_endpoint_s& event_endpoints);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void create_subscribe_nack_message(eventgroup_entry_ptr_t eventgroup_entry,
                                       const ip_endpoint_t& src_endpoint,
                                       const ip_endpoint_t& dst_endpoint);
    /* RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void process_tx_unsubscribe_message(std::shared_ptr<tx_subscribe> tx_subscribe,
                                        std::shared_ptr<local_subscriber_s> subscriber);
    /* RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void process_tx_subscribe_message(std::shared_ptr<tx_subscribe> tx_subscribe,
                                      std::shared_ptr<local_subscriber_s> subscriber,
                                      bool initial_events);

    /* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool send_subscribe_message(service_id_t service_id,
                                instance_id_t instance_id,
                                major_version_t major,
                                std::shared_ptr<message_sd_impl> sd_message_obj,
                                const source_endpoint_s& src_endpoint);
    /* RULECHECKER_comment(6, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void send_suback_nack_message(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major,
                                  const ip_endpoint_t& src_endpoint,
                                  const ip_endpoint_t& dst_endpoint,
                                  std::shared_ptr<message_sd_impl> sd_message_obj,
                                  const event_endpoint_s& event_endpoints = event_endpoint_s());
    void remote_sd_message(const ip_endpoint_t& src_endpoint,
                           const ip_endpoint_t& dst_endpoint,
                           ara::core::Vector<uint8_t>&& received_msg_vec);

    void remote_offer_service(const ip_endpoint_t& src_endpoint,
                              const ip_endpoint_t& dst_endpoint,
                              entry_ptr_t&& entry,
                              ara::core::Vector<option_ptr_t>&& options,
                              bool is_reboot_detected);
    void remote_stop_offer_service(entry_ptr_t&& entry, ara::core::Vector<option_ptr_t>&& options);
    void remote_find_service(const ip_endpoint_t& src_endpoint, entry_ptr_t&& entry);
    void remote_subscribe_eventgroup(const ip_endpoint_t& src_endpoint,
                                     const ip_endpoint_t& dst_endpoint,
                                     entry_ptr_t&& entry,
                                     ara::core::Vector<option_ptr_t>&& options);
    void remote_suback_eventgroup(entry_ptr_t&& entry, ara::core::Vector<option_ptr_t>&& options);
    void remote_subnack_eventgroup(entry_ptr_t&& entry);
    void remote_unsubscribe_eventgroup(ip_endpoint_t src_endpoint, entry_ptr_t&& entry, ara::core::Vector<option_ptr_t>&& options);
    e_launch_flag is_udp_launched(service_instance_t service_instance, int port, const ara::core::String& addr);

    static delay_t get_offer_response_delay(const ara::core::Vector<std::shared_ptr<tx_subscribe>>& subscriptions);
    static delay_t get_find_response_delay(const tx_offer_list_t& tx_offer_list);

    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    bool check_reboot(const ip_endpoint_t& src_endpoint,
                      const ip_endpoint_t& dst_endpoint,
                      std::shared_ptr<message_sd_impl> msg);
    void on_reboot_detected(const ip_endpoint_t& src_endpoint,
                            const ip_endpoint_t& dst_endpoint,
                            bool has_suback_entry,
                            const offered_service_list_t& offered_list);
    void notify_suback_reboot(const ara::core::Vector<std::shared_ptr<tx_subscribe>>& tx_subscribe_list) const;

    static option_arr_t get_req_options(option_arr_t& options, option_type req_option_type);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static option_arr_t get_rx_options(entry_ptr_t entry, option_arr_t& options);

    void tx_unsubscribe_all(const ara::core::Vector<std::shared_ptr<tx_subscribe>>& tx_subscribe_list);
    void rx_unsubscribe_all(const ara::core::Vector<std::shared_ptr<rx_subscribe>>& rx_subscribe_list,
                            bool is_link_down = false);

    void stop_all_tx_offers();
    void stop_all_tx_find();
    void stop_all_rx_offer();
    void stop_all_tx_subscribe();
    void stop_all_rx_subscribe();

    void start_all_tx_offers();
    void start_all_tx_find();

    void send_offer_response(service_id_t service_id, instance_id_t instance_id, major_version_t major);

    void send_accumulated_sd_msg(const src_dst_endpoint_s& key_endpoint);
    /* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void send_sd_message(const src_dst_endpoint_s& key_endpoint,
                         std::shared_ptr<message_sd_impl> tx_sd_message,
                         const event_endpoint_s& event_endpoints = event_endpoint_s(),
                         const source_endpoint_s& src_endpoint   = source_endpoint_s());
    /* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void wrap_sd_message(const src_dst_endpoint_s& key_endpoint,
                         std::shared_ptr<message_sd_impl> tx_sd_message,
                         const source_endpoint_s& src_endpoint,
                         const event_endpoint_s& event_endpoint);

    void handle_before_send_sd_message(const ara::core::Vector<entry_ptr_t>& entries,
                                       const event_endpoint_s& event_endpoints = event_endpoint_s());

    void handle_sent_sd_message(const ara::core::Vector<entry_ptr_t>& entries,
                                const source_endpoint_s& src_endpoint,
                                bool is_sent,
                                const event_endpoint_s& event_endpoints = event_endpoint_s());
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void handle_sent_accumulated_sd_message(std::shared_ptr<sd_msg_collection_s> sd_msg_collection, bool is_sent);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void notify_lg_sent_subscribe_ack(eventgroup_entry_ptr_t eventgroup_entry,
                                      bool is_sent,
                                      const event_endpoint_s& event_endpoints);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void notify_lg_sent_subscribe(eventgroup_entry_ptr_t eventgroup_entry,
                                  const source_endpoint_s& src_endpoint,
                                  bool is_sent);
    /* RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void start_retry_subscribe_thread(std::shared_ptr<tx_subscribe> subscription,
                                             std::shared_ptr<local_subscriber_s> local_subscriber);

    /**
     * @brief This function initializes the callback flag of a specific instance to false if it doesn't exist.
     * It does nothing if the callback flag exists.
     * @param service_instance the service instace whose flag should be checked and initialized
     */
    inline void try_initialize_callback_flag(service_instance_s service_instance)
    {
        std::unique_lock<std::mutex> lock(m_flag_link_callback_mutex);
        if(m_link_callback_called_map.find(service_instance) == m_link_callback_called_map.end())
        {
            m_link_callback_called_map[service_instance] = false;
        }
        lock.unlock();
    }

    sd_map_handler& m_map_handler;
    config_manager& m_cfg_mgr;
    std::shared_ptr<udp_handler> m_udp_handler;
    std::set<service_instance_t> m_set_link_state{};
    std::mutex m_flag_link_callback_mutex{};
    link_callback_called_map_t m_link_callback_called_map{};
    ara::core::Vector<std::pair<ip_endpoint_t, ara::core::String>> m_multicast_grp_list{};
    lg_find_ttl_expiry_cbk_t m_lg_find_ttl_expiry_cbk{};
    lg_offer_ttl_expiry_cbk_t m_lg_offer_ttl_expiry_cbk{};
    lg_availability_cbk_t m_lg_availability_cbk{};
    lg_client_subscription_cbk_t m_lg_client_subscribe_cbk{};
    lg_server_subscription_cbk_t m_lg_server_subscribe_cbk{};
    lg_request_tcp_state_cbk_t m_lg_request_tcp_state_cbk{};

    tx_find_map_t m_stopped_tx_find{};

    e_link_status m_comm_link_status;
    udp_instance_map_t m_udp_instance{};

    std::mutex m_sd_tx_unsubscribe_all_mutex{};
    std::mutex m_set_link_state_mutex{};
    std::mutex m_send_sd_msg_mutex{};
    std::mutex m_sd_collection_mutex{};
    std::mutex m_udp_instance_mutex{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
