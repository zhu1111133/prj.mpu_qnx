//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/com/types.h"
#include "radar_activity.h"

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <chrono>
#include <csignal>
#include <cstring>
#include <stdlib.h>
#include <string.h>
#include <thread>
#include <atomic>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace ara::log;

#define MQ_APP_NAME  "/radar" /* unique identifier */

const int loopInterval = 1000;  //loop interval

std::atomic_bool stop_application(false);

ara::core::String m_logPrefix;

void stop_act(int _signal)
{
    if (_signal == SIGTERM) {
        stop_application = true;
    }
}

void ThreadAct1()
{
    // Unblock signals for this thread only
    struct sigaction act;
    std::memset(&act, 0, sizeof act);
    bool StopAct = true;

    act.sa_handler = &stop_act;
    sigaction(SIGTERM, &act, NULL);

    radar::RadarActivity actRadar(m_logPrefix);
    actRadar.init();

    while (!stop_application && StopAct) {
        StopAct = actRadar.act();
        // sleep
        std::this_thread::sleep_for(std::chrono::milliseconds(loopInterval));
    }
}

int main()
{
    // Initialize for Logger(main radar)
    ara::core::Initialize();
    Logger* m_pLogger = &(CreateLogger("RADAR", "radar's main function", LogLevel::kVerbose));
    m_logPrefix = "[sample_radar]";

    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("Ok, let's produce some radar data...");

	// initialize runtime and connect to RouDi
	ara::Runtime::GetInstance(MQ_APP_NAME);

    std::thread act1(ThreadAct1);
    if(act1.joinable()){
        act1.join();
    }

    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("done.");
    ara::core::Deinitialize();
    return 0;
}
