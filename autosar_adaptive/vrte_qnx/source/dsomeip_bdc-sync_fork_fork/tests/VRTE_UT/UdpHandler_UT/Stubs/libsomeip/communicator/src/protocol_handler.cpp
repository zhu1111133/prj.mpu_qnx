#include "protocol_handler.h"
#include <thread>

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
extern bool set_socket_multicast_if_called;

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
        else if (port == 902 || port == 143)
        {
            ret = port;
        }
        else
        {
            ret = 0;
        }
    }
    return ret;
};
int protocol_handler::connect_socket(int, const ara::core::String&, port_t, const socket_op_poll_t)
{
    return 0;
};
int protocol_handler::bind_socket(int fd, 
                                  const ara::core::String&, 
                                  port_t port, 
                                  const socket_op_poll_t timeout_polling, 
                                  bool, 
                                  const ara::core::String&)
{
    int result = -1;
    struct sockaddr_in server_addr;
    if (902 == port || 118 == port || 143 == port)
    {
        do
        {
            result = bind(fd,
                        reinterpret_cast<struct sockaddr*>(&server_addr),
                        static_cast<socklen_t>(sizeof(server_addr)));
            if (result == 0)
            {
                break;
            }
            if (clock::now() > timeout_polling.end)
            {
                break;
            }
            std::this_thread::sleep_for(timeout_polling.poll_period);
        } while (true);
    }
    else
    {
       result = 0;
    }
    return result;
}

void protocol_handler::set_socket_timeout(int){};
void protocol_handler::set_socket_rx_buffer_size(int, int)
{
    set_socket_rx_buffer_size_called = true;
}
void protocol_handler::set_socket_multicast_if(int, const ara::core::String&, const bool multicast_loop)
{
    set_socket_multicast_if_called = true;
};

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
