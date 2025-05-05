#include <iostream>

#include <stdio.h>
#include "UsageEnvironment.h"
#include "ThreadPool.h"
#include "EventScheduler.h"
#include "Event.h"
#include "RtspServer.h"
#include "MediaSession.h"
#include "InetAddress.h"
#include "H264RtpSink.h"
#include "RtspClient.h"

int main(int argc, char* argv[])
{
    if(argc !=  2)
    {
        std::cout<<"Usage: "<<argv[0]<<" <rtsp url>"<<std::endl;
        return -1;
    }
    EventScheduler* scheduler = EventScheduler::createNew();
    ThreadPool* threadPool = ThreadPool::createNew(2);
    UsageEnvironment* env = UsageEnvironment::createNew(scheduler, threadPool);
    RtspClient * client = RtspClient::createNew(argv[1],env);
    client->openConnection();
    return 0;
}