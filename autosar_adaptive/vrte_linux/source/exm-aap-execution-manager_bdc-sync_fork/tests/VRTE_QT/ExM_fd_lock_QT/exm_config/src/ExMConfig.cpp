//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   ExMConfig.cpp
/// @brief  Definition of class MyLoader
//=============================================================================

#include "ExMConfig.hpp"

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <fcntl.h>

#include "gtest/gtest.h"
#include "ldr/Loader.hpp"
#include "log/Debug.hpp"
#include "utils/PrimaryConfig.hpp"
#include "utils/Mutex.hpp"

namespace exm {
namespace ldr {

ExMConfig myloader;
ILoaderControl& getLoaderControl()
{
    return myloader;
}

void* threadProc( void *test_guard)
{
    utils::IMutex  *test_guard_local = static_cast<utils::IMutex*>(test_guard);

    while(1)
    {
        test_guard_local->Lock();

        int fd = open("/etc/passwd", O_RDONLY);
        Integer flags = fcntl(fd, F_GETFD);
        if (flags < 0)
        {
           return nullptr;
        }

        flags |= FD_CLOEXEC; // PRQA S 3003 # This bitwise operation is documented and prescribed by the
                             // Posix standard

        if (fcntl(fd, F_SETFD, flags) < 0)
        {
            return nullptr;
        }

        test_guard_local->Unlock();
        if (fd == -1)
        {
            return nullptr;
        }
        usleep(100);

        test_guard_local->Lock();
        fd = close(fd);
        test_guard_local->Unlock();

        if (fd != 0)
        {
            return nullptr;
        }

    }
}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);
    if(fgid == FuncGroupId::INVALID) { return StdReturnType::GENERAL_ERROR; }
    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);
    if(fgsid == FuncGroupStateId::INVALID) { return StdReturnType::GENERAL_ERROR; }

    constexpr uint32_t max_processes = 40;
    InstanceIf* instanceArray[max_processes];
    char appName[max_processes][32] = { 0 };
    for (uint32_t i = 0; i < max_processes ; i++)
    {
        sprintf(appName[i], "app_%d", i);
        instanceArray[i] = reg.getNewInstance();
        if (nullptr == instanceArray[i]) { return StdReturnType::GENERAL_ERROR; }
        if (instanceArray[i]->init(appName[i], "./test_App") < 0) { return StdReturnType::GENERAL_ERROR; }
        instanceArray[i]->setTimeout(5000, 5000);
        instanceArray[i]->setOneShot();
        instanceArray[i]->arguments.add_arg(appName[i]);
        instanceArray[i]->reportsProcessState(true);
        if (i > 0)
        {
            if ( instanceArray[i]->add_dependency(instanceArray[i-1], Dependency::Type::TERMINATED) < 0 ) { return StdReturnType::GENERAL_ERROR; }
        }
        if ( instanceArray[i]->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
        if (reg.registerInstance(instanceArray[i]) < 0) { return StdReturnType::GENERAL_ERROR; }
    }

    //Getting mutex gurad
    utils::IMutex& test_guard = reg.getFdGuard();

    //Spawning a low priority thread
    pthread_t threadId;

    int ret = pthread_create(&threadId, NULL, &threadProc, static_cast<void*>(&test_guard));
    if(ret != 0)
    {
       return  StdReturnType::GENERAL_ERROR;
    }

    ret = pthread_setschedprio(threadId, 1);
    if(ret != 0)
    {
       return  StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ExMConfig::join()
{
    return StdReturnType::OK;
}

StdReturnType ExMConfig::cancel()
{
    return StdReturnType::OK;
}

StdReturnType ExMConfig::get_em_sched(Integer& sch_policy, sched_param& sch_param)
{
    // Scheduling policy of the EM
    (void) sch_policy;
    // Priority of the EM
    (void) sch_param;
    // Don't change the scheduling parameters for the EM
    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace */
} /* namespace */
