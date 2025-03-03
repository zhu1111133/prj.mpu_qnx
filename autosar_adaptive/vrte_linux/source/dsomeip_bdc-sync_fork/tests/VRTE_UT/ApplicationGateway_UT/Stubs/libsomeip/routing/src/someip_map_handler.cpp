#include "someip_map_handler.h"

namespace ara
{
namespace com
{
namespace someip
{

void someip_map_handler::set_tx_method_route_handler(const tx_request_route_handler_t& handler)
{
    m_tx_request_route_handler = handler;
}

void someip_map_handler::set_rx_method_route_handler(const rx_request_route_handler_t& handler)
{
    m_rx_request_route_handler = handler;
}

tx_subscribe_map_t someip_map_handler::get_tx_subscribe_map()
{
    return m_tx_subscribe_someip_map;
}

void someip_map_handler::clear_tx_subscribe_map()
{
    clear_all_someip_maps();
}

void someip_map_handler::subscribe_handler_stub(subscribe_cbk_t subscribe_handler_cbk)
{
    m_subscribe_handler_cbk = subscribe_handler_cbk;
}

std::shared_ptr<tx_subscribe_info> someip_map_handler::get_tx_subscribe(service_id_t service_id,
                                                                        instance_id_t instance_id,
                                                                        eventgroup_id_t eventgroup_id,
                                                                        major_version_t major)
{
    std::shared_ptr<tx_subscribe_info> info = nullptr;
    tx_subscribe_map_key_s key              = {service_id, instance_id, major, eventgroup_id};

    auto subscribe_itr = m_tx_subscribe_someip_map.find(key);

    if (m_tx_subscribe_someip_map.end() != subscribe_itr)
    {
        info = m_tx_subscribe_someip_map[key];
    }

    return info;
}

void someip_map_handler::add_availability_handler(service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major,
                                                  minor_version_t minor,
                                                  bool any_flag,
                                                  const availability_handler_t& handler)
{
    availability_handler_key_t key        = {service_id, instance_id, major};
    availability_handler_minor_key_t key2 = {minor, any_flag};
    {
        m_availability_handlers[key][key2] = handler;
    }
}

void someip_map_handler::del_availability_handler(service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major,
                                                  minor_version_t minor,
                                                  bool any_flag)
{
    if (!m_availability_handlers.empty())
    {
        availability_handler_key_t key{service_id, instance_id, major};
        auto handler_itr = m_availability_handlers.find(key);
        if (m_availability_handlers.end() != handler_itr)
        {
            auto minor_itr = handler_itr->second.find(availability_handler_minor_key_t{minor, any_flag});
            if (handler_itr->second.end() != minor_itr)
            {
                // delete handler : specific
                m_availability_handlers[key].erase(minor_itr);
            }
        }
    }
}

ara::core::Vector<availability_handler_t> someip_map_handler::get_availability_handler(service_id_t service_id,
                                                                                       instance_id_t instance_id,
                                                                                       major_version_t major,
                                                                                       minor_version_t minor)
{
    ara::core::Vector<availability_handler_t> handler;

    if (!m_availability_handlers.empty())
    {
        for (auto itr = m_availability_handlers.begin(); itr != m_availability_handlers.end(); ++itr)
        {
            if ((itr->first.service == service_id)
                && ((itr->first.instance == instance_id) || (itr->first.instance == ANY_INSTANCE)
                    || (instance_id == ANY_INSTANCE))
                && ((itr->first.major == major) || (itr->first.major == ANY_MAJOR) || (major == ANY_MAJOR)))
            {
                for (auto itr_minor = itr->second.begin(); itr_minor != itr->second.end(); ++itr_minor)
                {
                    if ((itr_minor->first.minor == minor) || (itr_minor->first.minor == ANY_MINOR)
                        || (minor == ANY_MINOR) || (itr_minor->first.any_flag == true))
                    {
                        handler.push_back(itr_minor->second);
                    }
                }
            }
        }
    }
    return handler;
}

void someip_map_handler::add_subscriptionstate_handler(service_id_t service_id,
                                                       instance_id_t instance_id,
                                                       major_version_t major,
                                                       eventgroup_id_t eventgroup_id,
                                                       event_id_t event,
                                                       const sub_state_handler_t& handler)
{
    subscription_handler_key_t key = {service_id, instance_id, major, eventgroup_id, event};
    m_subscription_handlers[key]   = handler;
}

void someip_map_handler::del_subscriptionstate_handler(service_id_t service_id,
                                                       instance_id_t instance_id,
                                                       major_version_t major,
                                                       eventgroup_id_t eventgroup_id,
                                                       event_id_t event)
{
    if (!m_subscription_handlers.empty())
    {
        auto service_itr = m_subscription_handlers.find(
            subscription_handler_key_t{service_id, instance_id, major, eventgroup_id, event});
        if (m_subscription_handlers.end() != service_itr)
        {
            m_subscription_handlers.erase(service_itr);
        }
    }
}

sub_state_handler_t someip_map_handler::get_subscriptionstate_handler(service_id_t service_id,
                                                                      instance_id_t instance_id,
                                                                      major_version_t major,
                                                                      eventgroup_id_t eventgroup_id,
                                                                      event_id_t event)
{
    sub_state_handler_t handler = nullptr;
    {
        if (!m_subscription_handlers.empty())
        {
            auto service_itr = m_subscription_handlers.find(
                subscription_handler_key_t{service_id, instance_id, major, eventgroup_id, event});
            if (m_subscription_handlers.end() != service_itr)
            {
                handler = service_itr->second;
            }
        }
    }
    return handler;
}

void someip_map_handler::add_message_handler(service_id_t service_id,
                                             instance_id_t instance_id,
                                             method_id_t method_id,
                                             major_version_t major,
                                             const message_handler_t& handler)
{
    if (method_id <= 0x7fff)
    {
        method_handler_key_t method_key = {service_id, instance_id, method_id, major};
        m_method_handlers.emplace(method_key, std::make_pair(handler, true));
    }
    else
    {
        event_handler_key_t event_key = {service_id, instance_id, method_id, major};
        m_event_handlers.emplace(event_key, std::make_pair(handler, true));
    }
}

void someip_map_handler::del_message_handler(service_id_t service_id,
                                             instance_id_t instance_id,
                                             method_id_t method_id,
                                             major_version_t major)
{
    if (method_id <= 0x7fff)
    {
        if (!m_method_handlers.empty())
        {
            method_handler_key_t method_key = {service_id, instance_id, method_id, major};
            auto handler_itr                = m_method_handlers.find(method_key);
            if (m_method_handlers.end() != handler_itr)
            {
                m_method_handlers.erase(handler_itr);
            }
        }
    }
    else
    {
        if (!m_event_handlers.empty())
        {
            event_handler_key_t event_key = {service_id, instance_id, method_id, major};
            auto handler_itr              = m_event_handlers.find(event_key);
            if (m_event_handlers.end() != handler_itr)
            {
                m_event_handlers.erase(handler_itr);
            }
        }
    }
}

std::pair<message_handler_t, bool> someip_map_handler::get_message_handler(service_id_t service_id,
                                                                           instance_id_t instance_id,
                                                                           method_id_t method_id,
                                                                           major_version_t major,
                                                                           e_serializer)
{
    std::pair<message_handler_t, bool> handler = std::make_pair(nullptr, false);
    if (method_id <= 0x7fff)
    {
        method_handler_key_t method_key = {service_id, instance_id, method_id, major};

        if (!m_method_handlers.empty())
        {
            for (auto& handler_itr : m_method_handlers)
            {
                if ((handler_itr.first.service == method_key.service)
                    && (handler_itr.first.instance == method_key.instance))
                {
                    if ((handler_itr.first.method == method_key.method) || (handler_itr.first.method == ANY_METHOD))
                    {
                        if ((handler_itr.first.major == method_key.major) || (handler_itr.first.major == ANY_MAJOR))
                        {
                            handler = handler_itr.second;
                            break;
                        }
                    }
                }
            }
        }
    }
    else
    {
        event_handler_key_t event_key = {service_id, instance_id, method_id, major};
        if (!m_event_handlers.empty())
        {
            for (auto& handler_itr : m_event_handlers)
            {
                if ((handler_itr.first.service == event_key.service)
                    && (handler_itr.first.instance == event_key.instance))
                {
                    if ((handler_itr.first.event == event_key.event) || (handler_itr.first.event == ANY_EVENT))
                    {
                        if ((handler_itr.first.major == event_key.major) || (handler_itr.first.major == ANY_MAJOR))
                        {
                            handler = handler_itr.second;
                            break;
                        }
                    }
                }
            }
        }
    }
    return handler;
}

void someip_map_handler::set_available_handler(service_id_t service_id,
                                               instance_id_t instance_id,
                                               method_id_t method_id,
                                               major_version_t major,
                                               e_serializer,
                                               bool is_available)
{
    if (ANY_METHOD >= method_id)
    {
        method_handler_key_t method_key = {service_id, instance_id, method_id, major};
        auto itr                        = m_method_handlers.find(method_key);
        if (itr != m_method_handlers.end())
        {
            itr->second.second = is_available;
        }
    }
    else
    {
        event_handler_key_t event_key = {service_id, instance_id, method_id, major};
        auto itr                      = m_event_handlers.find(event_key);
        if (itr != m_event_handlers.end())
        {
            itr->second.second = is_available;
        }
    }
}

bool someip_map_handler::is_available(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major,
                                      minor_version_t minor)
{
    bool is_available{false};
    auto itr = m_rx_offer_map.find(rx_offer_key_t{service_id, instance_id, major});
    if (m_rx_offer_map.end() != itr)
    {
        is_available = true;
    }
    return is_available;
}

void someip_map_handler::add_rx_offer(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major,
                                      minor_version_t minor)
{
    m_rx_offer_map[rx_offer_key_t{service_id, instance_id, major}] = rx_offer_value_t{minor, true};
}

void someip_map_handler::add_tx_request_route(service_id_t service,
                                              instance_id_t instance,
                                              major_version_t major,
                                              tx_request_route_ptr_t route_info)
{
    tx_route_key_s key = {service, instance, major};
    m_tx_request_route.emplace(key, route_info);
}

void someip_map_handler::add_tx_offer(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major,
                                      minor_version_t minor)
{
    m_tx_offer_map[tx_offer_key_t{service_id, instance_id, major}] = tx_offer_value_t{{minor, true}};
}

void someip_map_handler::del_tx_offer(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major,
                                      minor_version_t minor)
{
    if (!m_tx_offer_map.empty())
    {
        auto itr = m_tx_offer_map.find(tx_offer_key_t{service_id, instance_id, major});
        if (m_tx_offer_map.end() != itr)
        {
            m_tx_offer_map.erase(itr);
        }
    }
}

bool someip_map_handler::get_tx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major)
{
    bool is_available = false;

    if (!m_tx_offer_map.empty())
    {
        auto itr = m_tx_offer_map.find(tx_offer_key_t{service_id, instance_id, major});
        if (m_tx_offer_map.end() != itr)
        {
            is_available = itr->second.begin()->second;
        }
    }
    return is_available;
}

void someip_map_handler::del_rx_offer(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major,
                                      minor_version_t minor)
{
    auto itr = m_rx_offer_map.find(rx_offer_key_t{service_id, instance_id, major});
    if (m_rx_offer_map.end() != itr)
    {
        m_rx_offer_map.erase(itr);
    }
}

rx_offer_map_t someip_map_handler::get_rx_offer(service_id_t service_id,
                                                instance_id_t instance_id,
                                                major_version_t major,
                                                minor_version_t minor)
{
    rx_offer_map_t rx_offer;
    if (!m_rx_offer_map.empty())
    {
        if (ANY_INSTANCE != instance_id && ANY_MAJOR != major && ANY_MINOR != minor)
        {
            auto itr = m_rx_offer_map.find(rx_offer_key_t{service_id, instance_id, major});
            if ((m_rx_offer_map.end() != itr) && (itr->second.minor == minor))
            {
                rx_offer[rx_offer_key_t{service_id, instance_id, major}] = rx_offer_value_t{minor,
                                                                                            itr->second.is_available};
            }
        }
        else
        {
            for (auto itr = m_rx_offer_map.begin(); itr != m_rx_offer_map.end(); ++itr)
            {
                if (compare_service_key(itr, service_id, instance_id, major, minor))
                {
                    rx_offer[rx_offer_key_t{itr->first.service, itr->first.instance, itr->first.major}]
                        = rx_offer_value_t{itr->second.minor, itr->second.is_available};
                }
            }
        }
    }
    return rx_offer;
}

void someip_map_handler::get_available_instances(std::shared_ptr<available_instance_map_t> instances)
{
    for (auto& itr : m_rx_offer_map)
    {
        instances->emplace(std::make_tuple(itr.first.service, itr.first.instance, itr.first.major, itr.second.minor),
                           true);
    }
}

void someip_map_handler::add_rx_subscribe(service_id_t service_id,
                                          instance_id_t instance_id,
                                          eventgroup_id_t eventgroup_id,
                                          major_version_t major,
                                          const event_endpoint_s& endpoints,
                                          bool request_flag)
{
    rx_eventgroup_entry_key_t key = {service_id, instance_id, major, eventgroup_id, endpoints};
    {
        auto itr = m_rx_subscribe_someip_map.find(key);
        if (m_rx_subscribe_someip_map.end() == itr)
        {
            m_rx_subscribe_someip_map[key] = request_flag;
        }
        else
        {
            m_rx_subscribe_someip_map[key] = request_flag;
        }
    }
}

rx_eventgroup_endpoints_t someip_map_handler::get_rx_subscribe_endpoints(service_id_t service_id,
                                                                         instance_id_t instance_id,
                                                                         major_version_t major,
                                                                         eventgroup_id_t eventgroup_id)
{
    rx_eventgroup_endpoints_t endpoint_list;
    for (auto const& rx_subscribe : m_rx_subscribe_someip_map)
    {
        bool is_found = (service_id == rx_subscribe.first.service && instance_id == rx_subscribe.first.instance
                         && major == rx_subscribe.first.major && eventgroup_id == rx_subscribe.first.eventgroup);
        if (is_found)
        {
            endpoint_list.emplace_back(rx_subscribe.first.endpoints);
        }
    }
    return endpoint_list;
}

bool someip_map_handler::get_rx_subscribe(service_id_t service_id,
                                          instance_id_t instance_id,
                                          eventgroup_id_t eventgroup_id)
{
    bool is_found = false;
    for (auto const& rx_subscribe : m_rx_subscribe_someip_map)
    {
        is_found = (service_id == rx_subscribe.first.service && instance_id == rx_subscribe.first.instance
                    && eventgroup_id == rx_subscribe.first.eventgroup);
        if (is_found)
        {
            break;
        }
    }
    return is_found;
}

void someip_map_handler::del_rx_subscribe(service_id_t service_id,
                                          instance_id_t instance_id,
                                          eventgroup_id_t eventgroup_id,
                                          major_version_t major,
                                          const event_endpoint_s& endpoints)
{
    rx_eventgroup_entry_key_t key = {service_id, instance_id, major, eventgroup_id, endpoints};
    {
        auto itr = m_rx_subscribe_someip_map.find(key);

        if (m_rx_subscribe_someip_map.end() != itr)
        {
            m_rx_subscribe_someip_map.erase(itr);
        }
    }
}

void someip_map_handler::del_rx_subscribers(service_id_t, instance_id_t, major_version_t)
{
}

e_subscriber_state someip_map_handler::add_tx_subscribe(service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        eventgroup_id_t eventgroup_id,
                                                        major_version_t major,
                                                        event_id_t event,
                                                        std::shared_ptr<tx_subscribe_info> info)
{
    tx_subscribe_map_key_s key = {service_id, instance_id, major, eventgroup_id};
    auto subscribe_itr         = m_tx_subscribe_someip_map.find(key);
    if (subscribe_itr == m_tx_subscribe_someip_map.end())
    {
        if ((service_id == 0x0073) || (service_id == 0x0063))
        {
            info->rx_event_list[event] = nullptr;
        }
        m_tx_subscribe_someip_map[key] = info;
    }
    else
    {
        if (service_id == 0x0073)
        {
            bool event_exists = false;
            for (auto& get_event : subscribe_itr->second->rx_event_list)
            {
                if (event == get_event.first)
                {
                    event_exists = true;
                    break;
                }
            }

            if (!event_exists)
            {
                m_tx_subscribe_someip_map[key]->rx_event_list[event] = nullptr;
            }
        }
    }
    return e_subscriber_state::SUBSCRIBED;
}

tx_request_route_map_t someip_map_handler::get_tx_request_route_map()
{
    return m_tx_request_route;
}

rx_request_route_map_t someip_map_handler::get_rx_request_route_map()
{
    return m_rx_request_route;
}

tx_offer_map_t someip_map_handler::get_tx_offer_map()
{
    return m_tx_offer_map;
}

rx_offer_map_t someip_map_handler::get_rx_offer_map(service_id_t service_id,
                                                    instance_id_t instance_id,
                                                    major_version_t major,
                                                    minor_version_t minor)
{
    rx_offer_map_t rx_offer;
    if (!m_rx_offer_map.empty())
    {
        if (ANY_INSTANCE != instance_id && ANY_MAJOR != major && ANY_MINOR != minor)
        {
            auto itr = m_rx_offer_map.find(rx_offer_key_t{service_id, instance_id, major});
            if ((m_rx_offer_map.end() != itr) && (itr->second.minor == minor))
            {
                rx_offer[rx_offer_key_t{service_id, instance_id, major}] = rx_offer_value_t{minor,
                                                                                            itr->second.is_available};
            }
        }
        else
        {
            for (auto itr = m_rx_offer_map.begin(); itr != m_rx_offer_map.end(); ++itr)
            {
                if (compare_service_key(itr, service_id, instance_id, major, minor))
                {
                    rx_offer[rx_offer_key_t{itr->first.service, itr->first.instance, itr->first.major}]
                        = rx_offer_value_t{itr->second.minor, itr->second.is_available};
                }
            }
        }
    }
    return rx_offer;
}

tx_route_event_map_t someip_map_handler::get_tx_route_event_map()
{
    return m_tx_route_event_map;
}

rx_subscribe_map_t someip_map_handler::get_rx_subscribe_map()
{
    return m_rx_subscribe_someip_map;
}

void someip_map_handler::set_tx_subscribers_status(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major,
                                                   e_subscriber_state state)
{
    for (auto& get_subscribe : m_tx_subscribe_someip_map)
    {
        if (service_id == get_subscribe.first.service && instance_id == get_subscribe.first.instance
            && major == get_subscribe.first.major)
        {
            get_subscribe.second->state = state;
            if (get_subscribe.second->state != e_subscriber_state::PENDING)
            {
                for (auto& get_event : get_subscribe.second->rx_event_list)
                {
                    auto event_key{get_event.first};
                    get_subscribe.second->rx_event_list[event_key].reset();
                    get_subscribe.second->rx_event_list[event_key] = nullptr;
                }
            }
        }
    }
}

void someip_map_handler::del_tx_request_route(service_id_t service, instance_id_t instance, major_version_t major)
{
    tx_route_key_s key = {service, instance, major};
    auto itr           = m_tx_request_route.find(key);
    if (m_tx_request_route.end() != itr)
    {
        tx_request_route_ptr_t route_info = itr->second;
        m_tx_request_route.erase(itr);
    }
}

eventgroup_event_list_pair_t someip_map_handler::get_tx_eventgroup_event_list_pair(service_id_t service_id,
                                                                                   instance_id_t instance_id,
                                                                                   major_version_t major)
{
    eventgroup_event_list_pair_t eventgroup_event_list_pair;
    for (auto& get_subscribe : m_tx_subscribe_someip_map)
    {
        if (service_id == get_subscribe.first.service && instance_id == get_subscribe.first.instance
            && major == get_subscribe.first.major)
        {
            ara::core::Vector<event_id_t> event_list;

            for (auto& event : get_subscribe.second->rx_event_list)
            {
                event_list.emplace_back(event.first);
            }

            eventgroup_event_pair_t eventgroup_event_list(get_subscribe.first.eventgroup, event_list);
            eventgroup_event_list_pair.emplace(eventgroup_event_list_pair.end(), eventgroup_event_list);
        }
    }
    return eventgroup_event_list_pair;
}

tx_request_route_ptr_t someip_map_handler::get_tx_request_route(service_id_t service,
                                                                instance_id_t instance,
                                                                major_version_t major)
{
    tx_request_route_ptr_t route_info = nullptr;
    tx_route_key_s key                = {service, instance, major};
    auto itr                          = m_tx_request_route.find(key);
    if (m_tx_request_route.end() != itr)
    {
        route_info = itr->second;
    }

    return route_info;
}

int someip_map_handler::del_event_in_tx_subscribe(service_id_t,
                                                  instance_id_t,
                                                  eventgroup_id_t,
                                                  major_version_t,
                                                  event_id_t event)
{
    int event_list_size = -1;
    if (event == 0x8002)
    {
        event_list_size = 0;
    }
    else if (event == 0x8003)
    {
        event_list_size = 1;
    }
    return event_list_size;
}

void someip_map_handler::del_tx_subscribe(service_id_t service,
                                          instance_id_t instance,
                                          eventgroup_id_t eventgroup_id,
                                          major_version_t major)
{
    tx_subscribe_map_key_s key = {service, instance, major, eventgroup_id};
    {
        auto subscribe_itr = m_tx_subscribe_someip_map.find(key);

        if (m_tx_subscribe_someip_map.end() != subscribe_itr)
        {
            m_tx_subscribe_someip_map.erase(subscribe_itr);
        }
    }
}

void someip_map_handler::add_rx_request_route(const ip_endpoint_sock_s& src,
                                              bool is_reliable,
                                              service_id_t service,
                                              major_version_t major,
                                              rx_request_route_ptr_t route_info)
{
    rx_route_key_s key = {src.addr, src.port, is_reliable, service, major};
    m_rx_request_route.emplace(key, route_info);
}

void someip_map_handler::del_rx_request_route(const ip_endpoint_sock_s& src,
                                              bool is_reliable,
                                              service_id_t service,
                                              major_version_t major)
{
    if (!m_rx_request_route.empty())
    {
        rx_route_key_s key = {src.addr, src.port, is_reliable, service, major};
        auto itr           = m_rx_request_route.find(key);
        if (m_rx_request_route.end() != itr)
        {
            m_rx_request_route.erase(itr);
        }
    }
}

rx_request_route_ptr_t someip_map_handler::get_rx_request_route(const ip_endpoint_sock_s& src,
                                                                bool is_reliable,
                                                                service_id_t service,
                                                                major_version_t major)
{
    rx_request_route_ptr_t route_info = nullptr;
    if (!m_rx_request_route.empty())
    {
        rx_route_key_s key = {src.addr, src.port, is_reliable, service, major};
        auto itr           = m_rx_request_route.find(key);
        if (m_rx_request_route.end() != itr)
        {
            route_info = itr->second;
        }
    }
    return route_info;
}

void someip_map_handler::add_tx_route_event(service_id_t service,
                                            instance_id_t instance,
                                            major_version_t major,
                                            event_id_t event_id,
                                            tx_route_event_ptr_t route_info)
{
    tx_event_key_s key = {service, instance, major, event_id};
    m_tx_route_event_map.emplace(key, route_info);
}

tx_route_event_ptr_t someip_map_handler::get_tx_route_event(service_id_t service,
                                                            instance_id_t instance,
                                                            major_version_t major,
                                                            event_id_t event_id)
{
    tx_route_event_ptr_t route_event = nullptr;
    tx_event_key_s key               = {service, instance, major, event_id};
    {
        if (!m_tx_route_event_map.empty())
        {
            auto itr = m_tx_route_event_map.find(key);
            if (m_tx_route_event_map.end() != itr)
            {
                route_event = itr->second;
            }
        }
    }
    return route_event;
}

void someip_map_handler::clear_all_someip_maps()
{
    m_method_handlers.clear();
    m_event_handlers.clear();
    m_subscription_handlers.clear();
    m_availability_handlers.clear();
    m_tx_offer_map.clear();
    m_rx_offer_map.clear();
    m_tx_subscribe_someip_map.clear();
    m_rx_subscribe_someip_map.clear();
    m_tx_request_route.clear();
    m_rx_request_route.clear();
    m_tx_route_event_map.clear();
}

void someip_map_handler::add_initial_event(service_id_t service,
                                           instance_id_t instance,
                                           major_version_t major,
                                           eventgroup_id_t eventgroup,
                                           event_id_t event,
                                           const ip_endpoint_t& src_endpoint,
                                           const ip_endpoint_t& dst_endpoint,
                                           const ara::core::Vector<uint8_t>& msg,
                                           bool is_reliable)
{
    tx_subscribe_map_key_s key = {service, instance, major, eventgroup};
    auto& subscribe_itr        = m_tx_subscribe_someip_map[key];
    auto& event_info           = subscribe_itr->rx_event_list[event];

    // Check if not yet initialized
    if (event_info == nullptr)
    {
        rx_init_event_info_ptr_t init_event_info = std::make_shared<rx_init_event_info_s>();

        init_event_info->msg          = msg;
        init_event_info->dst_endpoint = dst_endpoint;
        init_event_info->is_reliable  = is_reliable;

        event_info                  = init_event_info;
        subscribe_itr->src_endpoint = src_endpoint;
    }
    else
    {
        event_info->msg          = msg;
        event_info->dst_endpoint = dst_endpoint;
        event_info->is_reliable  = is_reliable;
    }
}

} // namespace someip
} // namespace com
} // namespace ara
