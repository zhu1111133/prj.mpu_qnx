#include <arpa/inet.h>
#include <cstring>
#include <functional>
#include <iostream>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>

enum class e_errno_flag : uint8_t
{
    E_OK_EIO        = 0x01, // Tx/Rx successful but EIO errno is returned
    E_SLOW_LINK_UP  = 0x02, // Tx/Rx successful, during slow link up
    E_MAX_RETRY_EIO = 0x03, // Tx/Rx failed EIO errno is returned, max retries for Tx/Rx reached
    E_STOPPED_EIO   = 0x04  // Tx/Rx failed EIO errno is returned, but exited the loop because of stop
};

bool m_eio_flag{false};
std::function<void(void)> m_recv_handler;
std::function<void(void)> m_send_handler;

ssize_t recv(int socket, void* buffer, size_t len, int flags)
{
    const size_t rx_data_size{16};
    ssize_t retval{-1};

    if ((socket < 99) && (socket > 0))
    {
        // A function descriptor which is greater than 10 is considered valid but will result into error to cover
        // branches where a valid function descriptor will fail
        if (socket <= 10)
        {
            uint8_t rx_data[rx_data_size]
                = {0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf};
            memcpy(buffer, &rx_data[0], rx_data_size);

            retval = rx_data_size;
        }
        else
        {
            errno = EAGAIN; // data or condition may not be available at this time
        }
    }
    else if (socket == 99)
    {
        // A function descriptor with value 99 is valid but is used for EIO testing
        uint8_t errno_flag;
        memcpy(&errno_flag, buffer, sizeof(errno_flag));
        switch ((uint8_t)errno_flag)
        {
        case (uint8_t)e_errno_flag::E_OK_EIO:
        {
            uint8_t rx_data[rx_data_size]
                = {0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf};
            memcpy(buffer, &rx_data[0], rx_data_size);
            retval = rx_data_size;
            errno  = EIO;
            break;
        }
        case (uint8_t)e_errno_flag::E_SLOW_LINK_UP:
        {
            if (m_eio_flag)
            {
                uint8_t rx_data[rx_data_size]
                    = {0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf};
                memcpy(buffer, &rx_data[0], rx_data_size);
                retval     = rx_data_size;
                errno      = 0;
                m_eio_flag = false;
            }
            else
            {
                errno      = EIO;
                m_eio_flag = true;
            }
            break;
        }
        case (uint8_t)e_errno_flag::E_MAX_RETRY_EIO:
        case (uint8_t)e_errno_flag::E_STOPPED_EIO:
        {
            errno = EIO;
            break;
        }
        default:
            break;
        }
    }
    else if(socket == 100)
    {
        retval = 65807;
    }
    else
    {
        errno = EBADF; // incorrect socket descriptor was specified/the socket has already been taken
    }

    if (m_recv_handler)
    {
        m_recv_handler();
        m_recv_handler = nullptr; // reset recv_handler after handler is invoked
    }

    return retval;
}

ssize_t send(int socket, const void* buffer, size_t len, int flags)
{
    ssize_t retval{-1};

    if (socket > 0)
    {
        // A function descriptor which is greater than 10 is considered valid but will result into error to cover
        // branches where a valid function descriptor will fail
        if (socket <= 10)
        {
            retval = 0;
        }
        else if (socket == 99)
        {
            // A function descriptor with value 99 is valid but is used for EIO testing
            uint8_t errno_flag;
            memcpy(&errno_flag, buffer, sizeof(errno_flag));
            switch ((uint8_t)errno_flag)
            {
            case (uint8_t)e_errno_flag::E_OK_EIO:
            {
                retval = 0;
                errno  = EIO;
                break;
            }
            case (uint8_t)e_errno_flag::E_SLOW_LINK_UP:
            {
                if (m_eio_flag)
                {
                    retval     = 0;
                    errno      = 0;
                    m_eio_flag = false;
                }
                else
                {
                    errno      = EIO;
                    m_eio_flag = true;
                }
                break;
            }
            case (uint8_t)e_errno_flag::E_MAX_RETRY_EIO:
            case (uint8_t)e_errno_flag::E_STOPPED_EIO:
            {
                errno = EIO;
                break;
            }
            default:
                break;
            }
        }
        else
        {
            errno = EAGAIN; // data or condition may not be available at this time
        }
    }
    else
    {
        errno = EBADF; // incorrect socket descriptor was specified/the socket has already been taken
    }

    if (m_send_handler)
    {
        m_send_handler();
        m_send_handler = nullptr; // reset send_handler after handler is invoked
    }

    return retval;
}

int setsockopt(int socket, int level, int optname, const void* optval, socklen_t optlen)
{
    return 0;
}

in_addr_t inet_addr(const char* cp)
{
    return 0;
}

const char* inet_ntop(int af, const void* src, char* dst, socklen_t size)
{
    const char s2[] = {2};
    if (memcmp(src, s2, 1) == 0)
    {
        errno = EAFNOSUPPORT;
        return NULL;
    }
    return "0.0.0.0";
}

int getpeername(int s, struct sockaddr* name, socklen_t* namelen)
{
    if (s == 2)
    {
        memset(name, s, static_cast<size_t>(*namelen));
    }
    return 0;
}

void set_socket_recv_handler(std::function<void(void)> recv_handler)
{
    m_recv_handler = recv_handler;
}

void set_socket_send_handler(std::function<void(void)> send_handler)
{
    m_send_handler = send_handler;
}
