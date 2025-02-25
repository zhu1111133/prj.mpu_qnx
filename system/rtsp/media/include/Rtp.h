#pragma once
#include <stdint.h>
#include <stdlib.h>

#define RTP_VESION 2

#define RTP_PAYLOAD_TYPE_H264 96
#define RTP_PAYLOAD_TYPE_AAC 97

#define RTP_HEADER_SIZE 12
#define RTP_MAX_PKT_SIZE 1400
#define RTP_TCP_HEADER_SIZE 4

struct RtpHeader
{
    /* byte 0 */
    uint8_t csrcLen : 4;
    uint8_t extension : 1;
    uint8_t padding : 1;
    uint8_t version : 2;

    /* byte 1 */
    uint8_t payloadType : 7;
    uint8_t marker : 1;

    /* bytes 2,3 */
    uint16_t seq;

    /* bytes 4-7 */
    uint32_t timestamp;

    /* bytes 8-11 */
    uint32_t ssrc;

    /* data */
    uint8_t payload[0];
};

struct RtpHeaderExtension
{
    uint16_t profileId;      // 扩展的 Profile-specific ID
    uint16_t length;         // 扩展数据长度（以 32 位字为单位）
    uint8_t extensionData[0]; // 扩展数据，可变长度
};

class RtpPacket
{
public:
    RtpPacket();
    ~RtpPacket();
    uint8_t *getBuffer();
    void setRtpSize(uint32_t size);
    int getRtpSize();
    void increaseRtpSize(int size);
    RtpHeader *mRtpHeader;

private:
    int mSize;
    uint8_t *mBuffer;
};
