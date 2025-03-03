#ifndef SOMEIP_UDP_HANDLER_H
#define SOMEIP_UDP_HANDLER_H

#include "enumeration_types.h"
#include "protocol_handler.h"

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <map>
#include <memory>
#include <mutex>
#include <thread>

#include <queue>

namespace ara
{
namespace com
{
namespace someip
{
using udp_msg_cbk_t = std::function<void(const ip_endpoint_t&, const ip_endpoint_t&, ara::core::Vector<uint8_t>, bool)>;
using udp_send_msg_cbk_t   = std::function<void(bool)>;
using delete_instace_cbk_t = std::function<void(bool, int, const ara::core::String&)>;

class udp_handler : public std::enable_shared_from_this<udp_handler>, public protocol_handler
{
public:
    udp_handler();
    ~udp_handler() override;
    bool send_message(ara::core::Vector<uint8_t> tx_message, const ip_endpoint_t& src, const ip_endpoint_t& dst);
    bool init_udp(const ip_endpoint_t& src,
                  const ip_endpoint_t& dst,
                  const service_instance_t service_instance,
                  e_socket_type socket_type,
                  const ip_endpoint_t& multicast = ip_endpoint_t("", 0),
                  bool share_port                = false);
    void set_msg_handler(const udp_msg_cbk_t& handler);
    void notify_someip_handler_cbk_stub(ip_endpoint_t src, ip_endpoint_t dst, ara::core::Vector<uint8_t> rx_message);
    bool close_connection(const ara::core::String& addr,
                          int src_port,
                          bool sd_close          = false,
                          service_id_t service   = 0U,
                          instance_id_t instance = 0U,
                          major_version_t major  = 0U); //
    void set_delete_handler(const delete_instace_cbk_t& handler);
    e_socket_type get_socket_type(const ip_endpoint_t& src);
    void set_send_msg_handler_stub(udp_send_msg_cbk_t send_message_handler);
    void stop();

    void close_cbk_stub_delete_handler(ip_endpoint_t source);

    static udp_msg_cbk_t m_msg_handler;
    static udp_send_msg_cbk_t m_send_msg_handler;
    static delete_instace_cbk_t m_delete_handler;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
