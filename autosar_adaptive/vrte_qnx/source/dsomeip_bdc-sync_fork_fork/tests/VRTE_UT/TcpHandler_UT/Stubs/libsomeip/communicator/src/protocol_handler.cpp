#include "protocol_handler.h"

#include <thread>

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
extern bool is_tcp_info_map_deleted;
extern bool is_accept_socket_called;
static unsigned int connect_poll_state{0};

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
    else if (fd == 55578)
    {
        is_accept_socket_called = true;
        for (int i = 0; i < 10; i++)
        {
            if (is_tcp_info_map_deleted)
            {
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        return 1;
    }
    else if (fd == 78)
    {
        is_accept_socket_called = true;
        for (int i = 0; i < 10; i++)
        {
            if (is_tcp_info_map_deleted)
            {
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        return -1;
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
int protocol_handler::connect_socket(int, const ara::core::String&, port_t dst_port, const socket_op_poll_t)
{
    int result = 0;
    // for connect polling
    if (904 == dst_port || 119 == dst_port || 149 == dst_port)
    {
        if (149 == dst_port)
        {
            // reset bind polling state
            connect_poll_state = 0;
            return -2;
        }
        if (connect_poll_state < 5)
        {
            ++connect_poll_state;
            return -1;
        }
        else
        {
            if (904 == dst_port)
            {
                // connect fails
                return -1;
            }
        }
    }

    return result;
};
int protocol_handler::bind_socket(int fd, const ara::core::String&, port_t port, const socket_op_poll_t timeout_polling, bool, const ara::core::String&)
{
    int result = -1;
    struct sockaddr_in server_addr;
    // for bind polling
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
       // non-polling use-cases
       result = 0;
    }
    return result;
}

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
