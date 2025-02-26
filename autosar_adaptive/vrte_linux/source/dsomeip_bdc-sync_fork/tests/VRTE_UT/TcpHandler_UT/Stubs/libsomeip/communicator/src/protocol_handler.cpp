#include "protocol_handler.h"

namespace ara
{
namespace com
{
namespace someip
{
int accept_limit = 0;
extern bool set_socket_rx_buffer_size_called;
extern bool set_socket_ipv4_ttl_called;
extern bool set_socket_vlan_priority_called;

protocol_handler::protocol_handler()
{
}
protocol_handler::~protocol_handler()
{
}
int protocol_handler::listento_socket(int fd)
{
    accept_limit = 1;
    int result   = 0;

    if (fd == 903)
    {
        result = -1;
    }

    return result;
};
int protocol_handler::shutdown_socket(int)
{
    return 0;
};
int protocol_handler::close_socket(int fd)
{
    if (fd == 8) // Used in CloseListenSocketTcpServerCloseSocketFail
    {
        return -1;
    }
    else if (fd == 907)
    {
        return -1;
    }
    else
    {
        return 0;
    }
};
int protocol_handler::reset_socket(int)
{
    return 0;
};
int protocol_handler::accept_socket(int fd, struct sockaddr_in& client_addr)
{
    if (fd == 118)
    {
        client_addr.sin_port = htons(999);
    }
    else
    {
        client_addr.sin_port = htons(601);
    }

    if (fd == 905)
    {
        return -1;
    }
    else if (fd == 1)
    {
        return 1;
    }
    if (accept_limit <= 0)
    {
        accept_limit = -1;
    }
    else
    {
        accept_limit--;
    }

    return accept_limit;
};
int protocol_handler::create_socket(const ara::core::String&, int port, bool)
{
    int result = port;

    if (port == 901)
    {
        result = -1;
    }
    
    return result;
};
int protocol_handler::connect_socket(int, const ara::core::String&, port_t dst_port)
{
    int result = 0;

    if (dst_port == 904)
    {
        result = -1;
    }

    return result;
};
int protocol_handler::bind_socket(int,
                                  const ara::core::String&,
                                  port_t port,
                                  bool,
                                  const ara::core::String&)
{
    int result = 0;

    if (port == 902)
    {
        result = -1;
    }

    return result;
};
void protocol_handler::set_socket_timeout(int){};
void protocol_handler::set_socket_rx_buffer_size(int, int)
{
    set_socket_rx_buffer_size_called = true;
}

void protocol_handler::set_socket_ipv4_ttl(int, int)
{
    set_socket_ipv4_ttl_called = true;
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
