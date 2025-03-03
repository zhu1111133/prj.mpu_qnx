#include <iostream>
#include <memory>

#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

int socket(int domain, int type, int protocol)
{
    int retval{-1};

    // A UDP socket will return failure in this stub for branch coverage
    if (protocol == IPPROTO_TCP)
    {
        retval = 0;
    }

    return retval;
}

int bind(int sockfd, const struct sockaddr* addr, socklen_t addrlen)
{
    int retval{-1};

    if (sockfd >= 0)
    {
        retval = 0;
    }

    return retval;
}

int accept(int sockfd, struct sockaddr* address, socklen_t* addrlen)
{
    int retval{-1};

    if (sockfd > -1)
    {
        retval = sockfd;
    }

    return retval;
}

int listen(int sockfd, int backlog)
{
    int retval{-1};

    if (sockfd > -1)
    {
        retval = 0;
    }

    return retval;
}

int connect(int sockfd, const struct sockaddr* addr, socklen_t addrlen)
{
    int retval{-1};

    if (sockfd > -1)
    {
        retval = 0;
    }

    return retval;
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
    int retval{-1};

    // A function descriptor which is greater than 10 is considered valid but will result into error to cover branches
    // where a valid function descriptor will fail
    if (socket == 1 && socket < 11)
    {
        retval = 0;
    }

    return retval;
}

int close(int fd)
{
    int retval{-1};

    // A function descriptor which is greater than 10 is considered valid but will result into error to cover branches
    // where a valid function descriptor will fail
    if (fd > 0 && fd < 11)
    {
        retval = 0;
    }

    return retval;
}

int setsockopt(int socket, int level, int option_name, const void* option_value, socklen_t option_len)
{
    int retval{-1};

    if (socket >= 1)
    {
        retval = 1;
    }
    else
    {
        errno = 8;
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
    return "0.0.0.0";
}

int getaddrinfo(const char* node, const char* service, const struct addrinfo* hints, struct addrinfo** res)
{
    static std::shared_ptr<struct addrinfo> res_ptr = std::make_shared<struct addrinfo>();
    *res = res_ptr.get();

    return 0;
}

void freeaddrinfo(struct addrinfo* res)
{
}

int getpeername(int s, struct sockaddr * name, socklen_t * namelen)
{
    return 0;
}