#include <arpa/inet.h>
#include <chrono>
#include <iostream>
#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>
#include <thread>

enum g_getaddrinfo_errno
{
    defaulterrno,               // 0
    unsuccessfulSocketCreation, // 1
    unsuccessfulSetSocketOp,    // 2
    unsuccessfulBind,           // 3
    unsuccessRecvFrom,          // 4
    inetFailure,                // 5
    others,                     // 6
    unsuccessSendTo,            // 7
};
extern int socket_return;

int socket(int, int, int)
{
    if (socket_return == -1)
    {
        errno = unsuccessfulSocketCreation;
        return socket_return;
    }
    else
    {
        errno = defaulterrno;
        return 0;
    }
}

int setsockopt(int, int, int, const void*, socklen_t)
{
    if (socket_return == -5)
    {
        errno = unsuccessfulSetSocketOp;
        return -1; // successful completion
    }
    else
        return 0;
}

int bind(int, const struct sockaddr*, socklen_t)
{
    if (socket_return == -2)
    {
        errno = unsuccessfulBind;
        return socket_return; // successful completion
    }
    else if (socket_return == -3)
    {
        errno = inetFailure;
        return socket_return;
    }
    else
        return 0;
}

int shutdown(int sockfd, int)
{
    if (sockfd < 0)
    {
        errno = others;
        return -1; // successful completion
    }
    else
        return 0;
}

int close(int)
{
    errno = others;
    return 1;
}

ssize_t recvfrom(int, void* buf, size_t, int, struct sockaddr*, socklen_t*)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(15));
    if (socket_return == -4)
    {
        errno = unsuccessRecvFrom;
        return -1;
    }
    else
    {
        errno = defaulterrno;
        uint32_t* _buf = static_cast<uint32_t*>(buf);
        _buf[0] = 1U;
        return 1;
    }
}

ssize_t sendto(int, const void*, size_t len, int, const struct sockaddr*, socklen_t)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(15));
    if (socket_return == -4)
    {
        errno = unsuccessSendTo;
        return -1;
    }
    else
    {
        errno = others;
        return len;
    }
}
