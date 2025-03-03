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
/// @file   MyLoader.cpp
/// @brief  Definition of class MyLoader
//=============================================================================

#include "ExMConfig.hpp"

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>


#include "ldr/Loader.hpp"

namespace exm {
namespace ldr {

MyLoader myloader;
ILoaderControl& getLoaderControl()
{
    return myloader;
}


// TODO: What do you think about this?
/// @brief The IF_THROW macro can be used to check an error condition,
/// and if it's true, it automatically returns that error. This is useful
/// for propagating errors outwards without all the verbosity.
#define IF_THROW(condition, retval)              \
    if (condition)                             \
    {                                            \
        return retval;                           \
    }                                            \


// TODO: What do you think about this?
/// @brief The TRY_IF_THROW macro can be used to execute a statement, check an error condition,
/// and if it's true, it automatically returns that error. This is useful
/// for propagating errors outwards without all the verbosity.
#define TRY_IF_THROW(statement, condition, retval)   \
    statement;                                     \
    if (condition)                                 \
    {                                                \
        return retval;                               \
    }                                                \


void setNewLib(char* new_ld_lib)
{
    char cwd[1024];

    char * env = getenv("LD_LIBRARY_PATH");
    static_cast<void>(!getcwd(cwd, 1024));

    sprintf(new_ld_lib, "LD_LIBRARY_PATH=%s:%s", cwd, env);
}

StdReturnType MyLoader::start(ILoaderRegistrar& reg)
{
    char new_ld_lib[1024];
    setNewLib(new_ld_lib);

    TRY_IF_THROW(
        FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG),
        fgid == FuncGroupId::INVALID,
        StdReturnType::GENERAL_ERROR
    );

    TRY_IF_THROW(
        FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid),
        fgsid == FuncGroupStateId::INVALID,
        StdReturnType::GENERAL_ERROR
    );

    TRY_IF_THROW(
        InstanceIf* spawnTest = reg.getNewInstance(),
        nullptr == spawnTest,
        StdReturnType::GENERAL_ERROR
    );

    IF_THROW(
        spawnTest->init("threadclient_test", "./exm_threadclient") < 0,
        StdReturnType::GENERAL_ERROR
    );

    IF_THROW(
        spawnTest->envars.add_env(new_ld_lib) < 0,
        StdReturnType::GENERAL_ERROR
    );

    IF_THROW(
        spawnTest->envars.add_env("EXM_PROC_THREAD_ATTRIBUTE_TestAttrSet={ \"namePrefix\" :\"threadNameSet\", \
                                    \"runmask\" :3, \"priority\" :1, \"stacksize\" :100000, \"policy\" :\"SCHED_FIFO\"}") < 0,
        StdReturnType::GENERAL_ERROR
    );

    IF_THROW(
        spawnTest->envars.add_env("EXM_PROC_THREAD_ATTRIBUTE_TestAttrName={ \"namePrefix\" :\"threadName0\"}") < 0,
        StdReturnType::GENERAL_ERROR
    );

    IF_THROW(
        spawnTest->envars.add_env("EXM_PROC_THREAD_ATTRIBUTE_TestAttrRunmask={ \"runmask\" :1}") < 0,
        StdReturnType::GENERAL_ERROR
    );

    IF_THROW(
        spawnTest->envars.add_env("EXM_PROC_THREAD_ATTRIBUTE_TestAttrPriority={ \"priority\" :1}") < 0,
        StdReturnType::GENERAL_ERROR
    );

    IF_THROW(
        spawnTest->envars.add_env("EXM_PROC_THREAD_ATTRIBUTE_TestAttrPolicy={ \"policy\" :\"SCHED_FIFO\"}") < 0,
        StdReturnType::GENERAL_ERROR
    );
    spawnTest->reportsProcessState(true);
    spawnTest->setOneShot();

    IF_THROW(
        spawnTest->AddToFunctionGroupState(fgid, fgsid) < 0,
        StdReturnType::GENERAL_ERROR
    );

    IF_THROW(
        reg.registerInstance(spawnTest) < 0,
        StdReturnType::GENERAL_ERROR
    );

    return StdReturnType::OK;
}

StdReturnType MyLoader::join()
{
    return StdReturnType::OK;
}

StdReturnType MyLoader::cancel()
{
    return StdReturnType::OK;
}

StdReturnType MyLoader::get_em_sched(Integer& sch_policy, sched_param& sch_param)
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
