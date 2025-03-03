#include <arpa/inet.h>
#include <chrono>
#include <iostream>
#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>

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
    unsuccessClose,             // 8
};
extern int socket_return;
extern int count;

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
        count--;
        if (count <= 0)
        {
            errno = unsuccessfulSetSocketOp;
            return -1; // successful completion
        }
        return 0;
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

int close(int)
{
    if (socket_return == -7)
    {
        errno = unsuccessClose;
        return -1;
    }
    else
    {
        errno = defaulterrno;
        return 0;
    }
}

ssize_t recvfrom(int, void* buf, size_t, int, struct sockaddr* addr, socklen_t*)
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
        if (addr)
        {
            if (socket_return == -6)
            {
                (reinterpret_cast<struct sockaddr_in*>(addr))->sin_addr.s_addr = 0x0A6FA8C0;// "192.168.111.10"
            }
            else
            {
                (reinterpret_cast<struct sockaddr_in*>(addr))->sin_addr.s_addr = 0;
            }
        }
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
