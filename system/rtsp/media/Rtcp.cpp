#include <stdio.h>
#include "Rtcp.h"

RtcpPacket::RtcpPacket()
    : mBuffer(new uint8_t[MTU_SIZE])
{
    mRtcpHeader = (RtcpHeader*)(mBuffer + RTP_TCP_HEADER_SIZE);
}

RtcpPacket::~RtcpPacket()
{
    delete mBuffer;
}

uint8_t* RtcpPacket::getBuffer()
{
    return mBuffer;
}
