#include <iostream>

#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <cstring>

namespace ara
{
namespace com
{
namespace someip
{
extern bool setsockopt_called;
} // namespace someip
} // namespace com
} // namespace ara

int socket(int domain, int type, int protocol)
{
    return 0;
}

int bind(int sockfd, const struct sockaddr* addr, socklen_t addrlen)
{
    static unsigned int bind_poll_state{0};

    if (143 == sockfd)
    {
        // reset bind polling state
        bind_poll_state = 0;
        return -2;
    }
    if (bind_poll_state < 5)
    {
        ++bind_poll_state;
        return -1;
    }
    else
    {
        if (902 == sockfd)
        {
            return -1;
        }
    }
    return 0;
}

int accept(int socket, struct sockaddr* address, socklen_t* addrlen)
{
    return 1;
}

int listen(int socket, int backlog)
{
    return 0;
}

int connect(int socket, const struct sockaddr* addr, socklen_t addrlen)
{
    return 0;
}

ssize_t recv(int socket, void* buffer, size_t len, int flags)
{
    return 0;
}

ssize_t recvfrom(int socket, void* buffer, size_t len, int flags, struct sockaddr* address, socklen_t* addrlen)
{
    return 0;
}

ssize_t send(int socket, const void* buffer, size_t len, int flags)
{
    return 0;
}

ssize_t sendto(int __fd, const void *__buf, size_t __n, int __flags, const sockaddr *__addr, socklen_t __addr_len)
{
    return 0;
}

int shutdown(int socket, int how)
{
    return 0;
}

int close(int socket)
{
    return 0;
}

int setsockopt(int socket, int level, int optname, const void* optval, socklen_t optlen)
{
    int retval{-1};
    ara::com::someip::setsockopt_called = true;
    if (socket > 0)
    {
        retval = 1;
    }
    else if (socket == 0)
    {
        // setsockopt() stub to return an invalid error number
        errno = 1234;
    }
    else
    {
        errno = 9;
    }

    return retval;
}

in_addr_t inet_addr(const char *cp)
{
    return 0;
}

int inet_pton(int af, const char* src, void* dst)
{
    return 1;
}

const char* inet_ntop(int af, const void* src, char* dst, socklen_t size)
{
    char addr[INET_ADDRSTRLEN] = "192.168.0.2";
    memcpy(dst, addr, INET_ADDRSTRLEN);
    return "0.0.0.0";
}

int getaddrinfo(const char* node, const char* service, const struct addrinfo* hints, struct addrinfo** res)
{
    return 0;
}

void freeaddrinfo(struct addrinfo* res)
{
}

int getpeername(int s, struct sockaddr * name, socklen_t * namelen)
{
    return 0;
}
