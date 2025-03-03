#include "tp_handler.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
udp_send_cbk_t tp_handler::m_tx_msg_handler;
udp_recv_cbk_t tp_handler::m_rx_msg_handler;

extern bool rx_tp_invoked;

tp_handler::tp_handler()
{
}

tp_handler::~tp_handler()
{
}

void tp_handler::stop()
{
}

void tp_handler::set_tp_config(length_t p_udp_max_buffer, bool p_cancel_overlapped, length_t p_tp_wait_time)
{
}

void tp_handler::process_tx_tp_message(const service_instance_t p_service_instance,
                                       const uint32_t p_burst_size,
                                       const length_t p_segment_len,
                                       const length_t p_separation_time,
                                       const ip_endpoint_t& p_src,
                                       const ip_endpoint_t& p_dst,
                                       byte_vector_t p_tx_message) const
{
}

void tp_handler::process_rx_tp_message(const ip_endpoint_t& p_src,
                                       const ip_endpoint_t& p_dst,
                                       byte_vector_t p_rx_message,
                                       instance_id_t instance_id)
{
    rx_tp_invoked = true;
}

void tp_handler::set_recv_callback(const udp_recv_cbk_t& p_callback)
{
    m_rx_msg_handler = p_callback;
}

void tp_handler::set_send_callback(const udp_send_cbk_t& p_callback)
{
    m_tx_msg_handler = p_callback;
}

void tp_handler::process_udp_message_stub(ara::core::Vector<uint8_t> tx_message,
                                          ip_endpoint_t src_endpoint,
                                          ip_endpoint_t dst_endpoint,
                                          e_send_trigger trigger,
                                          service_instance_t instance)
{
    if (m_tx_msg_handler != nullptr)
    {
        m_tx_msg_handler(std::move(tx_message), src_endpoint, dst_endpoint, trigger, instance);
    }
}

void tp_handler::forward_rx_msg_stub(ip_endpoint_t src_endpoint,
                                     ip_endpoint_t dst_endpoint,
                                     ara::core::Vector<uint8_t> received_msg_vec,
                                     bool is_reliable,
                                     instance_id_t instance_id)
{
    if (m_rx_msg_handler != nullptr)
    {
        m_rx_msg_handler(src_endpoint, dst_endpoint, received_msg_vec, is_reliable, instance_id);
    }
}

} // namespace someip
} // namespace com
} // namespace ara
