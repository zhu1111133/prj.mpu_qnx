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
/// @brief  Definition of class ExMConfig
//=============================================================================

#include "ExMConfig.hpp"

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>

#include "ldr/Loader.hpp"
#include "log/Debug.hpp"

namespace exm {
namespace ldr {

ExMConfig myloader;
ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    {
        // Create Function Group MachineState with STARTUP
        FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);

        if(fgid == FuncGroupId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        FuncGroupStateId fgsidStartup = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);

        if(fgsidStartup == FuncGroupStateId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        FuncGroupStateId fgsidRunning = reg.FuncGroupState_GetOrCreate("Running", fgid);

        if(fgsidRunning == FuncGroupStateId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        // Create SM instance
        InstanceIf* InstanceSM = reg.getNewInstance();
        if (nullptr == InstanceSM)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (InstanceSM->init("InstanceSM", "./func_group_tests") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        InstanceSM->setTimeout(1000, 1000);
        InstanceSM->setRoleAsSM();
        if (InstanceSM->AddToFunctionGroupState( fgid,
                fgsidStartup) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (InstanceSM->AddToFunctionGroupState(fgid,
                fgsidRunning) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        InstanceSM->reportsProcessState(true);
        if (reg.registerInstance(InstanceSM) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }

        // Create dummy application instance
        InstanceIf* dummy_app = reg.getNewInstance();
        if (nullptr == dummy_app)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (dummy_app->init("dummy_app", "./fg_test_app_reporting") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        dummy_app->setTimeout(1000, 1000);
        if (dummy_app->AddToFunctionGroupState(fgid,
                fgsidRunning) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (dummy_app->arguments.add_arg("somearg") < 0)
        {
            DEBUG_ERROR("Could not add argument");
            return StdReturnType::GENERAL_ERROR;
        }
        if (dummy_app->envars.add_env("key=val") < 0)
        {
            DEBUG_ERROR("Could not add env variable");
            return StdReturnType::GENERAL_ERROR;
        }
        dummy_app->reportsProcessState(true);
        if (reg.registerInstance(dummy_app) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
    }

    {
        // Create FG "CruiseControl" and populate it with states
        FuncGroupId fgid = reg.FuncGroup_GetOrCreate("CruiseControl");

        if(fgid == FuncGroupId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        FuncGroupStateId fgsidParking = reg.FuncGroupState_GetOrCreate("Parking", fgid);

        if(fgsidParking == FuncGroupStateId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        FuncGroupStateId fgsidHighway = reg.FuncGroupState_GetOrCreate("Highway", fgid);

        if(fgsidHighway == FuncGroupStateId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        //Dummy instance, reporting, persistent which runs in Parking State.
        {
            InstanceIf* dummy = reg.getNewInstance();
            if (nullptr == dummy)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            if (dummy->init("CC_dummy1", "./fg_test_app_reporting") < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            dummy->setTimeout(1000, 1000);
            if (dummy->AddToFunctionGroupState(fgid, fgsidParking) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            dummy->reportsProcessState(true);
            if (reg.registerInstance(dummy) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
        }
        //Dummy instance, reporting, persistent which runs in Parking State.
        {
            InstanceIf* dummy = reg.getNewInstance();
            if (nullptr == dummy)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            if (dummy->init("CC_dummy3", "./fg_test_app_reporting") < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            dummy->setTimeout(1000, 1000);
            if (dummy->AddToFunctionGroupState(fgid, fgsidHighway) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            dummy->reportsProcessState(true);
            if (reg.registerInstance(dummy) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
        }
        //Dummy instance, non reporting, one shot, which runs in Highway State.
        {
            InstanceIf* dummy = reg.getNewInstance();
            if (nullptr == dummy)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            if (dummy->init("CC_dummy4", "./fg_test_app_not_reporting") < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            dummy->setOneShot();
            dummy->reportsProcessState(false);
            if (dummy->AddToFunctionGroupState(fgid, fgsidHighway) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            if (reg.registerInstance(dummy) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
        }
    }

    // Create FG "Diagnostics" and populate it with states
    {
        FuncGroupId fgid = reg.FuncGroup_GetOrCreate("Diagnostics");

        if(fgid == FuncGroupId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        FuncGroupStateId fgsidWorkshop = reg.FuncGroupState_GetOrCreate("Workshop", fgid);

        if(fgsidWorkshop == FuncGroupStateId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        FuncGroupStateId fgsidIdle = reg.FuncGroupState_GetOrCreate("Idle", fgid);

        if(fgsidIdle == FuncGroupStateId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        //Dummy instance, non reporting, one shot, which runs in Workshop State.
        {
            InstanceIf* dummy = reg.getNewInstance();
            if (nullptr == dummy)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            if (dummy->init("DIA_dummy1", "./fg_test_app_not_reporting") < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            dummy->setOneShot();
            dummy->reportsProcessState(false);
            if (dummy->AddToFunctionGroupState(fgid, fgsidWorkshop) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            if (reg.registerInstance(dummy) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
        }
        //Dummy instance, reporting, periodic, which runs in Workshop State.
        {
            InstanceIf* dummy = reg.getNewInstance();
            if (nullptr == dummy)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            if (dummy->init("DIA_dummy2", "./fg_test_app_reporting") < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            dummy->setTimeout(1000, 1000);
            if (dummy->AddToFunctionGroupState(fgid, fgsidWorkshop) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            dummy->reportsProcessState(true);
            if (reg.registerInstance(dummy) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
        }
        //Dummy instance, reporting, periodic, which runs in Idle State.
        {
            InstanceIf* dummy = reg.getNewInstance();
            if (nullptr == dummy)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            if (dummy->init("DIA_dummy3", "./fg_test_app_reporting") < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            dummy->setTimeout(1000, 1000);
            if (dummy->AddToFunctionGroupState(fgid, fgsidIdle) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            dummy->reportsProcessState(true);
            if (reg.registerInstance(dummy) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
        }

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
