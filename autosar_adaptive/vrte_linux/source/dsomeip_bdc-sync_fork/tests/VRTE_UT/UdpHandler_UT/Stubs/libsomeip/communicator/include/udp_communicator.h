#ifndef SOMEIP_UDP_COMMUNICATOR_H
#define SOMEIP_UDP_COMMUNICATOR_H

#include "defines.h"
#include "primitive_types.h"

#include <ara/core/map.h>
#include <ara/core/string.h>
#include <atomic>

namespace ara
{
namespace com
{
namespace someip
{
class udp_communicator
{
public:
    udp_communicator();
    virtual ~udp_communicator();
    void stop();
    bool send_message(ara::core::Vector<uint8_t> tx_msg, const ara::core::String& addr, port_t port, int socket) const;
    void receive_message(ara::core::Vector<uint8_t>& p_vector, int socket, ip_endpoint_t& ip_endpoint) const;
    ara::core::String get_interface_name(int fd);
    bool add_interface_name(int fd, const ara::core::String& addr);
    void delete_interface_name(int fd);
    static e_link_state_type get_link_state(const ara::core::String& interface_name, int fd);
    void set_rx_stub(std::function<void(void)> cbk);

    static std::function<void(void)> m_rx_msg_stub;
    ara::core::Map<ara::core::String, ara::core::Vector<int>> m_interface_map;

    int m_get_if_name_invoke_count{0};

private:
    std::atomic_bool m_stopped;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
