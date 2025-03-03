#ifndef SOMEIP_SOMEIP_HANDLER_H
#define SOMEIP_SOMEIP_HANDLER_H

#include "enumeration_types.h"
#include "message_impl.h"
#include "primitive_types.h"
#include "someip_map_types.h"

#include <ara/core/map.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <functional>
#include <gmock/gmock.h>
#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
using instance_val_t = ara::core::Map<service_instance_t, bool>;
using instance_map_t = ara::core::Map<so_addr_info, instance_val_t>;
using msg_cbk_t      = std::function<void(std::shared_ptr<message>, e_serializer serializer)>;

class someip_handler : public std::enable_shared_from_this<someip_handler>
{
public:
    someip_handler();
    virtual ~someip_handler();

    void invoke_enqueue_message(std::shared_ptr<message> msg, e_serializer serializer);
    void set_message_handler(msg_cbk_t handler);

    void init()
    {
        m_is_initialized = true;

        m_is_init_multicast = false;
        m_is_init_tcp       = false;
        m_is_init_udp       = false;
    }

    bool stop()
    {
        return false;
    }

    bool send_someip_msg(std::shared_ptr<message>)
    {
        return true;
    }

    bool init_multicast(service_id_t,
                        instance_id_t,
                        major_version_t,
                        const ara::core::String&,
                        int,
                        const ara::core::String&,
                        int);
    bool send_magic_cookie(const ip_endpoint_t&, const ip_endpoint_t&) const;
    bool send_initial_event(std::shared_ptr<message>, const event_endpoint_s&);
    bool is_multicast_set();
    bool is_magic_cookie_sent();
    bool is_initial_event_sent();

    void stop_service_instance(const ip_endpoint_t& src, const service_instance_t service_instance)
    {
        auto key_itr = m_instance.find(so_addr_info{true, src.second, src.first, e_socket_type::UNKNOWN});
        if (key_itr != m_instance.end())
        {
            auto is_active = key_itr->second.find(service_instance);
            if (is_active->second)
            {
                is_active->second = false;
            }
        }
    }

    int get_client_count(const ip_endpoint_t& src) const
    {
        int client_count{0};

        if ((strcmp(src.first.c_str(), "192.168.1.11") == 0) && (src.second == 6000))
        {
            client_count = 1;
        }

        return client_count;
    }

    bool close_server(const ip_endpoint_t& src) const
    {
        bool is_server_closed{false};

        if ((strcmp(src.first.c_str(), "192.168.1.10") == 0) && (src.second == 6001))
        {
            is_server_closed = true;
        }

        return is_server_closed;
    }

    bool init_connection(service_id_t service,
                         instance_id_t instance,
                         major_version_t,
                         tx_request_route_s&,
                         protocol_type transport_protocol)
    {
        bool ret = true;
        if (service == 0x0068)
        {
            ret = false;
        }
        else if ((service == 0x0063) && (instance == 0x0013) && (transport_protocol == protocol_type::TCP))
        {
            static uint8_t retry_counter{0};

            if (retry_counter == 0)
            {
                ret = false;
            }
            else
            {
                ret = true;
            }

            retry_counter++;
        }
        return ret;
    }

    bool close_connection(bool, const ara::core::String&, int, service_id_t, instance_id_t, major_version_t)
    {
        m_is_connection_closed = true;
        return true;
    }

    void update_connection_instance(bool is_reliable, int port, ara::core::String addr)
    {
        auto key_itr = m_instance.find(so_addr_info{is_reliable, port, addr, e_socket_type::UNKNOWN});
        if (key_itr != m_instance.end())
        {
            m_instance.erase(key_itr);
        }
    }

    bool init_tcp(service_instance_t, const ara::core::String&, int, const ara::core::String&, int, bool)
    {
        m_is_init_tcp = true;
        return m_is_init_tcp;
    }

    bool init_udp(service_instance_t, const ara::core::String&, int)
    {
        m_is_init_udp = true;
        return m_is_init_udp;
    }

    void process_initial_event_msg(service_id_t service,
                                   instance_id_t instance,
                                   major_version_t major,
                                   eventgroup_id_t eventgroup,
                                   event_id_t event)
    {
    }

    bool has_tcp_client(const ip_endpoint_t&, const ip_endpoint_t&);
    bool is_initialized();
    bool is_connection_closed();
    bool is_init_multicast();
    bool is_init_tcp();
    bool is_init_udp();
    instance_map_t m_instance;

    static msg_cbk_t m_msg_handler;
    static bool m_is_connection_closed;
    static bool m_is_init_multicast;
    static bool m_is_init_tcp;
    static bool m_is_init_udp;
    static bool m_multicast_set;
    static bool m_magic_cookie_sent;
    static bool m_is_initialized;
    static bool m_initial_event_sent;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
