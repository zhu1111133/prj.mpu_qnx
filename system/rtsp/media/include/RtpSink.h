#pragma once
#include <string>
#include <stdint.h>

#include "MediaSource.h"
#include "Event.h"
#include "UsageEnvironment.h"
#include "Rtp.h"
#include "Rtcp.h"
#include "ScheduledTask.h"

class RtpSink
{
public:
    typedef void (*SendPacketCallback)(void* arg1, void* arg2, RtpPacket* mediaPacket);

    RtpSink(UsageEnvironment* env, MediaSource* mediaSource, int payloadType);
    virtual ~RtpSink();

    virtual std::string getMediaDescription(uint16_t port) = 0;
    virtual std::string getAttribute()                     = 0;

    void         setSendFrameCallback(SendPacketCallback cb, void* arg1, void* arg2);
    void         setExtensionHeader(bool flag, uint16_t length);
    uint16_t     getExtensionHeaderSize();
    virtual void doSpecialHandling(RtpPacket* pkt) = 0;

protected:
    virtual void handleFrame(AVFrame* frame) = 0;
    void         sendRtpPacket(RtpPacket* packet);
    void         sendRtcpPacket(RtcpPacket* packet);
    void         start(uint32_t ms);
    void         stop();

private:
    static void timeoutCallback(void*);

protected:
    UsageEnvironment*  mEnv;
    MediaSource*       mMediaSource;
    SendPacketCallback mSendPacketCallback;
    void*              mArg1;
    void*              mArg2;

    uint8_t  mCsrcLen;
    uint8_t  mExtension;
    uint8_t  mPadding;
    uint8_t  mVersion;
    uint8_t  mPayloadType;
    uint8_t  mMarker;
    uint16_t mSeq;
    uint32_t mTimestamp;
    uint32_t mSSRC;
    uint16_t mExtraHeaderSize;

private:
    TimerEvent* mTimerEvent;
    TaskToken   mTaskId;
};
