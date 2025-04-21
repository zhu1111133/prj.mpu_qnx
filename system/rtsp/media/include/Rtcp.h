#pragma once
#include <stdint.h>
#include <stdlib.h>

#include "Rtp.h"

#define MTU_SIZE (1500)

enum RtcpPacketType
{
    RTCP_PT_RECEIVER_REPORT    = 200, //  (Receiver Report)
    RTCP_PT_SOURCE_DESCRIPTION = 201, //  (Source Description)
    RTCP_PT_BYE                = 203, //  (Bye)
    RTCP_PT_APPLICATION        = 204, //  (Application)
    RTCP_PT_TIMESTAMP_SYNC     = 205  //  (Timestamp Sync)
};

struct RtcpHeader
{
    uint8_t  version : 2;   //  (V)
    uint8_t  padding : 1;   //  (P)
    uint8_t  extension : 1; //  (X)
    uint8_t  csrcCount : 4; // CSRC  (CC)
    uint8_t  packetType;    //  (PT)
    uint16_t length;        //  (Length)
    uint32_t ssrc;          //  (SSRC)
    uint32_t csrcList[];    //  CSRC list
};

class RtcpPacket
{
public:
    RtcpPacket();
    ~RtcpPacket();
    uint8_t*    getBuffer();
    RtcpHeader* mRtcpHeader;

private:
    uint8_t* mBuffer;
};
