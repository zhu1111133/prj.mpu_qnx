#include <arpa/inet.h>
#include <iostream>
#include <memory>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

namespace ara
{
namespace com
{
namespace someip
{
extern int freeaddrinfo_seterrno;
extern int setsockopt_seterrno;
} // namespace someip
} // namespace com
} // namespace ara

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
    static unsigned int bind_poll_state{0};
    const int possible_errnos[]    = {EACCES, EADDRINUSE, EBADF, EINVAL, ENOTSOCK};
    const auto possible_errnos_len = (sizeof possible_errnos) / sizeof(int);
    int retval{-1};

    // for bind polling
    if (143 == sockfd)
    {
        // reset bind polling state
        bind_poll_state = 0;
        return -2;
    }
    if (42 == sockfd || 43 == sockfd)
    {
        if (bind_poll_state < possible_errnos_len)
        {
            // return error, so polling will be done
            errno = possible_errnos[bind_poll_state];
            ++bind_poll_state;
            return -1;
        }
        else
        {
            if (42 == sockfd)
            {
                // reset bind_poll_state
                bind_poll_state = 0;
                // bind succeeds
                return 0;
            }
            else if (43 == sockfd)
            {
                // bind fails
                return static_cast<int>(bind_poll_state);
            }
            else
            {
                // should not occur
                return -1;
            }
        }
    }

    // non-polling use-cases
    if (sockfd >= 0)
    {
        retval = 0;
    }
    else if (sockfd == -2)
    {
        // bind() stub to return an invalid error number
        errno = 1234;
    }

    return retval;
}

int accept(int sockfd, struct sockaddr* address, socklen_t* addrlen)
{
    int retval{-1};

    if (sockfd > 0)
    {
        retval = sockfd;
    }
    else if (sockfd == 0)
    {
        // accept() stub to return an invalid error number
        errno = 1234;
    }
    else
    {
        errno = 9;
    }

    return retval;
}

int listen(int sockfd, int backlog)
{
    int retval{-1};

    if (sockfd > 0)
    {
        retval = 0;
    }
    else if (sockfd == 0)
    {
        // listen() stub to return an invalid error number
        errno = 1234;
    }
    else
    {
        errno = 9;
    }

    return retval;
}

int connect(int sockfd, const struct sockaddr* addr, socklen_t addrlen)
{
    int retval{-1};

    if (sockfd > 0)
    {
        retval = 0;
    }
    else if (sockfd == 0)
    {
        // connect() stub to return an invalid error number
        errno = 1234;
    }
    else
    {
        errno = 9;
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

ssize_t sendto(int __fd, const void* __buf, size_t __n, int __flags, const sockaddr* __addr, socklen_t __addr_len)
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

    if (socket == 11)
    {
        retval = 1;
    }
    else if (socket == 0)
    {
        if (ara::com::someip::setsockopt_seterrno != 0)
        {
            errno = ara::com::someip::setsockopt_seterrno;
        }
    }
    else if (socket > 0)
    {
        retval = 0;
    }
    else
    {
        errno = 8;
    }

    return retval;
}

in_addr_t inet_addr(const char* cp)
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
    if ("0" == std::string(service))
    {
        *res = NULL;
    }
    else
    {
        static std::shared_ptr<struct addrinfo> res_ptr = std::make_shared<struct addrinfo>();
        *res                                            = res_ptr.get();
    }

    return 0;
}

void freeaddrinfo(struct addrinfo* res)
{
    if (ara::com::someip::freeaddrinfo_seterrno != 0)
    {
        errno = ara::com::someip::freeaddrinfo_seterrno;
    }
}

int getpeername(int s, struct sockaddr* name, socklen_t* namelen)
{
    return 0;
}
