#include <stdio.h>
#include "Rtp.h"

RtpPacket::RtpPacket()
    : mBuffer(new uint8_t[RTP_MAX_PKT_SIZE + RTP_HEADER_SIZE + 100])
    , mSize(0)
{
    mRtpHeader = (RtpHeader *)(mBuffer + RTP_TCP_HEADER_SIZE);
}
 
uint8_t * RtpPacket::getBuffer()
{
    return mBuffer;
}
 
int  RtpPacket::getRtpSize()
{
    return mSize;
}

void RtpPacket::increaseRtpSize(int size)
{
    mSize += size;
#ifdef DEBUG
    if (mSize > RTP_MAX_PKT_SIZE)
    {
        perror("!!!error rtp size!!!!");
    }
#endif
}

void RtpPacket::setRtpSize(uint32_t size)
{
    mSize = size;
#ifdef DEBUG
    if (mSize > RTP_MAX_PKT_SIZE)
    {
        perror("!!!error rtp size!!!!");
    }
#endif
}

RtpPacket::~RtpPacket()
{
    delete mBuffer;
}
