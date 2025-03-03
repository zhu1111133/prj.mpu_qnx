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

using namespace ara::log;

#define MQ_APP_NAME   "/radar" /* unique identifier */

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

    act.sa_handler = &stop_act;
    sigaction(SIGTERM, &act, NULL);

    radar::RadarActivity actRadar(m_logPrefix);
    actRadar.init();

    /**
     * this is a temporary solution because all tests would have to be modified in the same PR otherwise
     * remove once all tests are modified and leave only the code from the EVENT_DRIVEN branch
     */
#ifdef EVENT_DRIVEN
    while(!actRadar.shouldQuit())
    {
        actRadar.act();
    }
#else
    while (!stop_application) {
        actRadar.act();
        // sleep
        std::this_thread::sleep_for(std::chrono::milliseconds(loopInterval));
    }
#endif
    actRadar.deinit();
}

int main()
{
    // Initialize for Logger(main radar)
    ara::core::Initialize();
    Logger* m_pLogger = &(CreateLogger("RADAR", "radar's main function", LogLevel::kVerbose));

    m_logPrefix = "[sample_radar]";

    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("Ok, let's produce some radar data...");

	// initialize runtime and connect to arapipcd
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
