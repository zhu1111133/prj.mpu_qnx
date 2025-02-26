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

#ifndef SOMEIP_MAP_HANDLER_H
#define SOMEIP_MAP_HANDLER_H

#include "enumeration_types.h"
#include "handler_types.h"
#include "primitive_types.h"
#include "someip_constants.h"
#include "someip_map_types.h"
#include "someip_types.h"

#include <algorithm>
#include <ara/core/map.h>
#include <mutex>

namespace ara
{
namespace com
{
namespace someip
{
enum class e_map_entry_state
{
    E_ADDED,
    E_DELETED
};

/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
using tx_request_route_handler_t = std::function<void(tx_route_key_s, tx_request_route_ptr_t, e_map_entry_state)>;
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
using rx_request_route_handler_t = std::function<void(const rx_route_key_s&, rx_request_route_ptr_t, e_map_entry_state)>;

using eventgroup_event_pair_t      = std::pair<eventgroup_id_t, ara::core::Vector<event_id_t>>;
using eventgroup_event_list_pair_t = ara::core::Vector<eventgroup_event_pair_t>;

class someip_map_handler
{
public:
    void add_availability_handler(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major,
                                  minor_version_t minor,
                                  bool any_flag,
                                  const availability_handler_t& handler);
    void del_availability_handler(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major,
                                  minor_version_t minor,
                                  bool any_flag);
    ara::core::Vector<availability_handler_t> get_availability_handler(service_id_t service_id,
                                                                       instance_id_t instance_id,
                                                                       major_version_t major,
                                                                       minor_version_t minor);
    void add_subscriptionstate_handler(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       event_id_t event,
                                       const sub_state_handler_t& handler);
    void del_subscriptionstate_handler(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       event_id_t event);
    sub_state_handler_t get_subscriptionstate_handler(service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      major_version_t major,
                                                      eventgroup_id_t eventgroup_id,
                                                      event_id_t event);

    void add_message_handler(service_id_t service_id,
                             instance_id_t instance_id,
                             method_id_t method_id,
                             major_version_t major,
                             const message_handler_t& handler);
    void del_message_handler(service_id_t service_id,
                             instance_id_t instance_id,
                             method_id_t method_id,
                             major_version_t major);
    std::pair<message_handler_t, bool> get_message_handler(service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           method_id_t method_id,
                                                           major_version_t major,
                                                           e_serializer serializer);
    void set_available_handler(service_id_t service_id,
                               instance_id_t instance_id,
                               method_id_t method_id,
                               major_version_t major,
                               e_serializer serializer,
                               bool is_available);

    void add_tx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);
    void del_tx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);
    bool get_tx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major);

    void add_rx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);
    void del_rx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);
    rx_offer_map_t get_rx_offer_map(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major,
                                    minor_version_t minor);

    bool is_available(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void get_available_instances(std::shared_ptr<available_instance_map_t> instances);

    void add_rx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          eventgroup_id_t eventgroup_id,
                          major_version_t major,
                          const event_endpoint_s& endpoints,
                          bool request_flag);
    rx_eventgroup_endpoints_t get_rx_subscribe_endpoints(service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major,
                                                         eventgroup_id_t eventgroup_id);
    void del_rx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          eventgroup_id_t eventgroup_id,
                          major_version_t major,
                          const event_endpoint_s& endpoints);
    void del_rx_subscribers(service_id_t service_id, instance_id_t instance_id, major_version_t major);

    /* RULECHECKER_comment(6, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    e_subscriber_state add_tx_subscribe(service_id_t service_id,
                                        instance_id_t instance_id,
                                        eventgroup_id_t eventgroup_id,
                                        major_version_t major,
                                        event_id_t event,
                                        std::shared_ptr<tx_subscribe_info> info);
    std::shared_ptr<tx_subscribe_info> get_tx_subscribe(service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        eventgroup_id_t eventgroup_id,
                                                        major_version_t major);
    eventgroup_event_list_pair_t get_tx_eventgroup_event_list_pair(service_id_t service_id,
                                                                   instance_id_t instance_id,
                                                                   major_version_t major);
    tx_subscribe_map_t get_tx_subscribe_map();

    e_return_code get_multicast_instance(service_id_t service_id,
                                         event_id_t event_id,
                                         const ip_endpoint_t& multicast,
                                         instance_id_t& instance,
                                         major_version_t& major);
    int del_event_in_tx_subscribe(service_id_t service_id,
                                  instance_id_t instance_id,
                                  eventgroup_id_t eventgroup_id,
                                  major_version_t major,
                                  event_id_t event);
    void del_tx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          eventgroup_id_t eventgroup_id,
                          major_version_t major);
    void set_tx_subscribers_status(service_id_t service_id,
                                   instance_id_t instance_id,
                                   major_version_t major,
                                   e_subscriber_state state);
    bool has_subscribers(service_id_t service_id, instance_id_t instance_id, major_version_t major);
    void clear_tx_subscribe_map();

    /* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_tx_request_route(service_id_t service,
                              instance_id_t instance,
                              major_version_t major,
                              tx_request_route_ptr_t route_info);
    void del_tx_request_route(service_id_t service, instance_id_t instance, major_version_t major);
    tx_request_route_map_t get_tx_request_route_map();
    tx_request_route_ptr_t get_tx_request_route(service_id_t service, instance_id_t instance, major_version_t major);

    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_rx_request_route(const ip_endpoint_sock_s& src,
                              bool is_reliable,
                              service_id_t service,
                              major_version_t major,
                              rx_request_route_ptr_t route_info);
    void del_rx_request_route(const ip_endpoint_sock_s& src,
                              bool is_reliable,
                              service_id_t service,
                              major_version_t major);
    rx_request_route_ptr_t get_rx_request_route(const ip_endpoint_sock_s& src,
                                                bool is_reliable,
                                                service_id_t service,
                                                major_version_t major);

    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_tx_route_event(service_id_t service,
                            instance_id_t instance,
                            major_version_t major,
                            event_id_t event_id,
                            tx_route_event_ptr_t route_info);

    tx_route_event_ptr_t get_tx_route_event(service_id_t service,
                                            instance_id_t instance,
                                            major_version_t major,
                                            event_id_t event_id);

    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_rx_request(request_id_t request_id, rx_request_info_ptr_t request_info);
    void del_rx_request(request_id_t request_id);
    rx_request_info_ptr_t get_rx_request(request_id_t request_id);

    // APIs for map with sent requests
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_tx_request(request_id_t request_id, tx_request_info_ptr_t request_info);
    void del_tx_request(request_id_t request_id = 0U);
    tx_request_info_ptr_t get_tx_request(request_id_t request_id);
    tx_request_map_t get_tx_request_map() const;

    void set_tx_method_route_handler(const tx_request_route_handler_t& handler);
    void set_rx_method_route_handler(const rx_request_route_handler_t& handler);

    void add_tx_session(session_id_t session);
    void del_tx_session(session_id_t session = 0U);
    e_session_flag get_tx_session(session_id_t session);

    void add_initial_event(service_id_t service,
                           instance_id_t instance,
                           major_version_t major,
                           eventgroup_id_t eventgroup,
                           event_id_t event,
                           const ip_endpoint_t& src_endpoint,
                           const ip_endpoint_t& dst_endpoint,
                           const ara::core::Vector<uint8_t>& msg,
                           bool is_reliable);

    std::shared_ptr<tx_subscribe_info> get_event_info(service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      major_version_t major,
                                                      const ip_endpoint_t& dst,
                                                      event_id_t event);

    void clear_all_someip_maps();

private:
    void add_method_handler(method_handler_key_t method_key, const message_handler_t& handler);
    void del_method_handler(method_handler_key_t method_key);
    std::pair<message_handler_t, bool> get_method_handler(method_handler_key_t method_key);
    void set_available_method_handler(method_handler_key_t method_key, bool is_available);

    void add_event_handler(event_handler_key_t event_key, const message_handler_t& handler);
    void del_event_handler(event_handler_key_t event_key);
    std::pair<message_handler_t, bool> get_event_handler(event_handler_key_t event_key, e_serializer serializer);
    void set_available_event_handler(event_handler_key_t event_key, e_serializer serializer, bool is_available);
    std::pair<method_handler_key_t, bool> has_any_method_handler(method_handler_key_t method_key);
    std::pair<event_handler_key_t, bool> has_any_event_handler(event_handler_key_t event_key, e_serializer serializer);

    template<typename service_map_key_t>
    static bool compare_service_key(service_map_key_t key,
                                    service_id_t service,
                                    instance_id_t instance,
                                    major_version_t major,
                                    minor_version_t minor);
    static bool compare_eventgroup_key(eventgroup_key_t key,
                                       service_id_t service,
                                       instance_id_t instance,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup);

    availability_handler_map_t m_availability_handlers{};
    subscription_handler_map_t m_subscription_handlers{};
    method_handler_map_t m_method_handlers{};
    event_handler_map_t m_event_handlers{};
    ara::core::Vector<method_handler_key_t> m_any_method_unavailable_list{};
    ara::core::Vector<event_handler_key_t> m_any_event_unavailable_list{};

    tx_request_route_map_t m_tx_request_route{};
    rx_request_route_map_t m_rx_request_route{};
    tx_session_t m_tx_session{};

    tx_request_map_t m_tx_request{};
    rx_request_map_t m_rx_request{};

    tx_request_route_handler_t m_tx_request_route_handler{};
    rx_request_route_handler_t m_rx_request_route_handler{};

    tx_offer_map_t m_tx_offer_map{};
    rx_offer_map_t m_rx_offer_map{};
    tx_subscribe_map_t m_tx_subscribe_someip_map{};
    rx_subscribe_map_t m_rx_subscribe_someip_map{};
    tx_route_event_map_t m_tx_route_event_map{};

    std::mutex m_availability_mutex{};
    std::mutex m_subscription_mutex{};
    std::mutex m_method_mutex{};
    std::mutex m_event_mutex{};

    std::mutex m_tx_request_route_mutex{};
    std::mutex m_rx_request_route_mutex{};
    std::mutex m_tx_request_mutex{};
    std::mutex m_rx_request_mutex{};
    std::mutex m_tx_route_event_mutex{};
    std::mutex m_tx_session_mutex{};

    std::mutex m_tx_offer_map_mutex{};
    std::mutex m_rx_offer_map_mutex{};
    std::mutex m_tx_subscribe_someip_map_mutex{};
    std::mutex m_rx_subscribe_someip_map_mutex{};
};

extern someip_map_handler m_someip_map_handler;

} // namespace someip
} // namespace com
} // namespace ara

#endif
