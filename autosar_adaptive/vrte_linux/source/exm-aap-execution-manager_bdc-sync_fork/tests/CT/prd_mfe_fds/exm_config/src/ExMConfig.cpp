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

#include <stdio.h>

#include "log/Debug.hpp"

#include "ExMConfig.hpp"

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
            InstanceIf* instance = reg.getNewInstance();
            if(nullptr == instance) { DEBUG_ERROR( "ExMConfig(): Could not get new instance!\n" ); return StdReturnType::GENERAL_ERROR; }
            if(instance->init("test_app", "./test_app") < 0){ DEBUG_ERROR("ExMConfig(): Could not init instance\n"); return StdReturnType::GENERAL_ERROR; }
            instance->reportsProcessState(false);
            if(reg.registerInstance(instance)<0) {DEBUG_ERROR("ExMConfig(): Could not register instance \n"); return StdReturnType::GENERAL_ERROR;}
        }

        {
            InstanceIf* instance = reg.getNewInstance();
            if(nullptr == instance) { DEBUG_ERROR( "ExMConfig(): Could not get new instance!\n" ); return StdReturnType::GENERAL_ERROR; }
            if(instance->init("test_app_1", "./test_app_1") < 0){ DEBUG_ERROR("ExMConfig(): Could not init instance\n"); return StdReturnType::GENERAL_ERROR; }
            if(instance->envars.add_env("MY_VAR=bar") < 0 ) { DEBUG_ERROR( "ExMConfig(): Added env var where not expected\n" ); return StdReturnType::GENERAL_ERROR; }
            instance->reportsProcessState(false);
            if(reg.registerInstance(instance)<0) {DEBUG_ERROR("ExMConfig(): Could not register instance \n"); return StdReturnType::GENERAL_ERROR;}
        }

        {
            InstanceIf* instance = reg.getNewInstance();
            if(nullptr == instance) { DEBUG_ERROR( "ExMConfig(): Could not get new instance!\n" ); return StdReturnType::GENERAL_ERROR; }
            if(instance->init("test_app_reporting", "./test_app_reporting") < 0){ DEBUG_ERROR("ExMConfig(): Could not init instance\n"); return StdReturnType::GENERAL_ERROR; }
            if(instance->arguments.add_arg("foobar") < 0 ) { DEBUG_ERROR( "ExMConfig(): Added argument where not expected\n" ); return StdReturnType::GENERAL_ERROR; }
            if(instance->envars.add_env("MY_VAR=barfoo") < 0 ) { DEBUG_ERROR( "ExMConfig(): Added env var where not expected\n" ); return StdReturnType::GENERAL_ERROR; }
            if(instance->envars.add_env("UR_VAR=hru") < 0 ) { DEBUG_ERROR( "ExMConfig(): Added env var where not expected\n" ); return StdReturnType::GENERAL_ERROR; }
            instance->reportsProcessState(true);
            if(reg.registerInstance(instance)<0) {DEBUG_ERROR("ExMConfig(): Could not register instance \n"); return StdReturnType::GENERAL_ERROR;}
        }

        {
            char instanceName[ldr::INSTANCE_NAME_SIZE];
            uint8_t N_OF_INST = 20;
            for(int i=0;i<N_OF_INST;i++)
            {
                sprintf(instanceName, "%s%d","test_app", i);
                InstanceIf* instance = reg.getNewInstance();
                if(nullptr == instance) { DEBUG_ERROR( "ExMConfig(): Could not get new instance!\n" ); return StdReturnType::GENERAL_ERROR; }
                instance->reportsProcessState(false);
                if(instance->init(instanceName, "./test_app") < 0){ DEBUG_ERROR("ExMConfig(): Could not init instance\n"); return StdReturnType::GENERAL_ERROR;}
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

} // namespace mfe
} // namespace exm
