#include "tcp_handler.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
conn_update_cb_t tcp_handler::m_conn_update_handler;
tcp_instace_cbk_t tcp_handler::m_delete_handler;
vector_msg_cbk_t tcp_handler::m_msg_handler;

extern bool magic_cookie_sent;

tcp_handler::tcp_handler()
{
}

tcp_handler::~tcp_handler()
{
}

bool tcp_handler::init_tcp(const ip_endpoint_t& src,
                           const ip_endpoint_t& dst,
                           const service_instance_t service_instance,
                           e_socket_type socket_type,
                           bool share_port)
{
    if (src.first == "133.133.133.133" && src.second == 42424 && dst.first == "133.133.133.134" && dst.second == 24242)
    {
        m_throw_bad_weak_ptr_in_stop = true;
    }
    bool return_value = true;
    return return_value;
}

bool tcp_handler::send_message(ara::core::Vector<uint8_t>&& tx_message,
                               const ip_endpoint_t& src,
                               const ip_endpoint_t& dst)
{
    bool return_value = true;
    if (src.second == 9999)
    {
        return_value = false;
    }

    return return_value;
}

bool tcp_handler::close_connection(const ara::core::String& addr,
                                   int src_port,
                                   const ip_endpoint_t& dst,
                                   bool sd_close,
                                   service_id_t service,
                                   instance_id_t instance,
                                   major_version_t major)
{
    bool success = true;
    return success;
}

bool tcp_handler::close_listen_socket(const ip_endpoint_t& src, const ip_endpoint_t& dst)
{
    bool success = false;
    return success;
}

bool tcp_handler::send_magic_cookie(const ip_endpoint_t& src, const ip_endpoint_t& dst)
{
    bool success      = false;
    magic_cookie_sent = true;

    if (src.second == 0x1770)
    {
        success = true;
    }

    return success;
}

void tcp_handler::stop_service_instance(const ip_endpoint_t& src, const service_instance_t service_instance)
{
}

void tcp_handler::set_msg_handler(const vector_msg_cbk_t& handler)
{
    m_msg_handler = handler;
}

void tcp_handler::set_delete_handler(const tcp_instace_cbk_t& handler)
{
    m_delete_handler = handler;
}

void tcp_handler::set_connection_update_handler(const conn_update_cb_t& handler)
{
    m_conn_update_handler = handler;
}

void tcp_handler::accept_cbk_stub_connected(ip_endpoint_t server, ip_endpoint_t client)
{
    if (m_conn_update_handler != nullptr)
    {
        m_conn_update_handler(server, client, true);
    }
}

void tcp_handler::accept_cbk_stub_disconnected(ip_endpoint_t server, ip_endpoint_t client)
{
    if (m_conn_update_handler != nullptr)
    {
        m_conn_update_handler(server, client, false);
    }
}

void tcp_handler::close_cbk_stub_delete_handler(ip_endpoint_t source)
{
    if (m_delete_handler != nullptr)
    {
        m_delete_handler(true, source.second, source.first);
    }
}

void tcp_handler::process_rx_msg_stub(ip_endpoint_t server, ip_endpoint_t client, ara::core::Vector<uint8_t> rx_message)
{
    if (m_msg_handler != nullptr)
    {
        m_msg_handler(server, client, std::move(rx_message), true);
    }
}

int tcp_handler::get_client_count(const ip_endpoint_t& src)
{
    int client_count = 6;
    return client_count;
}

bool tcp_handler::close_server(const ip_endpoint_t& src)
{
    bool is_server_closed = true;
    return is_server_closed;
}

void tcp_handler::stop()
{
    if (m_throw_bad_weak_ptr_in_stop)
    {
        throw std::bad_weak_ptr();
    }
}

} // namespace someip
} // namespace com
} // namespace ara
