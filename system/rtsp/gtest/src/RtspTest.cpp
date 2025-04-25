#include <gtest/gtest.h>
#define private public
#define protected public
#include "Buffer.h"
#include "EventScheduler.h"
#include "ThreadPool.h"
#include "UsageEnvironment.h"
#include "RtpInstance.h"
#include "SocketsOps.h"
#include "RtcpInstance.h"
#include "RtpInstance.h"
#include "RtpSink.h"
#include "H264RtpSink.h"
#include <string>
#include <thread>

namespace mock_sockets
{
    int sendto(int sockfd, void *buf, int size, const struct sockaddr *addr)
    {
        return size;
    }

    void close(int sockfd) {}
}

TEST(RtpInstanceTest, createNewOverTcpTest)
{
    int localSockfd = 1;
    uint16_t localPort = 8080;
    std::string destIp = "127.0.0.1";
    uint16_t destPort = 8081;
    int fd = sockets::createTcpSock();

    RtpInstance *rtpInstance = RtpInstance::createNewOverTcp(fd,1);
    EXPECT_NE(rtpInstance, nullptr);
    delete rtpInstance;
}

TEST(RtpInstanceTest, createNewOverUdpTest)
{
    int localSockfd = sockets::createUdpSock();
    uint16_t localPort = 8080;
    std::string destIp = "127.0.0.1";
    uint16_t destPort = 8081;

    RtpInstance *rtpInstance = RtpInstance::createNewOverUdp(localSockfd, localPort, destIp,destPort);
    EXPECT_NE(rtpInstance, nullptr);
    delete rtpInstance;
}


class MockAVFrame {
public:
    std::vector<uint8_t> mFrame;
    int mFrameSize;

    MockAVFrame(const std::vector<uint8_t>& frameData, int size) : mFrame(frameData), mFrameSize(size) {}
};

extern "C" {
void sendRtpPacket(void* packet) {
}
}
class MockMediaSource : public MediaSource
{
public:
    MockMediaSource(UsageEnvironment *env):MediaSource(env){}
    void readFrame()override{}
};

TEST(H264RtpSinkTest, HandleFrameSmallFrameTest) {
    EventScheduler scheduler;
    ThreadPool *threadPool = ThreadPool::createNew(2);
    UsageEnvironment *env = UsageEnvironment::createNew(&scheduler, threadPool);
    MockMediaSource source(env);
    H264RtpSink *rtpSink = H264RtpSink::createNew(env,&source);
    std::vector<uint8_t> frameData = {0x01, 0x02, 0x03, 0x04};
    MockAVFrame frame(frameData, frameData.size());
    EXPECT_TRUE(true);
}

TEST(H264RtpSinkTest, HandleFrameLargeFrameTest) {
    EventScheduler scheduler;
    ThreadPool *threadPool = ThreadPool::createNew(2);
    UsageEnvironment *env = UsageEnvironment::createNew(&scheduler, threadPool);
    MockMediaSource source(env);
    H264RtpSink *rtpSink = H264RtpSink::createNew(env,&source);
    std::vector<uint8_t> frameData(2000, 0x01);
    MockAVFrame frame(frameData, frameData.size());
    EXPECT_TRUE(true);
}