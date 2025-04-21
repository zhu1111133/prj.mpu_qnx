#pragma once
#include <string>
#include <stdint.h>

#include "InetAddress.h"

class TcpSocket
{
public:
    explicit TcpSocket(int sockfd)
        : mSockfd(sockfd)
    {
    }

    ~TcpSocket();

    int fd() const
    {
        return mSockfd;
    }
    bool bind(Ipv4Address& addr);
    bool listen(int backlog);
    int  accept();
    void setReuseAddr(int on);

private:
    int mSockfd;
};
