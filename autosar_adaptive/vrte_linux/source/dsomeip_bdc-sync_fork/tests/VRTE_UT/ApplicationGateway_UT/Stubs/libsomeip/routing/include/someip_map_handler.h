#ifndef SOMEIP_MAP_HANDLER_H
#define SOMEIP_MAP_HANDLER_H

#include "handler_types.h"
#include "primitive_types.h"
#include "someip_constants.h"
#include "someip_map_types.h"
#include "someip_types.h"

#include <algorithm>
#include <ara/core/map.h>
#include <gmock/gmock.h>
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

using tx_request_route_handler_t = std::function<void(tx_route_key_s, tx_request_route_ptr_t, e_map_entry_state)>;
using rx_request_route_handler_t = std::function<void(const rx_route_key_s&, rx_request_route_ptr_t, e_map_entry_state)>;
using subscribe_cbk_t = std::function<void(bool)>;

using eventgroup_event_pair_t      = std::pair<eventgroup_id_t, ara::core::Vector<event_id_t>>;
using eventgroup_event_list_pair_t = ara::core::Vector<eventgroup_event_pair_t>;

class someip_map_handler
{
public:
    void set_tx_method_route_handler(const tx_request_route_handler_t& handler);

    void set_rx_method_route_handler(const rx_request_route_handler_t& handler);

    tx_subscribe_map_t get_tx_subscribe_map();

    void clear_tx_subscribe_map();

    void subscribe_handler_stub(subscribe_cbk_t subscribe_handler_cbk);

    std::shared_ptr<tx_subscribe_info> get_tx_subscribe(service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        eventgroup_id_t eventgroup_id,
                                                        major_version_t major);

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
                                                           e_serializer);

    void set_available_handler(service_id_t service_id,
                               instance_id_t instance_id,
                               method_id_t method_id,
                               major_version_t major,
                               e_serializer,
                               bool is_available);

    bool is_available(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);

    void add_rx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);

    void add_tx_request_route(service_id_t service,
                              instance_id_t instance,
                              major_version_t major,
                              tx_request_route_ptr_t route_info);

    void add_tx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);

    void del_tx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);

    bool get_tx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major);

    void del_rx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);

    rx_offer_map_t get_rx_offer(service_id_t service_id,
                                instance_id_t instance_id,
                                major_version_t major,
                                minor_version_t minor);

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

    bool get_rx_subscribe(service_id_t service_id, instance_id_t instance_id, eventgroup_id_t eventgroup_id);

    void del_rx_subscribe(service_id_t service_id,
                          instance_id_t instance_id,
                          eventgroup_id_t eventgroup_id,
                          major_version_t major,
                          const event_endpoint_s& endpoints);

    void del_rx_subscribers(service_id_t, instance_id_t, major_version_t);

    e_subscriber_state add_tx_subscribe(service_id_t service_id,
                                        instance_id_t instance_id,
                                        eventgroup_id_t eventgroup_id,
                                        major_version_t major,
                                        event_id_t event,
                                        std::shared_ptr<tx_subscribe_info> info);

    tx_request_route_map_t get_tx_request_route_map();

    rx_request_route_map_t get_rx_request_route_map();

    tx_offer_map_t get_tx_offer_map();

    rx_offer_map_t get_rx_offer_map(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major,
                                    minor_version_t minor);

    tx_route_event_map_t get_tx_route_event_map();

    rx_subscribe_map_t get_rx_subscribe_map();

    void set_tx_subscribers_status(service_id_t service_id,
                                   instance_id_t instance_id,
                                   major_version_t major,
                                   e_subscriber_state state);

    void del_tx_request_route(service_id_t service, instance_id_t instance, major_version_t major);

    eventgroup_event_list_pair_t get_tx_eventgroup_event_list_pair(service_id_t service_id,
                                                                   instance_id_t instance_id,
                                                                   major_version_t major);

    tx_request_route_ptr_t get_tx_request_route(service_id_t service, instance_id_t instance, major_version_t major);

    MOCK_METHOD4(is_event_subscribed, bool(service_id_t, instance_id_t, ip_endpoint_t, event_id_t));
    MOCK_METHOD5(get_multicast_instance,
                 e_return_code(service_id_t, event_id_t, ip_endpoint_t, instance_id_t&, major_version_t&));

    int del_event_in_tx_subscribe(service_id_t, instance_id_t, eventgroup_id_t, major_version_t, event_id_t event);

    void del_tx_subscribe(service_id_t service,
                          instance_id_t instance,
                          eventgroup_id_t eventgroup_id,
                          major_version_t major);

    MOCK_METHOD3(has_subscribers, bool(service_id_t, instance_id_t, major_version_t));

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

    void add_tx_route_event(service_id_t service,
                            instance_id_t instance,
                            major_version_t major,
                            event_id_t event_id,
                            tx_route_event_ptr_t route_info);

    tx_route_event_ptr_t get_tx_route_event(service_id_t service,
                                            instance_id_t instance,
                                            major_version_t major,
                                            event_id_t event_id);

    MOCK_METHOD2(add_rx_request, void(request_id_t, rx_request_info_ptr_t));
    MOCK_METHOD1(del_rx_request, void(request_id_t));
    MOCK_METHOD1(get_rx_request, rx_request_info_ptr_t(request_id_t));

    // APIs for map with sent requests
    MOCK_METHOD2(add_tx_request, void(request_id_t, tx_request_info_ptr_t));
    MOCK_METHOD1(del_tx_request, void(request_id_t));
    MOCK_METHOD1(get_tx_request, tx_request_info_ptr_t(request_id_t));
    MOCK_METHOD0(get_tx_request_map, tx_request_map_t());

    MOCK_METHOD1(add_tx_session, void(session_id_t));
    MOCK_METHOD1(del_tx_session, void(session_id_t));
    MOCK_METHOD1(get_tx_session, e_session_flag(session_id_t));

    void clear_all_someip_maps();
    void add_initial_event(service_id_t service,
                           instance_id_t instance,
                           major_version_t major,
                           eventgroup_id_t eventgroup,
                           event_id_t event,
                           const ip_endpoint_t& src_endpoint,
                           const ip_endpoint_t& dst_endpoint,
                           const ara::core::Vector<uint8_t>& msg,
                           bool is_reliable);

    method_handler_map_t m_method_handlers;
    event_handler_map_t m_event_handlers;
    tx_request_route_handler_t m_tx_request_route_handler;
    rx_request_route_handler_t m_rx_request_route_handler;
    subscription_handler_map_t m_subscription_handlers;
    availability_handler_map_t m_availability_handlers;
    subscribe_cbk_t m_subscribe_handler_cbk;

    tx_offer_map_t m_tx_offer_map;
    rx_offer_map_t m_rx_offer_map;
    tx_request_route_map_t m_tx_request_route;
    rx_request_route_map_t m_rx_request_route;
    tx_route_event_map_t m_tx_route_event_map;
    rx_subscribe_map_t m_rx_subscribe_someip_map;
    tx_subscribe_map_t m_tx_subscribe_someip_map;

    template<typename service_map_key_t>
    static bool compare_service_key(service_map_key_t key,
                                    service_id_t service,
                                    instance_id_t instance,
                                    major_version_t major,
                                    minor_version_t minor)
    {
        bool result = (key->first.service == service)
                      && ((ANY_INSTANCE == instance) || (key->first.instance == instance))
                      && ((ANY_MAJOR == major) || (key->first.major == major))
                      && ((ANY_MINOR == minor) || (key->second.minor == minor));

        return result;
    }
};

extern someip_map_handler m_someip_map_handler;

} // namespace someip
} // namespace com
} // namespace ara

#endif
