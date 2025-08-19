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
#include "Test_Config.hpp"

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>


#include "ldr/Loader.hpp"

namespace exm {
namespace ldr {

StdReturnType MyLoader::start(ILoaderRegistrar& reg)
{
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);
    if(fgid == FuncGroupId::INVALID) { return StdReturnType::GENERAL_ERROR; }
    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);
    if(fgsid == FuncGroupStateId::INVALID) { return StdReturnType::GENERAL_ERROR; }

    // Get the EXM's SecPol type name and write it to a file
    secpol_file_t* secpolFileHandler = secpol_open(NULL, 0);
    if(secpolFileHandler == nullptr)
    {
        printf("Failed to open a policy file\n");
        return StdReturnType::GENERAL_ERROR;
    }
    uint32_t exmSecPolTypeId = secpol_type_id();
    const char* exmSecPolTypeName = secpol_get_type_name(secpolFileHandler, exmSecPolTypeId);
    FILE* file = fopen("EXM_SecPol.txt", "w");
    if (fputs(exmSecPolTypeName, file) < 0) { return StdReturnType::GENERAL_ERROR; };
    if (fclose(file) < 0) { return StdReturnType::GENERAL_ERROR; };
    secpol_close(secpolFileHandler);
    
    // Process with policy secPolA_t
    InstanceIf* spawnTest = reg.getNewInstance();
    if ( nullptr == spawnTest ) { return StdReturnType::GENERAL_ERROR; }
    if ( spawnTest->init("spawn_test", "./exm_ability_spawn") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    TRY(spawnTest->set_qnx_secpol_type(SecPolA_t));
    if ( spawnTest->arguments.add_arg("EXM_ABILITY.spawn_test") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    spawnTest->reportsProcessState(true);
    spawnTest->setOneShot();
    if ( spawnTest->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(spawnTest) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Process with policy secPolB_t
    InstanceIf* noSpawnTest = reg.getNewInstance();
    if ( nullptr == noSpawnTest ) { return StdReturnType::GENERAL_ERROR; }
    if ( noSpawnTest->init("no_spawn_test", "./exm_ability_no_spawn") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( noSpawnTest->arguments.add_arg("EXM_ABILITY.no_spawn_test") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    TRY(noSpawnTest->set_qnx_secpol_type(SecPolB_t));
    noSpawnTest->reportsProcessState(true);
    noSpawnTest->setOneShot();
    if ( noSpawnTest->add_dependency(spawnTest, Dependency::Type::TERMINATED) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( noSpawnTest->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(noSpawnTest) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Process with no security policy set (shall use EXM's SecPol)
    InstanceIf* noSecPolTest  = reg.getNewInstance();
    if ( nullptr == noSecPolTest  ) { return StdReturnType::GENERAL_ERROR; }
    if ( noSecPolTest ->init("noSecPolTest", "./exm_ability_exmsecpol_spawn") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    noSecPolTest ->reportsProcessState(true);
    if( noSecPolTest->arguments.add_arg("EXM_ABILITY.no_secpol_test") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    noSecPolTest ->setOneShot();
    if ( noSecPolTest->add_dependency(noSpawnTest, Dependency::Type::TERMINATED) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( noSecPolTest->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(noSecPolTest ) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Dummy, shall run in the end only.
    InstanceIf* shutdown_dummy = reg.getNewInstance();
    if ( nullptr == shutdown_dummy ) { return StdReturnType::GENERAL_ERROR; }
    if ( shutdown_dummy->init("dummy", "./shutdown_app") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( shutdown_dummy->add_dependency(noSecPolTest, Dependency::Type::TERMINATED) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    shutdown_dummy->reportsProcessState(true);
    shutdown_dummy->setOneShot();
    if ( shutdown_dummy->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(shutdown_dummy) < 0 ) { return StdReturnType::GENERAL_ERROR; }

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

/*
utils::ISecurityPolicy* MyLoader::getISecurityPolicy() {
    return &secPolicy;
}
*/

} /* namespace */
} /* namespace */
