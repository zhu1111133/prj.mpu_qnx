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

#include "ldr/Loader.hpp"
#include "log/Debug.hpp"

#include <sys/syspage.h>

namespace exm
{
namespace ldr
{

ExMConfig myloader;
ILoaderControl& getLoaderControl() { return myloader; }

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    // Create Function Group MachineState with STARTUP
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);

    if (fgid == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);

    if (fgsid == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    // Configuration should throw an error of coremask is 0.
    InstanceIf* runmask_zero = reg.getNewInstance();
    if (StdReturnType::OK == runmask_zero->instattr.set_cpumask(0U))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // Check what happens if runmaks is nonzero, but valid only for a non-existing CPU.
    {
        InstanceIf* runmask_wrong = reg.getNewInstance();
        if (nullptr == runmask_wrong)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        // One bit too high is set, others are 0
        uint32_t const wrongCoreMask = utils::NumCores(utils::NumCores::MAX).ToMask();
        if (utils::NumCores().GetValue() < utils::NumCores::MAX)
        {
            if (StdReturnType::OK == runmask_zero->instattr.set_cpumask(wrongCoreMask))
            {
                return StdReturnType::GENERAL_ERROR;
            }
        }
    }

    // Create 2^n_cores -1 dummy applications to check the core affinity
    uint16_t numberOfProcesses = (1 << _syspage_ptr->num_cpu) - 1;
    DEBUG_INFO_F("CoreMaskConfig: Nr of processes: %d", numberOfProcesses);
    InstanceIf* lastInstance = nullptr;
    for (uint32_t count = 1; count <= numberOfProcesses; count++)
    {
        char instanceName[16] = { 0 };
        if (snprintf(instanceName, sizeof(instanceName), "runmask_%d", count) < 0)
        {
            DEBUG_ERROR("Creating instance name failed.");
            return StdReturnType::GENERAL_ERROR;
        }
        InstanceIf* runmask_check = reg.getNewInstance();
        if (nullptr == runmask_check)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (runmask_check->init(instanceName, "./runmask_check_basic") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (runmask_check->AddToFunctionGroupState(fgid, fgsid) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        char coremaskAsString[16] = { 0 };
        if (sprintf(coremaskAsString, "%d", count) < 0)
        {
            DEBUG_ERROR("Printing coremask failed.");
            return StdReturnType::GENERAL_ERROR;
        }
        if (runmask_check->arguments.add_arg(coremaskAsString) < 0)
        {
            DEBUG_ERROR("Could not add argument");
            return StdReturnType::GENERAL_ERROR;
        }
        if (lastInstance != nullptr)
        {
            if (runmask_check->add_dependency(lastInstance, Dependency::Type::TERMINATED) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
        }
        lastInstance = runmask_check;
        runmask_check->reportsProcessState(true);
        runmask_check->setOneShot();
        TRY(runmask_check->instattr.set_cpumask(count));
        if (reg.registerInstance(runmask_check) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
    }

    // Check the default runmask.
    // Expectation is that by default, processes can run on all cores.
    {
        InstanceIf* runmask_default = reg.getNewInstance();
        if (nullptr == runmask_default)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (runmask_default->init("runmask_default", "./runmask_check_basic") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (runmask_default->AddToFunctionGroupState(fgid, fgsid) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        // Works only for less then 32 processors.
        uint32_t defaultCoreMask = 0;
        for (uint32_t count = 0; count < _syspage_ptr->num_cpu; count++)
        {
            defaultCoreMask |= (1 << count);
        }
        char coremaskAsString[16] = { 0 };
        if (sprintf(coremaskAsString, "%d", defaultCoreMask) < 0)
        {
            DEBUG_ERROR("Printing coremask failed.");
            return StdReturnType::GENERAL_ERROR;
        }
        if (runmask_default->arguments.add_arg(coremaskAsString) < 0)
        {
            DEBUG_ERROR("Could not add argument");
            return StdReturnType::GENERAL_ERROR;
        }
        runmask_default->reportsProcessState(true);
        runmask_default->setOneShot();
        if (runmask_default->add_dependency(lastInstance, Dependency::Type::TERMINATED) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        lastInstance = runmask_default;
        if (reg.registerInstance(runmask_default) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
    }

    // Test app, which will not run if any of the above tests failed.
    InstanceIf* completionTestApp = reg.getNewInstance();
    if (completionTestApp->init("completion_test_app", "./completion_test_app") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (completionTestApp->AddToFunctionGroupState(fgid, fgsid) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    completionTestApp->reportsProcessState(true);
    completionTestApp->setOneShot();
    if (completionTestApp->add_dependency(lastInstance, Dependency::Type::TERMINATED) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (reg.registerInstance(completionTestApp) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ExMConfig::join() { return StdReturnType::OK; }

StdReturnType ExMConfig::cancel() { return StdReturnType::OK; }

StdReturnType ExMConfig::get_em_sched(Integer& sch_policy, sched_param& sch_param)
{
    // Scheduling policy of the EM
    (void)sch_policy;
    // Priority of the EM
    (void)sch_param;
    // Don't change the scheduling parameters for the EM
    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace */
} /* namespace */
