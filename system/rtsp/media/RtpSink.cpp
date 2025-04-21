#include <arpa/inet.h>

#include "RtpSink.h"
#include <stdio.h>

RtpSink::RtpSink(UsageEnvironment* env, MediaSource* mediaSource, int payloadType)
    : mMediaSource(mediaSource)
    , mSendPacketCallback(nullptr)
    , mEnv(env)
    , mCsrcLen(0)
    , mExtension(0)
    , mPadding(0)
    , mVersion(RTP_VERSION)
    , mPayloadType(payloadType)
    , mMarker(0)
    , mSeq(0)
    , mTimestamp(0)
    , mTaskId(0)
    , mExtraHeaderSize(0)
{
    LOG_DEBUG("RtpSink::RtpSink %p", this);
    mTimerEvent = TimerEvent::createNew(this);
    mTimerEvent->setTimeoutCallback(timeoutCallback);

    mSSRC = rand();
}

RtpSink::~RtpSink()
{
    mEnv->scheduler()->removeScheduleTask(mTaskId);
    delete mTimerEvent;
}

void RtpSink::setSendFrameCallback(SendPacketCallback cb, void* arg1, void* arg2)
{
    mSendPacketCallback = cb;
    mArg1               = arg1;
    mArg2               = arg2;
}

void RtpSink::setExtensionHeader(bool flag, uint16_t length)
{
    mExtension       = (uint8_t)flag;
    mExtraHeaderSize = length;
}
uint16_t RtpSink::getExtensionHeaderSize()
{
    return mExtraHeaderSize;
}

void RtpSink::sendRtpPacket(RtpPacket* packet)
{
    RtpHeader* rtpHead   = packet->mRtpHeader;
    rtpHead->csrcLen     = mCsrcLen;
    rtpHead->extension   = mExtension;
    rtpHead->padding     = mPadding;
    rtpHead->version     = mVersion;
    rtpHead->payloadType = mPayloadType;
    rtpHead->marker      = mMarker;
    rtpHead->seq         = htons(mSeq);
    rtpHead->timestamp   = htonl(mTimestamp);
    rtpHead->ssrc        = htonl(mSSRC);
    doSpecialHandling(packet);
    packet->increaseRtpSize(RTP_HEADER_SIZE + mExtraHeaderSize);

    if (mSendPacketCallback)
    {
        mSendPacketCallback(mArg1, mArg2, packet);
    }
}

void RtpSink::sendRtcpPacket(RtcpPacket* packet)
{
}

void RtpSink::timeoutCallback(void* arg)
{
    RtpSink* rtpSink = (RtpSink*)arg;
    AVFrame* frame   = rtpSink->mMediaSource->getFrame();
    if (!frame)
    {
        return;
    }
    rtpSink->handleFrame(frame);
    rtpSink->mMediaSource->putFrame(frame);
}

void RtpSink::start(uint32_t ms)
{
    LOG_DEBUG("RtpSink::start %d ", ms);
    mTaskId = mEnv->scheduler()->addScheduleTask(mTimerEvent, ms);
}

void RtpSink::stop()
{
    mEnv->scheduler()->removeScheduleTask(mTaskId);
}
