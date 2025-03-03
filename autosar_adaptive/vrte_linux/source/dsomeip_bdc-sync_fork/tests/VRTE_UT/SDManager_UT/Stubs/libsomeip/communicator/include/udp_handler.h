#ifndef SOMEIP_UDP_HANDLER_H
#define SOMEIP_UDP_HANDLER_H

#include "ara/core/map.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "primitive_types.h"
#include "protocol_handler.h"

#include <functional>

namespace ara
{
namespace com
{
namespace someip
{
using udp_msg_cbk_t = std::function<void(const ip_endpoint_t&, const ip_endpoint_t&, ara::core::Vector<uint8_t>, bool)>;
using sd_link_status_cbk_t = std::function<void(const service_instance_t, e_link_state_type)>;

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
                  bool share_port                = false,
                  bool is_sd                     = false);
    void set_msg_handler(const udp_msg_cbk_t& handler);
    bool close_connection(const ara::core::String& addr,
                          int src_port,
                          bool sd_close          = false,
                          service_id_t service   = 0U,
                          instance_id_t instance = 0U,
                          major_version_t major  = 0U);
    void set_link_state_handler(const sd_link_status_cbk_t& handler);
    void stop()
    {
    }

    udp_msg_cbk_t m_cbk;
    sd_link_status_cbk_t m_sd_link_state_handler;
    std::map<ip_endpoint_t, ip_endpoint_t> m_udp_map;

    bool m_is_sent;

    static bool send_message_invoked;
    uint8_t send_message_invoke_count;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
