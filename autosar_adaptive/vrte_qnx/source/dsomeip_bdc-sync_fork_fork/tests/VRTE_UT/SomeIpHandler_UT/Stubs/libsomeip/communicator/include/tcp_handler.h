#ifndef SOMEIP_TCP_HANDLER_H
#define SOMEIP_TCP_HANDLER_H

#include "defines.h"
#include "enumeration_types.h"
#include "protocol_handler.h"

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <map>
#include <memory>
#include <mutex>

#include <queue>

namespace ara
{
namespace com
{
namespace someip
{
struct tcp_rx_queue_entry_s
{
    ip_endpoint_t src;
    ip_endpoint_t dst;
    ara::core::Vector<uint8_t> data;
};

using vector_msg_cbk_t
    = std::function<void(const ip_endpoint_t&, const ip_endpoint_t&, ara::core::Vector<uint8_t>, bool)>;
using tcp_instace_cbk_t = std::function<void(bool, int, const ara::core::String&)>;
using conn_update_cb_t  = std::function<void(const ip_endpoint_t&, const ip_endpoint_t&, bool)>;

class tcp_handler : public std::enable_shared_from_this<tcp_handler>, public protocol_handler
{
public:
    tcp_handler();
    ~tcp_handler() override;
    bool send_message(ara::core::Vector<uint8_t>&& tx_message, const ip_endpoint_t& src, const ip_endpoint_t& dst);
    bool send_magic_cookie(const ip_endpoint_t& src, const ip_endpoint_t& dst);
    bool close_listen_socket(const ip_endpoint_t& src, const ip_endpoint_t& dst);
    bool close_connection(const ara::core::String& addr,
                          int src_port,
                          const ip_endpoint_t& dst = ip_endpoint_t("", 0),
                          bool sd_close            = false,
                          service_id_t service     = 0U,
                          instance_id_t instance   = 0U,
                          major_version_t major    = 0U);
    bool init_tcp(const ip_endpoint_t& src,
                  const ip_endpoint_t& dst,
                  const service_instance_t service_instance,
                  e_socket_type socket_type,
                  bool share_port = false);
    void set_msg_handler(const vector_msg_cbk_t& handler);
    void set_delete_handler(const tcp_instace_cbk_t& handler);
    void set_connection_update_handler(const conn_update_cb_t& handler);
    void stop_service_instance(const ip_endpoint_t& src, const service_instance_t service_instance);
    int get_client_count(const ip_endpoint_t& src);
    bool close_server(const ip_endpoint_t& src);
    void stop();

    // mock methods for testing
    void accept_cbk_stub_connected(ip_endpoint_t server, ip_endpoint_t client);
    void accept_cbk_stub_disconnected(ip_endpoint_t server, ip_endpoint_t client);
    void close_cbk_stub_delete_handler(ip_endpoint_t source);
    void process_rx_msg_stub(ip_endpoint_t server, ip_endpoint_t client, ara::core::Vector<uint8_t> rx_message);

    bool m_throw_bad_weak_ptr_in_stop{false};
    static conn_update_cb_t m_conn_update_handler;
    static tcp_instace_cbk_t m_delete_handler;
    static vector_msg_cbk_t m_msg_handler;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
