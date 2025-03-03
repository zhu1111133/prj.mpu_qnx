#include <iostream>

#include <stdio.h>
#include "UsageEnvironment.h"
#include "ThreadPool.h"
#include "EventScheduler.h"
#include "Event.h"
#include "RtspServer.h"
#include "MediaSession.h"
#include "InetAddress.h"
#include "H264FileMediaSource.h"
#include "H264RtpSink.h"

int main(int argc, char* argv[])
{
    if(argc !=  2)
    {
        std::cout<<"Usage: "<<argv[0]<<" <rtsp url>"<<std::endl;
        return -1;
    }
    std::cout << "This feature is yet to be developed\n";

    return 0;
}