#include "protocol_handler.h"

namespace ara
{
namespace com
{
namespace someip
{
extern bool set_socket_rx_buffer_size_called;
extern bool set_socket_ipv4_ttl_called;
extern bool set_socket_ipv4_multicast_ttl_called;
extern bool set_socket_vlan_priority_called;

protocol_handler::protocol_handler()
{
}
protocol_handler::~protocol_handler()
{
}
int protocol_handler::listento_socket(int)
{
    return 0;
};
int protocol_handler::shutdown_socket(int)
{
    return 0;
};
int protocol_handler::close_socket(int)
{
    return 0;
};
int protocol_handler::reset_socket(int)
{
    return 0;
};
int protocol_handler::accept_socket(int, struct sockaddr_in&)
{
    return 0;
};
int protocol_handler::create_socket(const ara::core::String& addr, int port, bool)
{
    int ret = -1;
    if((!addr.empty()) && (port != 0))
    {
        if (port == 818)
        {
            ret = 818;
        }
        else
        {
            ret = 0;
        }
    }
    return ret;
};
int protocol_handler::connect_socket(int, const ara::core::String&, port_t)
{
    return 0;
};
int protocol_handler::bind_socket(int,
                                  const ara::core::String&,
                                  port_t,
                                  bool,
                                  const ara::core::String&)
{
    return 0;
};
void protocol_handler::set_socket_timeout(int){};
void protocol_handler::set_socket_rx_buffer_size(int, int)
{
    set_socket_rx_buffer_size_called = true;
}
void protocol_handler::set_socket_multicast_if(int, const ara::core::String&){};

void protocol_handler::set_socket_ipv4_ttl(int, int)
{
    set_socket_ipv4_ttl_called = true;
}
void protocol_handler::set_socket_ipv4_multicast_ttl(int, unsigned char)
{
    set_socket_ipv4_multicast_ttl_called = true;
}

template<typename T>
void protocol_handler::set_socket_vlan_priority(int, T)
{
    set_socket_vlan_priority_called = true;
}

#ifdef _QNX_
    template void protocol_handler::set_socket_vlan_priority<unsigned char>(int, unsigned char);
#else
    template void protocol_handler::set_socket_vlan_priority<int>(int, int);
#endif

} // namespace someip
} // namespace com
} // namespace ara
