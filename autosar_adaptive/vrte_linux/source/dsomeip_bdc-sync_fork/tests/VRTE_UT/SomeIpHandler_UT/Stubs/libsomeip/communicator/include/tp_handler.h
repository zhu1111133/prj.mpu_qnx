#ifndef SOMEIP_TP_HANDLER_H
#define SOMEIP_TP_HANDLER_H

#include "ara/core/map.h"
#include "ara/core/vector.h"
#include "defines.h"
#include "primitive_types.h"

#include <algorithm>
#include <chrono>
#include <iterator>
#include <memory>
#include <set>
#include <utility>

namespace ara
{
namespace com
{
namespace someip
{
constexpr uint32_t MAX_SEGMENT_LEN = 1392U; // unit: bytes

using byte_vector_t = ara::core::Vector<uint8_t>;
using udp_recv_cbk_t
    = std::function<void(const ip_endpoint_t&, const ip_endpoint_t&, byte_vector_t, bool, instance_id_t)>;
using udp_send_cbk_t = std::function<
    void(ara::core::Vector<uint8_t>, const ip_endpoint_t&, const ip_endpoint_t&, e_send_trigger, const service_instance_t)>;

class tp_handler : public std::enable_shared_from_this<tp_handler>
{
public:
    tp_handler();
    ~tp_handler();
    void stop();
    void set_tp_config(length_t p_udp_max_buffer, bool p_cancel_overlapped, length_t p_tp_wait_time);
    void process_tx_tp_message(const service_instance_t p_service_instance,
                               const uint32_t p_burst_size,
                               const length_t p_segment_len,
                               const length_t p_separation_time,
                               const ip_endpoint_t& p_src_key,
                               const ip_endpoint_t& p_dst_key,
                               byte_vector_t p_tx_message) const;
    void process_rx_tp_message(const ip_endpoint_t& p_src,
                               const ip_endpoint_t& p_dst,
                               byte_vector_t p_rx_message,
                               instance_id_t instance_id);
    void set_recv_callback(const udp_recv_cbk_t& p_callback);
    void set_send_callback(const udp_send_cbk_t& p_callback);

    // mock methods for testing
    void forward_rx_msg_stub(ip_endpoint_t src_endpoint,
                             ip_endpoint_t dst_endpoint,
                             ara::core::Vector<uint8_t> received_msg_vec,
                             bool is_reliable,
                             instance_id_t instance_id);

    void process_udp_message_stub(ara::core::Vector<uint8_t> tx_message,
                                  ip_endpoint_t src_endpoint,
                                  ip_endpoint_t dst_endpoint,
                                  e_send_trigger trigger,
                                  service_instance_t instance);

    static udp_send_cbk_t m_tx_msg_handler;
    static udp_recv_cbk_t m_rx_msg_handler;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
