#ifndef SOMEIP_TCP_COMMUNICATOR_H
#define SOMEIP_TCP_COMMUNICATOR_H

#include "defines.h"
#include "log_manager.h"
#include "primitive_types.h"

#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <arpa/inet.h>
#include <atomic>
#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <thread>

namespace ara
{
namespace com
{
namespace someip
{
using tcp_stop_cbk_t = std::function<void(bool)>;

class tcp_communicator
{
public:
    tcp_communicator();
    virtual ~tcp_communicator();
    void stop();
    bool send_message(ara::core::Vector<uint8_t>&& tx_msg, const ara::core::String& addr, port_t port, int socket) const;
    void receive_message(ara::core::Vector<uint8_t>& p_vector, int socket, ip_endpoint_t& ip_endpoint) const;
    void set_stop_handler_stub(tcp_stop_cbk_t tcp_stop_handler_cbk);
    void set_rx_stub(std::function<void(void)> cbk);

    static bool rx_enabled;
    static tcp_stop_cbk_t m_tcp_stop_handler;
    static std::function<void(void)> m_rx_msg_stub;

private:
    std::atomic_bool m_stopped;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
