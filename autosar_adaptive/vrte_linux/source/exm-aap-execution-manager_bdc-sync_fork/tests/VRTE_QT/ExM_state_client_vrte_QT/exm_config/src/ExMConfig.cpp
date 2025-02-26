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

        FuncGroupStateId fgsidShutdown = reg.FuncGroupState_GetOrCreate(FuncGroupState::SHUTDOWN, fgid);
        if(fgsidShutdown == FuncGroupStateId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        FuncGroupStateId fgsidRestart = reg.FuncGroupState_GetOrCreate(FuncGroupState::RESTART, fgid);
        if(fgsidRestart == FuncGroupStateId::INVALID)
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
        if (InstanceSM->init("InstanceSM", "./state_client_ifs") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        InstanceSM->setRoleAsSM();
        if (InstanceSM->AddToFunctionGroupState( fgid, fgsidStartup) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (InstanceSM->AddToFunctionGroupState( fgid, fgsidShutdown) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (InstanceSM->AddToFunctionGroupState( fgid, fgsidRestart) < 0)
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
        if (dummy_app->init("dummy_app", "./deamon_reporting") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (dummy_app->AddToFunctionGroupState(fgid,
                fgsidRunning) < 0)
        {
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
        InstanceIf* CC_dummy1 = reg.getNewInstance();
        if (nullptr == CC_dummy1)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (CC_dummy1->init("CC_dummy1", "./deamon_reporting") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (CC_dummy1->AddToFunctionGroupState(fgid, fgsidParking) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        CC_dummy1->reportsProcessState(true);
        if (reg.registerInstance(CC_dummy1) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }

        //Dummy instance, non reporting, one shot, which runs in Highway State.
        InstanceIf* CC_dummy2 = reg.getNewInstance();
        if (nullptr == CC_dummy2)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (CC_dummy2->init("CC_dummy2", "./state_client_ifs_one_shot_dummy") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (CC_dummy2->AddToFunctionGroupState(fgid, fgsidHighway) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        CC_dummy2->setOneShot();
        CC_dummy2->reportsProcessState(false);
        if (reg.registerInstance(CC_dummy2) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }

        //Dummy instance, reporting, persistent which runs in Highway State.
        InstanceIf* CC_dummy3 = reg.getNewInstance();
        if (nullptr == CC_dummy3)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (CC_dummy3->init("CC_dummy3", "./deamon_reporting") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (CC_dummy3->AddToFunctionGroupState(fgid, fgsidHighway) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if ( CC_dummy3->add_dependency(CC_dummy2, Dependency::Type::TERMINATED))
        {
             return StdReturnType::GENERAL_ERROR;
        }
        CC_dummy3->reportsProcessState(true);
        if (reg.registerInstance(CC_dummy3) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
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
        InstanceIf* DIA_dummy1 = reg.getNewInstance();
        if (nullptr == DIA_dummy1)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (DIA_dummy1->init("DIA_dummy1", "./state_client_ifs_one_shot_dummy") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (DIA_dummy1->AddToFunctionGroupState(fgid, fgsidWorkshop) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        DIA_dummy1->setOneShot();
        DIA_dummy1->reportsProcessState(false);
        if (reg.registerInstance(DIA_dummy1) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }

        //Dummy instance, reporting, periodic, which runs in Workshop State.
        InstanceIf* DIA_dummy2 = reg.getNewInstance();
        if (nullptr == DIA_dummy2)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (DIA_dummy2->init("DIA_dummy2", "./deamon_reporting") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (DIA_dummy2->AddToFunctionGroupState(fgid, fgsidWorkshop) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if ( DIA_dummy2->add_dependency(DIA_dummy1, Dependency::Type::TERMINATED))
        {
             return StdReturnType::GENERAL_ERROR;
        }
        DIA_dummy2->reportsProcessState(true);
        if (reg.registerInstance(DIA_dummy2) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }

        //Dummy instance, reporting, periodic, which runs in Idle State.
        InstanceIf* DIA_dummy3 = reg.getNewInstance();
        if (nullptr == DIA_dummy3)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (DIA_dummy3->init("DIA_dummy3", "./deamon_reporting") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (DIA_dummy3->AddToFunctionGroupState(fgid, fgsidIdle) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        DIA_dummy3->reportsProcessState(true);
        if (reg.registerInstance(DIA_dummy3) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
    }

    // Create FG "DefaultFunctionGroup" and populate it with state "Default"
    {
        FuncGroupId fgid = reg.FuncGroup_GetOrCreate("DefaultFunctionGroup");

        if (fgid == FuncGroupId::INVALID)
        {
            return StdReturnType::GENERAL_ERROR;
        }

        FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate("Default", fgid);

        if(fgsid == FuncGroupStateId::INVALID)
        {
            return StdReturnType::GENERAL_ERROR;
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
