#pragma once
#include <string>
#include <stdint.h>
#include <unistd.h>

#include "InetAddress.h"
#include "SocketsOps.h"
#include "Rtp.h"

class RtpInstance
{
public:
    enum RtpType
    {
        RTP_OVER_UDP,
        RTP_OVER_TCP
    };

    static RtpInstance* createNewOverUdp(int localSockfd, uint16_t localPort, std::string destIp, uint16_t destPort)
    {
        return new RtpInstance(localSockfd, localPort, destIp, destPort);
    }

    static RtpInstance* createNewOverTcp(int clientSockfd, uint8_t rtpChannel)
    {
        return new RtpInstance(clientSockfd, rtpChannel);
    }

    ~RtpInstance()
    {
        sockets::close(mSockfd);
    }

    uint16_t getLocalPort() const
    {
        return mLocalPort;
    }
    uint16_t getPeerPort()
    {
        return mDestAddr.getPort();
    }

    int send(RtpPacket* rtpPacket)
    {
        if (mRtpType == RTP_OVER_UDP)
        {
            return sendOverUdp(rtpPacket->mRtpHeader, rtpPacket->getRtpSize());
        }
        else
        {
            uint8_t* rtpPktPtr = rtpPacket->getBuffer();
            rtpPktPtr[0]       = '$'; // 0x24
            rtpPktPtr[1]       = (uint8_t)mRtpChannel;
            rtpPktPtr[2]       = (uint8_t)(((rtpPacket->getRtpSize()) & 0xFF00) >> 8);
            rtpPktPtr[3]       = (uint8_t)((rtpPacket->getRtpSize()) & 0xFF);
            return sendOverTcp(rtpPktPtr, rtpPacket->getRtpSize() + RTP_TCP_HEADER_SIZE);
        }
        mPacketNumber += 1;
    }
    uint32_t getPacketNumber()
    {
        return mPacketNumber;
    }

    bool alive() const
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

private:
    int sendOverUdp(void* buf, int size)
    {
        return sockets::sendto(mSockfd, buf, size, mDestAddr.getAddr());
    }

    int sendOverTcp(void* buf, int size)
    {
        return sockets::write(mSockfd, buf, size);
    }

public:
    RtpInstance(int localSockfd, uint16_t localPort, const std::string& destIp, uint16_t destPort)
        : mRtpType(RTP_OVER_UDP)
        , mSockfd(localSockfd)
        , mLocalPort(localPort)
        , mDestAddr(destIp, destPort)
        , mIsAlive(false)
        , mSessionId(0)
        , mPacketNumber(0)
    {
    }

    RtpInstance(int clientSockfd, uint8_t rtpChannel)
        : mRtpType(RTP_OVER_TCP)
        , mSockfd(clientSockfd)
        , mIsAlive(false)
        , mSessionId(0)
        , mRtpChannel(rtpChannel)
    {
    }

private:
    RtpType     mRtpType;
    int         mSockfd;
    uint16_t    mLocalPort; // for udp
    Ipv4Address mDestAddr;  // for udp
    bool        mIsAlive;
    uint16_t    mSessionId;
    uint8_t     mRtpChannel; // for tcp
    uint32_t    mPacketNumber;
};
