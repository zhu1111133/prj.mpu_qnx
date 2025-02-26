//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "main_fusion_common.hpp"

/**
 * @brief Handle signal to stop this application
 * @param signal [in] signal for Exit by SIGTERM
 */
void stop_act(int _signal)
{
    if (_signal == SIGTERM)
    {
        stop_application = true;
    }
}

void ThreadAct(uint32_t instanceId, ara::core::String logPrefix)
{
    // Unblock signals for this thread only
    struct sigaction act;
    std::memset(&act, 0, sizeof act);

    act.sa_handler = &stop_act;
    sigaction(SIGTERM, &act, NULL);

    fusion::FusionActivity actFusion(logPrefix, instanceId);
    actFusion.init();

    /**
     * this is a temporary solution because all tests would have to be modified in the same PR otherwise
     * remove once all tests are modified and leave only the code from the EVENT_DRIVEN branch
     */
#ifdef EVENT_DRIVEN
    while (!actFusion.shouldQuit())
    {
        actFusion.act();
    }
#else
    while (!stop_application)
    {
        actFusion.act();
        // sleep
        std::this_thread::sleep_for(std::chrono::milliseconds(loopInterval));
    }
#endif
    actFusion.deinit();
}

int run(int mainIndex, uint32_t instanceId1, uint32_t instanceId2, std::string appName)
{
    // Initialize for Logger(main fusion)
    ara::core::Initialize();
    Logger* logger = &(
        CreateLogger("FUSION", "fusion's main" + std::to_string(mainIndex) + " function", LogLevel::kVerbose));
    ara::core::String logPrefix1 = "[sample_fusion" + std::to_string(instanceId1) + "]";
    ara::core::String logPrefix2 = "[sample_fusion" + std::to_string(instanceId2) + "]";

    // initialize runtime and connect to arapipcd
    ara::Runtime::GetInstance(appName);

    logger->LogInfo() << logPrefix1 << "Ok, let's start doing fancy stuff...";
    std::thread act1(ThreadAct, instanceId1, logPrefix1);
    logger->LogInfo() << logPrefix2 << "Ok, let's start doing fancy stuff...";
    std::thread act2(ThreadAct, instanceId2, logPrefix2);
    act1.join();
    logger->LogInfo() << logPrefix1 << "done.";
    act2.join();
    logger->LogInfo() << logPrefix2 << "done.";
    ara::core::Deinitialize();
    return 0;
}