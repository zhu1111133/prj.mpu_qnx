//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "fusion_activity.h"
#include "stdio.h"

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <chrono>
#include <cstring>
#include <future>
#include <signal.h>
#include <stdint.h>
#include <thread>

using namespace ara::log;

#define MQ_APP_NAME   "/fusion" /* unique identifier */

const int loopInterval = 1000;  //loop interval

bool stop_application = false;

ara::core::String m_logPrefix;

/**
 * @brief Handle signal to stop this application
 * @param signal [in] signal for Exit by SIGTERM
 */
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

    act.sa_handler = &stop_act;
    sigaction(SIGTERM, &act, NULL);

    fusion::FusionActivity actFusion(m_logPrefix);
    actFusion.init();
    actFusion.deinit();
    actFusion.init();

    while (!stop_application) {
        actFusion.act();
        // sleep
        std::this_thread::sleep_for(std::chrono::milliseconds(loopInterval));
    }
    actFusion.deinit();
}

int main(int, char*[])
{
    // Initialize for Logger(main fusion)
    ara::core::Initialize();
    Logger* Logger = &(CreateLogger("FUSION", "fusion's main function", LogLevel::kVerbose));

    m_logPrefix = "[sample_fusion]";

    char *application_name = getenv("APPLICATION_NAME");
    if (application_name == nullptr) {
        
        Logger->LogInfo() << m_logPrefix.c_str()
                        << std::string("application_name is NULLL");
    } else {
        
        Logger->LogInfo() << m_logPrefix.c_str()
                        << std::string("application_name=");
    }
 
    Logger->LogInfo() << m_logPrefix.c_str()
                         << std::string("Ok, let's start doing fancy stuff...");

	ara::Runtime::GetInstance(MQ_APP_NAME);

    std::thread act1(ThreadAct1);
    act1.join();
    Logger->LogInfo() << m_logPrefix.c_str()
                         << std::string("done.");

    return 0;
}
