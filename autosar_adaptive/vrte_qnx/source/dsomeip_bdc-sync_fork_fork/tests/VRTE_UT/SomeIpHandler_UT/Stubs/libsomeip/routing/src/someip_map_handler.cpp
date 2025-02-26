#include "someip_map_handler.h"

namespace ara
{
namespace com
{
namespace someip
{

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

tx_subscribe_map_t someip_map_handler::get_tx_subscribe_map()
{
    tx_subscribe_map_t m_tx_subscribe_someip_map;
    return m_tx_subscribe_someip_map;
}

e_return_code someip_map_handler::get_multicast_instance(service_id_t service_id,
                                                         event_id_t event_id,
                                                         const ip_endpoint_t& multicast,
                                                         instance_id_t& instance,
                                                         major_version_t& major)
{
    e_return_code status = e_return_code::E_OK;
    return status;
}

rx_eventgroup_endpoints_t someip_map_handler::get_rx_subscribe_endpoints(service_id_t service_id,
                                                                         instance_id_t instance_id,
                                                                         major_version_t major,
                                                                         eventgroup_id_t eventgroup_id)
{
    rx_eventgroup_endpoints_t endpoint_list;
    event_endpoint_s endpoint;
    event_endpoint_s endpoint_2;

    endpoint.tcp.second       = 2345;
    endpoint.udp.second       = 1234;
    endpoint.multicast.second = 3456;

    endpoint_2.tcp.second       = 4567;
    endpoint_2.udp.second       = 5678;
    endpoint_2.multicast.second = 0;

    endpoint_list.push_back(endpoint);
    endpoint_list.push_back(endpoint_2);

    return endpoint_list;
}

tx_request_route_map_t someip_map_handler::get_tx_request_route_map()
{
    return m_tx_request_route;
}

tx_request_route_ptr_t someip_map_handler::get_tx_request_route(service_id_t service,
                                                                instance_id_t instance,
                                                                major_version_t major)
{
    tx_request_route_ptr_t route_info = std::make_shared<tx_request_route_s>();

    route_info->minor         = 1;
    route_info->tcp.is_server = false;
    route_info->tcp.src.addr  = "192.168.0.1";
    route_info->tcp.src.port  = 1234;
    route_info->tcp.dst.addr  = "192.168.0.2";
    route_info->tcp.dst.port  = 2345;
    route_info->udp.is_server = false;
    route_info->udp.src.addr  = "192.168.0.1";
    route_info->udp.src.port  = 1234;
    route_info->udp.dst.addr  = "192.168.0.2";
    route_info->udp.dst.port  = 2345;

    if (major == 0x07)
    {
        route_info->tcp.src.port = 9999;
        route_info->tcp.dst.port = 9990;
        route_info->udp.src.port = 9999;
        route_info->udp.dst.port = 9990;
    }

    if (major == 0x09)
    {
        route_info->tcp.src.port = 0;
        route_info->tcp.dst.port = 0;
        route_info->udp.src.port = 0;
        route_info->udp.dst.port = 0;
    }

    method_info_ptr_t method_info_1 = std::make_shared<method_info_s>();
    method_info_ptr_t method_info_2 = std::make_shared<method_info_s>();

    method_info_1->is_reliable = true;
    method_info_1->client_id   = 1;

    method_info_2->is_reliable = false;
    method_info_2->client_id   = 2;

    std::pair<method_id_t, method_info_ptr_t> method;

    method = std::make_pair(1, method_info_1);
    route_info->methods.insert(method);

    method = std::make_pair(2, method_info_2);
    route_info->methods.insert(method);

    if (service == 0x0009)
    {
        return nullptr;
    }
    else
    {
        return route_info;
    }
}

rx_request_route_ptr_t someip_map_handler::get_rx_request_route(const ip_endpoint_sock_s& src,
                                                                bool is_reliable,
                                                                service_id_t service,
                                                                major_version_t major)
{
    rx_request_route_ptr_t route_info = nullptr;

    if (service == 0x63)
    {
        route_info           = std::make_shared<rx_request_route_s>();
        route_info->instance = 0x13;

        if (major == 0x01)
        {
            route_info->methods.emplace_back(0x0001);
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
}

tx_route_event_ptr_t someip_map_handler::get_tx_route_event(service_id_t service,
                                                            instance_id_t instance,
                                                            major_version_t major,
                                                            event_id_t event_id)
{
    tx_route_event_ptr_t route_event = std::make_shared<tx_route_event_s>();

    if (event_id == 0x8003 || event_id == 0x8004)
    {
        route_event == nullptr;
    }

    return route_event;
}

void someip_map_handler::add_rx_request(rx_request_key_s request_key, rx_request_info_ptr_t request_info)
{
}

void someip_map_handler::del_rx_request(rx_request_key_s request_key)
{
}

rx_request_info_ptr_t someip_map_handler::get_rx_request(rx_request_key_s request_key)
{
    rx_request_info_ptr_t request_info = std::make_shared<rx_request_info_s>();

    if (request_key.request_id == 0x00020003)
    {
        request_info->is_reliable = true;
    }
    else
    {
        request_info->is_reliable = false;
    }
    request_info->src.addr   = "192.168.0.1";
    request_info->src.port   = 1234;
    request_info->dst.addr   = "192.168.0.2";
    request_info->dst.port   = 2345;
    request_info->interface  = 0x06;

    if (request_key.request_id == 0x00030004)
    {
        request_info->src.port = 0;
        request_info->dst.port = 0;
    }

    if (request_key.request_id == 0x00090009)
    {
        return nullptr;
    }
    else
    {
        return request_info;
    }
}

void someip_map_handler::add_tx_request(request_id_t request_id, tx_request_info_ptr_t request_info)
{
}

void someip_map_handler::del_tx_request(request_id_t request_id)
{
    m_tx_request.erase(request_id);
}

tx_request_info_ptr_t someip_map_handler::get_tx_request(request_id_t request_id)
{
    tx_request_info_ptr_t request_info = std::make_shared<tx_request_info_s>();
    if (request_id == 0x00000012)
    {
        return nullptr;
    }
    if (request_id == 0x00000013)
    {
        static std::shared_ptr<timer_thread_impl> timer_thread = std::make_shared<timer_thread_impl>(thread_state::E_IN_USE);
        request_info->timer_thread = std::weak_ptr<timer_thread_impl>(timer_thread);
        return request_info;
    }
    client_id_t client_id{static_cast<client_id_t>((request_id >> 16) & 0xFF)};
    if (client_id == 0xaa)
    {
        static std::shared_ptr<timer_thread_impl> timer_thread = std::make_shared<timer_thread_impl>(
            thread_state::E_IN_USE);
        session_id_t session_id{static_cast<session_id_t>(request_id & 0xFF)};

        request_info->message_id = 0x630001;
        request_info->interface  = 0x01;
        request_info->dst.addr   = "192.168.1.10";
        request_info->dst.port   = 5000;
        request_info->src.addr   = "192.168.1.20";
        request_info->src.port   = 8000;

        if (session_id == 0x02)
        {
            request_info->timer_thread = timer_thread;
        }
    }
    else if (client_id == 0xAB)
    {
        request_info->message_id = 0x00630001;
        request_info->interface  = 0x01;
        request_info->dst.addr   = "192.168.1.10";
        request_info->dst.port   = 6000;
        request_info->src.addr   = "192.168.1.20";
        request_info->src.port   = 5000;
    }
    else
    {
        request_info->instance_id = 0x13;
        if (request_id == 0xFF)
        {
            request_info = nullptr;
        }
    }

    if (request_id == 0x99)
    {
        request_info = nullptr;
    }

    return request_info;
}

tx_request_map_t someip_map_handler::get_tx_request_map() const
{
    return m_tx_request;
}

void someip_map_handler::add_tx_session(session_id_t session)
{
}

void someip_map_handler::del_tx_session(session_id_t session)
{
}

e_session_flag someip_map_handler::get_tx_session(session_id_t session)
{
    e_session_flag found = e_session_flag::E_NOT_FOUND;
    return found;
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

std::shared_ptr<tx_subscribe_info> someip_map_handler::get_event_info(service_id_t service_id,
                                                                      instance_id_t instance_id,
                                                                      major_version_t major,
                                                                      const ip_endpoint_t& dst,
                                                                      event_id_t event)
{
    std::shared_ptr<tx_subscribe_info> event_info{nullptr};

    for (auto const& tx_subscribe : m_tx_subscribe_someip_map)
    {
        ip_endpoint_t tx_subscribe_multicast_endpoint = tx_subscribe.second->endpoints.multicast;
        ip_endpoint_t tx_subscribe_tcp_endpoint       = tx_subscribe.second->endpoints.tcp;
        ip_endpoint_t tx_subscribe_udp_endpoint       = tx_subscribe.second->endpoints.udp;
        if ((service_id == tx_subscribe.first.service) && (instance_id == tx_subscribe.first.instance)
            && ((dst == tx_subscribe_multicast_endpoint) || (dst == tx_subscribe_tcp_endpoint)
                || (dst == tx_subscribe_udp_endpoint)))
        {
            for (auto& get_event : tx_subscribe.second->rx_event_list)
            {
                if (event == get_event.first)
                {
                    event_info = tx_subscribe.second;
                    break;
                }
            }
        }
    }

    return event_info;
}

void someip_map_handler::clear_all_someip_maps()
{
}

} // namespace someip
} // namespace com
} // namespace ara
