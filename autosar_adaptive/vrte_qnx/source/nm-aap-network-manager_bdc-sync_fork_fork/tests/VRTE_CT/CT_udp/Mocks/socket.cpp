#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <chrono>
#include <iostream>
#include <string.h>
#include <thread>
#include <atomic>
#include <vector>

namespace nm
{
std::atomic<bool> s_killSwitch;
uint32_t Called_socket_socket{0};       // Number of times called
uint32_t Called_socket_setsockopt{0};   // Number of times called
uint32_t Called_socket_bind{0};         // Number of times called
uint32_t Called_socket_close{0};        // Number of times called
uint32_t Called_socket_recvfrom{0};     // Number of times called
uint32_t Called_socket_sendto{0};       // Number of times called
}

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
int socket_return;
std::vector<uint8_t> expect_message = {1,2,3};

///////////////////
// Stub for socket
///////////////////
static int sockFD{0};
int socket(int, int, int)
{
    ++nm::Called_socket_socket;
    return sockFD++;
}

int setsockopt(int, int, int, const void*, socklen_t)
{
    ++nm::Called_socket_setsockopt;
    return 0;
}

int bind(int, const struct sockaddr*, socklen_t)
{
    ++nm::Called_socket_bind;
    return 0;
}

int close(int)
{
    ++nm::Called_socket_close;
    return 0;
}

ssize_t recvfrom(int, void* mesg, size_t, int, struct sockaddr*, socklen_t*)
{
    ++nm::Called_socket_recvfrom;
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    if (socket_return == -1)
    {
        errno = unsuccessRecvFrom;
        return -1;
    }
    else
    {
        //Set expect message data.
        memcpy(mesg, expect_message.data(), expect_message.size());
        errno = defaulterrno;
        return expect_message.size();
    }


}

ssize_t sendto(int, const void*, size_t len, int, const struct sockaddr*, socklen_t)
{
    ++nm::Called_socket_sendto;
    if (socket_return == -1)
    {
        errno = unsuccessSendTo;
        return -1;
    }
    else
    {
        errno = defaulterrno;
        return len;
    }
}

