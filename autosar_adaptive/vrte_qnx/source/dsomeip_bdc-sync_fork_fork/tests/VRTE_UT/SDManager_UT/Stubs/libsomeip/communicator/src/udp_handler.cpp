#include "udp_handler.h"

namespace ara
{
namespace com
{
namespace someip
{
udp_handler::udp_handler() : m_is_sent(true)
{
    send_message_invoke_count = 0;
}

udp_handler::~udp_handler()
{
}

bool udp_handler::send_message(ara::core::Vector<uint8_t> tx_message, const ip_endpoint_t& src, const ip_endpoint_t& dst)
{
    send_message_invoked = true;
    send_message_invoke_count++;
    return m_is_sent;
}

bool udp_handler::init_udp(const ip_endpoint_t& src,
                           const ip_endpoint_t& dst,
                           const service_instance_t service_instance,
                           e_socket_type socket_type,
                           const ip_endpoint_t& multicast,
                           bool share_port,
                           bool is_sd)
{
    bool value = true;

    m_udp_map.emplace(src, dst);

    if (src.second == 0 || dst.second == 818)
    {
        value = false;
    }

    return value;
}

void udp_handler::set_msg_handler(const udp_msg_cbk_t& handler)
{
    m_cbk = handler;
}

bool udp_handler::close_connection(const ara::core::String& addr,
                                   int src_port,
                                   bool sd_close,
                                   service_id_t service,
                                   instance_id_t instance,
                                   major_version_t major)
{
    bool value = true;

    auto src = std::make_pair(addr, src_port);
    auto itr = m_udp_map.find(src);
    if (itr != m_udp_map.end())
    {
        m_udp_map.erase(itr);
    }

    return value;
}

void udp_handler::set_link_state_handler(const sd_link_status_cbk_t& handler)
{
    m_sd_link_state_handler = handler;
}

} // namespace someip
} // namespace com
} // namespace ara
