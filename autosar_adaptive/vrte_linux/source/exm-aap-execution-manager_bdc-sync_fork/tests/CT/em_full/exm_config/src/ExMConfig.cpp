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

#include "../../Test_Config.hpp"
#include "ldr/Loader.hpp"
#include "log/Debug.hpp"

exm::testing::Config MfeConfig;

namespace exm {

namespace testing {

const ScheduleParameters SchedulingPolicyNegative_p         = { -5,                 10 };
const ScheduleParameters SchedulingPolicyTooHigh_p          = { 999,                10 };
const ScheduleParameters SchedulingFIFO_PrioNegative_p      = { SCHED_FIFO,         -10};
const ScheduleParameters SchedulingFIFO_PrioMinMINUSOne_p   = { SCHED_FIFO,         sched_get_priority_min(SCHED_FIFO) - 1};
const ScheduleParameters SchedulingFIFO_PrioMin_p           = { SCHED_FIFO,         sched_get_priority_min(SCHED_FIFO)};
const ScheduleParameters SchedulingFIFO_PrioMax_p           = { SCHED_FIFO,         sched_get_priority_max(SCHED_FIFO)};
const ScheduleParameters SchedulingFIFO_PrioMaxPLUSone_p    = { SCHED_FIFO,         sched_get_priority_max(SCHED_FIFO) + 1};
const ScheduleParameters SchedulingRR_PrioNegative_p        = { SCHED_RR,           -10};
const ScheduleParameters SchedulingRR_PrioMinMINUSOne_p     = { SCHED_RR,           sched_get_priority_min(SCHED_RR) - 1};
const ScheduleParameters SchedulingRR_PrioMin_p             = { SCHED_RR,           sched_get_priority_min(SCHED_RR)};
const ScheduleParameters SchedulingRR_PrioMax_p             = { SCHED_RR,           sched_get_priority_max(SCHED_RR)};
const ScheduleParameters SchedulingRR_PrioMaxPLUSone_p      = { SCHED_RR,           sched_get_priority_max(SCHED_RR) + 1};
const ScheduleParameters SchedulingOTHER_PrioNegative_p     = { SCHED_OTHER,        -10};
const ScheduleParameters SchedulingOTHER_PrioMinMINUSOne_p  = { SCHED_OTHER,        sched_get_priority_min(SCHED_OTHER) - 1};
const ScheduleParameters SchedulingOTHER_PrioMin_p          = { SCHED_OTHER,        sched_get_priority_min(SCHED_OTHER) };
const ScheduleParameters SchedulingOTHER_PrioMax_p          = { SCHED_OTHER,        sched_get_priority_max(SCHED_OTHER) };
const ScheduleParameters SchedulingOTHER_PrioMaxPLUSone_p   = { SCHED_OTHER,        sched_get_priority_max(SCHED_OTHER) + 1 };
const ScheduleParameters SchedulingBADReturntype_p          = { 12,                 34 };
const ScheduleParameters SchedulingNOTAPPLICABLE_p          = { 45,                 67 };

}


namespace ldr {

ExMConfig myloader;
ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    switch(MfeConfig)
    {
        case exm::testing::Config::DoNothing:
        case exm::testing::Config::EmptyInstall:
        default:
            break;
        case exm::testing::Config::BasicInstall:
        {
            // Create Function Group MachineState with STARTUP
            FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);

            if(fgid == FuncGroupId::INVALID)
                return StdReturnType::GENERAL_ERROR;

            FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);

            if(fgsid == FuncGroupStateId::INVALID)
                return StdReturnType::GENERAL_ERROR;

            InstanceIf* InstanceSM = reg.getNewInstance();

            if(nullptr == InstanceSM) { DEBUG_ERROR( "InstanceSM: Could not get new instance!\n" ); return StdReturnType::GENERAL_ERROR; }
            if(InstanceSM->init("InstanceSM", "./HelloInit") < 0){ DEBUG_ERROR("InstanceSM: Could not init instance\n"); return StdReturnType::GENERAL_ERROR; }

            // Setting appRole as SM
            InstanceSM->setRoleAsSM();
            InstanceSM->reportsProcessState(true);
            if(reg.registerInstance(InstanceSM)<0) {DEBUG_ERROR("InstanceSM: Could not register instance \n"); return StdReturnType::GENERAL_ERROR;}
        }
        break;
            case exm::testing::Config::StateNotAvailable:
        {
            // Create FG MachineState and populate it with the "SomeOther" state
            FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);
            if (fgid == FuncGroupId::INVALID)
                return StdReturnType::GENERAL_ERROR;

            FuncGroupStateId fgsid =reg.FuncGroupState_GetOrCreate("SomeOther",fgid);
            if(fgsid == FuncGroupStateId::INVALID)
                return StdReturnType::GENERAL_ERROR;

        }
        break;
            case exm::testing::Config::GroupNotAvailable:
        {
            // Create FG "SomeOther" and populate it with the "Startup" state
             FuncGroupId fgid = reg.FuncGroup_GetOrCreate("SomeOther");
             if (fgid == FuncGroupId::INVALID)
                 return StdReturnType::GENERAL_ERROR;

             FuncGroupStateId fgsid =reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP,fgid);
             if(fgsid == FuncGroupStateId::INVALID)
                 return StdReturnType::GENERAL_ERROR;
        }
        break;
            case exm::testing::Config::SchedulingPolicyNegative:
            case exm::testing::Config::SchedulingPolicyTooHigh:
            case exm::testing::Config::SchedulingFIFO_PrioNegative:
            case exm::testing::Config::SchedulingFIFO_PrioMinMINUSOne:
            case exm::testing::Config::SchedulingFIFO_PrioMin:
            case exm::testing::Config::SchedulingFIFO_PrioMax:
            case exm::testing::Config::SchedulingFIFO_PrioMaxPLUSone:
            case exm::testing::Config::SchedulingRR_PrioNegative:
            case exm::testing::Config::SchedulingRR_PrioMinMINUSOne:
            case exm::testing::Config::SchedulingRR_PrioMin:
            case exm::testing::Config::SchedulingRR_PrioMax:
            case exm::testing::Config::SchedulingRR_PrioMaxPLUSone:
            case exm::testing::Config::SchedulingOTHER_PrioNegative:
            case exm::testing::Config::SchedulingOTHER_PrioMinMINUSOne:
            case exm::testing::Config::SchedulingOTHER_PrioMin:
            case exm::testing::Config::SchedulingOTHER_PrioMax:
            case exm::testing::Config::SchedulingOTHER_PrioMaxPLUSone:
            case exm::testing::Config::SchedulingBADReturntype:
            case exm::testing::Config::SchedulingNOTAPPLICABLE:
            case exm::testing::Config::NoStateManager:
        {
            // Create FG "MachineState" and populate it with the "Startup" state
             FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);
             if( fgid == FuncGroupId::INVALID)
                 return StdReturnType::GENERAL_ERROR;

             FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP,fgid);
             if(fgsid == FuncGroupStateId::INVALID)
                 return StdReturnType::GENERAL_ERROR;
        }
        break;
            case exm::testing::Config::TwoStateManagers:
        {
            // Create FG "MachineState" and populate it with the "Startup" state
            FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);
            if( fgid == FuncGroupId::INVALID)
                return StdReturnType::GENERAL_ERROR;

            FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP,fgid);
            if(fgsid == FuncGroupStateId::INVALID)
                return StdReturnType::GENERAL_ERROR;

            InstanceIf* InstanceSM = reg.getNewInstance();

            if(nullptr == InstanceSM) { DEBUG_ERROR( "InstanceSM: Could not get new instance!\n" ); return StdReturnType::GENERAL_ERROR; }
            if(InstanceSM->init("InstanceSM", "./HelloInit") < 0){ DEBUG_ERROR("InstanceSM: Could not init instance\n"); return StdReturnType::GENERAL_ERROR; }

            // Setting appRole as SM
            InstanceSM->setRoleAsSM();
            InstanceSM->reportsProcessState(true);
            if(reg.registerInstance(InstanceSM)<0) {DEBUG_ERROR("InstanceSM: Could not register instance \n"); return StdReturnType::GENERAL_ERROR;}

            InstanceIf* InstanceSM2 = reg.getNewInstance();

            if(nullptr == InstanceSM2) { DEBUG_ERROR( "InstanceSM2: Could not get new instance!\n" ); return StdReturnType::GENERAL_ERROR; }
            if(InstanceSM2->init("InstanceSM2", "./HelloInit") < 0){ DEBUG_ERROR("InstanceSM: Could not init instance\n"); return StdReturnType::GENERAL_ERROR; }

            // Setting appRole as SM
            InstanceSM2->setRoleAsSM();
            InstanceSM2->reportsProcessState(true);
            if(reg.registerInstance(InstanceSM2)<0) {DEBUG_ERROR("InstanceSM: Could not register instance \n"); return StdReturnType::GENERAL_ERROR;}
        }
        break;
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
    switch(MfeConfig)
    {
            case exm::testing::Config::SchedulingPolicyNegative:
            {
                sch_policy = exm::testing::SchedulingPolicyNegative_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingPolicyNegative_p.sch_priority;
                return StdReturnType::OK;
            }
            break;
            case exm::testing::Config::SchedulingPolicyTooHigh:
            {
                sch_policy = exm::testing::SchedulingPolicyTooHigh_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingPolicyTooHigh_p.sch_priority;
                return StdReturnType::OK;
            }
            break;
            case exm::testing::Config::SchedulingFIFO_PrioNegative:
            {
                sch_policy = exm::testing::SchedulingFIFO_PrioNegative_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingFIFO_PrioNegative_p.sch_priority;
                return StdReturnType::OK;
            }
            break;
            case exm::testing::Config::SchedulingFIFO_PrioMinMINUSOne:
            {
                sch_policy = exm::testing::SchedulingFIFO_PrioMinMINUSOne_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingFIFO_PrioMinMINUSOne_p.sch_priority;
                return StdReturnType::OK;
            }
            case exm::testing::Config::SchedulingFIFO_PrioMin:
            {
                sch_policy = exm::testing::SchedulingFIFO_PrioMin_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingFIFO_PrioMin_p.sch_priority;
                return StdReturnType::OK;
            }
            break;
            case exm::testing::Config::SchedulingFIFO_PrioMax:
            {
                sch_policy = exm::testing::SchedulingFIFO_PrioMax_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingFIFO_PrioMax_p.sch_priority;
                return StdReturnType::OK;
            }
            break;
            case exm::testing::Config::SchedulingFIFO_PrioMaxPLUSone:
            {
                sch_policy = exm::testing::SchedulingFIFO_PrioMaxPLUSone_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingFIFO_PrioMaxPLUSone_p.sch_priority;
                return StdReturnType::OK;
            }
            break;
            case exm::testing::Config::SchedulingRR_PrioNegative:
            {
                sch_policy = exm::testing::SchedulingRR_PrioNegative_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingRR_PrioNegative_p.sch_priority;
                return StdReturnType::OK;
            }
            break;
            case exm::testing::Config::SchedulingRR_PrioMinMINUSOne:
            {
                sch_policy = exm::testing::SchedulingRR_PrioMinMINUSOne_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingRR_PrioMinMINUSOne_p.sch_priority;
                return StdReturnType::OK;
            }
            case exm::testing::Config::SchedulingRR_PrioMin:
            {
                sch_policy = exm::testing::SchedulingRR_PrioMin_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingRR_PrioMin_p.sch_priority;
                return StdReturnType::OK;
            }
            break;
            case exm::testing::Config::SchedulingRR_PrioMax:
            {
                sch_policy = exm::testing::SchedulingRR_PrioMax_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingRR_PrioMax_p.sch_priority;
                return StdReturnType::OK;
            }
            break;
            case exm::testing::Config::SchedulingRR_PrioMaxPLUSone:
            {
                sch_policy = exm::testing::SchedulingRR_PrioMaxPLUSone_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingRR_PrioMaxPLUSone_p.sch_priority;
                return StdReturnType::OK;
            }
            break;
            case exm::testing::Config::SchedulingOTHER_PrioNegative:
            {
                sch_policy = exm::testing::SchedulingOTHER_PrioNegative_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingOTHER_PrioNegative_p.sch_priority;
                return StdReturnType::OK;
            }
            break;
            case exm::testing::Config::SchedulingOTHER_PrioMinMINUSOne:
            {
                sch_policy = exm::testing::SchedulingOTHER_PrioMinMINUSOne_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingOTHER_PrioMinMINUSOne_p.sch_priority;
                return StdReturnType::OK;
            }
            case exm::testing::Config::SchedulingOTHER_PrioMin:
            {
                sch_policy = exm::testing::SchedulingOTHER_PrioMin_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingOTHER_PrioMin_p.sch_priority;
                return StdReturnType::OK;
            }
            break;
            case exm::testing::Config::SchedulingOTHER_PrioMax:
            {
                sch_policy = exm::testing::SchedulingOTHER_PrioMax_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingOTHER_PrioMax_p.sch_priority;
                return StdReturnType::OK;
            }
            break;
            case exm::testing::Config::SchedulingOTHER_PrioMaxPLUSone:
            {
                sch_policy = exm::testing::SchedulingOTHER_PrioMaxPLUSone_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingOTHER_PrioMaxPLUSone_p.sch_priority;
                return StdReturnType::OK;
            }
            break;
            case exm::testing::Config::SchedulingBADReturntype:
            {
                sch_policy = exm::testing::SchedulingBADReturntype_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingBADReturntype_p.sch_priority;
                return StdReturnType::GENERAL_ERROR;
            }
            break;
            case exm::testing::Config::SchedulingNOTAPPLICABLE:
            default:
            {
                sch_policy = exm::testing::SchedulingNOTAPPLICABLE_p.sch_policy;
                sch_param.sched_priority = exm::testing::SchedulingNOTAPPLICABLE_p.sch_priority;
                return StdReturnType::NOT_APPLICABLE;
            }
            break;
    }

    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace */
} /* namespace */
