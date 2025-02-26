#include "accumulation_handler.h"

namespace ara
{
namespace com
{
namespace someip
{
udp_send_cbk_t accumulation_handler::m_tx_msg_handler;
extern bool rx_accum_invoked;

accumulation_handler::accumulation_handler()
{
}
accumulation_handler::~accumulation_handler()
{
}

void accumulation_handler::init()
{
}

void accumulation_handler::stop()
{
}

void accumulation_handler::queue_for_accumulation(const service_instance_t p_svc_key,
                                                  const ip_endpoint_t& p_src,
                                                  const ip_endpoint_t& p_dst,
                                                  byte_vector_t p_message,
                                                  uint16_t p_buffer_size,
                                                  uint8_t p_trigger,
                                                  uint32_t p_timer_value)
{
}

void accumulation_handler::set_send_callback(const udp_send_cbk_t& p_callback)
{
    m_tx_msg_handler = p_callback;
}

void accumulation_handler::process_udp_message_stub(ara::core::Vector<uint8_t> tx_message,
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

std::list<byte_vector_t> accumulation_handler::parse_accumulated_data(byte_vector_t& p_main_vec)
{
    rx_accum_invoked = true;
    std::list<byte_vector_t> accumulated_data;
    return accumulated_data;
}

} // namespace someip
} // namespace com
} // namespace ara
