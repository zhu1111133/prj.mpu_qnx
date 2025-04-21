#pragma once
#include <string>
#include <stdint.h>
#include <unistd.h>

#include "InetAddress.h"
#include "SocketsOps.h"
#include "Rtp.h"

class RtcpInstance
{
public:
    enum RtcpType
    {
        RTCP_OVER_UDP,
        RTCP_OVER_TCP
    };
    static RtcpInstance* createNew(int localSockfd, uint16_t localPort, std::string destIp, uint16_t destPort)
    {
        return new RtcpInstance(localSockfd, localPort, destIp, destPort);
    }

    ~RtcpInstance()
    {
        sockets::close(mLocalSockfd);
    }

    int send(void* buf, int size)
    {
        return sockets::sendto(mLocalSockfd, buf, size, mDestAddr.getAddr());
        if (RTCP_OVER_UDP == mRtcpType)
        {
            return sockets::sendto(mLocalSockfd, buf, size, mDestAddr.getAddr());
        }
        else
        {
            return sockets::write(mLocalSockfd, buf, size);
        }
    }

    int recv(void* buf, int size, Ipv4Address* addr)
    {
        return 0;
    }

    uint16_t getLocalPort() const
    {
        return mLocalPort;
    }

    int alive() const
    {
        return mIsAlive;
    }
    void setAlive(bool alive)
    {
        mIsAlive = alive;
    };
    void setSessionId(uint16_t sessionId)
    {
        mSessionId = sessionId;
    }
    uint16_t sessionId() const
    {
        return mSessionId;
    }

public:
    RtcpInstance(int localSockfd, uint16_t localPort, std::string destIp, uint16_t destPort)
        : mLocalSockfd(localSockfd)
        , mLocalPort(localPort)
        , mDestAddr(destIp, destPort)
        , mIsAlive(false)
        , mSessionId(0)
        , mRtcpType(RTCP_OVER_UDP)
    {
    }

private:
    RtcpType    mRtcpType;
    int         mLocalSockfd;
    uint16_t    mLocalPort;
    Ipv4Address mDestAddr;
    bool        mIsAlive;
    uint16_t    mSessionId;
};
