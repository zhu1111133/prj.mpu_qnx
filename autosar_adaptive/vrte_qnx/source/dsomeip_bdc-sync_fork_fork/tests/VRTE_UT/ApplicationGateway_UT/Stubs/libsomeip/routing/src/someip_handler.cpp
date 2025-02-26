#include "someip_handler.h"

#include <string.h>

namespace ara
{
namespace com
{
namespace someip
{
msg_cbk_t someip_handler::m_msg_handler;
bool someip_handler::m_multicast_set;
bool someip_handler::m_magic_cookie_sent;
bool someip_handler::m_is_initialized;
bool someip_handler::m_initial_event_sent;

bool someip_handler::m_is_connection_closed;
bool someip_handler::m_is_init_multicast;
bool someip_handler::m_is_init_tcp;
bool someip_handler::m_is_init_udp;

someip_handler::someip_handler()
{
    m_magic_cookie_sent  = false;
    m_is_initialized     = false;
    m_initial_event_sent = false;

    m_is_connection_closed = false;
    m_is_init_multicast    = false;
    m_is_init_tcp          = false;
    m_is_init_udp          = false;
}

someip_handler::~someip_handler()
{
}

void someip_handler::invoke_enqueue_message(std::shared_ptr<message> msg, e_serializer serializer)
{
    if (m_msg_handler != nullptr)
    {
        m_msg_handler(msg, serializer);
    }
}

void someip_handler::set_message_handler(msg_cbk_t handler)
{
    m_msg_handler = handler;
}

bool someip_handler::init_multicast(service_id_t,
                                    instance_id_t,
                                    major_version_t,
                                    const ara::core::String&,
                                    int,
                                    const ara::core::String&,
                                    int)
{
    m_is_init_multicast = true;
    return m_is_init_multicast;
}

bool someip_handler::send_magic_cookie(const ip_endpoint_t&, const ip_endpoint_t&) const
{
    m_magic_cookie_sent = true;
    return true;
}

bool someip_handler::is_multicast_set()
{
    return m_is_init_multicast;
}

bool someip_handler::is_magic_cookie_sent()
{
    return m_magic_cookie_sent;
}

bool someip_handler::has_tcp_client(const ip_endpoint_t& src, const ip_endpoint_t& dst)
{
    bool found{false};

    if ((strcmp(src.first.c_str(), "192.168.1.10") == 0) && (src.second == 6001)
        && (strcmp(dst.first.c_str(), "192.168.1.30") == 0) && (dst.second == 8001))
    {
        found = true;
    }

    return found;
}

bool someip_handler::is_connection_closed()
{
    return m_is_connection_closed;
}

bool someip_handler::is_initialized()
{
    return m_is_initialized;
}

bool someip_handler::is_init_tcp()
{
    return m_is_init_tcp;
}

bool someip_handler::is_init_udp()
{
    return m_is_init_udp;
}

bool someip_handler::is_init_multicast()
{
    return m_is_init_multicast;
}

bool someip_handler::send_initial_event(std::shared_ptr<message>, const event_endpoint_s& endpoints)
{
    bool result = true;

    m_initial_event_sent = true;

    if (((endpoints.tcp.first.empty()) || (0 == endpoints.tcp.second))
        && ((endpoints.udp.first.empty()) || (0 == endpoints.udp.second)))
    {
        result               = false;
        m_initial_event_sent = false;
    }

    return result;
}

bool someip_handler::is_initial_event_sent()
{
    return m_initial_event_sent;
}

} // namespace someip
} // namespace com
} // namespace ara