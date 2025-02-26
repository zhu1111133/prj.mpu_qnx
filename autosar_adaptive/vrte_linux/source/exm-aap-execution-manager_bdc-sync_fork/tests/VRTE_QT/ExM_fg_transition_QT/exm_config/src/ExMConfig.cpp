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
        // Create Function Group MachineState with STARTUP, RUNNING, SHUTDOWN
        FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);

        if(fgid == FuncGroupId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        FuncGroupStateId fgsidStartup = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);

        if(fgsidStartup == FuncGroupStateId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        FuncGroupStateId fgsidRunning = reg.FuncGroupState_GetOrCreate("Running", fgid);

        if(fgsidRunning == FuncGroupStateId::INVALID)
            return StdReturnType::GENERAL_ERROR;
        
        FuncGroupStateId fgsidShutdown = reg.FuncGroupState_GetOrCreate("Shutdown", fgid);

        if(fgsidShutdown == FuncGroupStateId::INVALID)
            return StdReturnType::GENERAL_ERROR;
        
        // Create SM instance
        InstanceIf* ExM_fg_transition_QT = reg.getNewInstance();
        if (nullptr == ExM_fg_transition_QT)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (ExM_fg_transition_QT->init("ExM_fg_transition_QT", "./ExM_fg_transition_QT") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        ExM_fg_transition_QT->setTimeout(1000, 1000);
        ExM_fg_transition_QT->setRoleAsSM();
        if (ExM_fg_transition_QT->AddToFunctionGroupState( fgid,
                fgsidStartup) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (ExM_fg_transition_QT->AddToFunctionGroupState(fgid,
                fgsidRunning) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (ExM_fg_transition_QT->AddToFunctionGroupState(fgid,
                fgsidShutdown) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (ExM_fg_transition_QT->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_fg_transition_QT:${LD_LIBRARY_PATH}") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        };
        ExM_fg_transition_QT->reportsProcessState(true);
        if (reg.registerInstance(ExM_fg_transition_QT) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }

        // Create application instance A
        InstanceIf* App_A = reg.getNewInstance();
        if (nullptr == App_A)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (App_A->init("App_A", "./App_A") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        App_A->setTimeout(1000, 1000);
        if (App_A->AddToFunctionGroupState(fgid,
                fgsidStartup) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (App_A->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_fg_transition_QT:${LD_LIBRARY_PATH}") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        };
        App_A->reportsProcessState(true);
        if (reg.registerInstance(App_A) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        // Create application instance B
        InstanceIf* App_B = reg.getNewInstance();
        if (nullptr == App_B)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (App_B->init("App_B", "./App_B") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        App_B->setTimeout(1000, 1000);
        if (App_B->AddToFunctionGroupState(fgid,
                fgsidRunning) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        if (App_B->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_fg_transition_QT:${LD_LIBRARY_PATH}") < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        };
        App_B->reportsProcessState(true);
        if (reg.registerInstance(App_B) < 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }
    }

    {
        // Create FG "CruiseControl" and populate it with states
        FuncGroupId fgid = reg.FuncGroup_GetOrCreate("CruiseControl");

        if(fgid == FuncGroupId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        FuncGroupStateId fgsidCity = reg.FuncGroupState_GetOrCreate("City", fgid);

        if(fgsidCity == FuncGroupStateId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        FuncGroupStateId fgsidHighway = reg.FuncGroupState_GetOrCreate("HighWay", fgid);

        if(fgsidHighway == FuncGroupStateId::INVALID)
            return StdReturnType::GENERAL_ERROR;

        //App instance C, reporting which runs in Highway State.
        InstanceIf* App_C = reg.getNewInstance();
            if (nullptr == App_C)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            if (App_C->init("App_C", "./App_C") < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            App_C->setTimeout(1000, 1000);
            if (App_C->AddToFunctionGroupState(fgid, fgsidHighway) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            if (App_C->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_fg_transition_QT:${LD_LIBRARY_PATH}") < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            };
            App_C->reportsProcessState(true);
            if (reg.registerInstance(App_C) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }

            //App instance D, reporting which runs in City State.
            InstanceIf* App_D = reg.getNewInstance();
            if (nullptr == App_D)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            if (App_D->init("App_D", "./App_D") < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            App_D->setTimeout(1000, 1000);
            if (App_D->AddToFunctionGroupState(fgid, fgsidCity) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            if (App_D->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_fg_transition_QT:${LD_LIBRARY_PATH}") < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            };
            App_D->reportsProcessState(true);
            if (reg.registerInstance(App_D) < 0)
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
