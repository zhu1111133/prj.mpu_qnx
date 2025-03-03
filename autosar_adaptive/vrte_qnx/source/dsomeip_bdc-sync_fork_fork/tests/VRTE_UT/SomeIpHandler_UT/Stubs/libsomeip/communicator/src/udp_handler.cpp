#include "udp_handler.h"

namespace ara
{
namespace com
{
namespace someip
{
udp_msg_cbk_t udp_handler::m_msg_handler;
udp_send_msg_cbk_t udp_handler::m_send_msg_handler;
delete_instace_cbk_t udp_handler::m_delete_handler;

udp_handler::udp_handler()
{
}

udp_handler::~udp_handler()
{
}

bool udp_handler::init_udp(const ip_endpoint_t& src,
                           const ip_endpoint_t& dst,
                           const service_instance_t service_instance,
                           e_socket_type socket_type,
                           const ip_endpoint_t& multicast,
                           bool share_port)
{
    bool return_value = true;
    return return_value;
}

e_socket_type udp_handler::get_socket_type(const ip_endpoint_t& src)
{
    e_socket_type ret = e_socket_type::UNKNOWN;
    return ret;
}

bool udp_handler::send_message(ara::core::Vector<uint8_t> tx_message, const ip_endpoint_t& src, const ip_endpoint_t& dst)
{
    bool return_value = true;

    if (m_send_msg_handler != nullptr)
    {
        m_send_msg_handler(true);
    }

    return return_value;
}

bool udp_handler::close_connection(const ara::core::String& addr,
                                   int src_port,
                                   bool sd_close,
                                   service_id_t service,
                                   instance_id_t instance,
                                   major_version_t major)
{
    bool success = true;
    return success;
}

void udp_handler::set_msg_handler(const udp_msg_cbk_t& handler)
{
    m_msg_handler = handler;
}

void udp_handler::set_delete_handler(const delete_instace_cbk_t& handler)
{
    m_delete_handler = handler;
}

void udp_handler::notify_someip_handler_cbk_stub(ip_endpoint_t src,
                                                 ip_endpoint_t dst,
                                                 ara::core::Vector<uint8_t> rx_message)
{
    if (m_msg_handler != nullptr)
    {
        m_msg_handler(src, dst, std::move(rx_message), false);
    }
}

void udp_handler::close_cbk_stub_delete_handler(ip_endpoint_t source)
{
    if (m_delete_handler != nullptr)
    {
        m_delete_handler(false, source.second, source.first);
    }
}

void udp_handler::set_send_msg_handler_stub(udp_send_msg_cbk_t send_msg_handler_cbk)
{
    m_send_msg_handler = send_msg_handler_cbk;
}

void udp_handler::stop()
{
}

} // namespace someip
} // namespace com
} // namespace ara
