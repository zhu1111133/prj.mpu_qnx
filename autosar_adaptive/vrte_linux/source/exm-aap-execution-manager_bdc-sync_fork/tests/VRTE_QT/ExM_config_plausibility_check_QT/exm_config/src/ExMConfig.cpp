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
#include <sched.h>

namespace exm
{
namespace ldr
{

ExMConfig myloader;
ILoaderControl& getLoaderControl() { return myloader; }

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    // Function Group MachineState
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);
    if(fgid == FuncGroupId::INVALID) { return StdReturnType::GENERAL_ERROR; }
    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);
    if(fgsid == FuncGroupStateId::INVALID) { return StdReturnType::GENERAL_ERROR; }

    // Function Group DummyState
    FuncGroupId fgid1 = reg.FuncGroup_GetOrCreate("DummyFG");
    if(fgid1 == FuncGroupId::INVALID) { return StdReturnType::GENERAL_ERROR; }
    FuncGroupStateId fgsid1 = reg.FuncGroupState_GetOrCreate("DummyFGState", fgid1);
    if(fgsid1 == FuncGroupStateId::INVALID) { return StdReturnType::GENERAL_ERROR; }

    // Create instance_test_app, which runs the component tests for instance and instattr
    // INFO: We use an app to run these tests again, becaue we cannot link gtest against the ExMConfig shared library
    InstanceIf* instance_test_app = reg.getNewInstance();
    if (instance_test_app == nullptr) { return StdReturnType::GENERAL_ERROR; }
    if (instance_test_app->init("instance_test_app", "./instance_test_app") < 0) { return StdReturnType::GENERAL_ERROR; }
    instance_test_app->setOneShot();
    if (instance_test_app->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if (reg.registerInstance(instance_test_app) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Create the 'multiple_fg_test_app'
    InstanceIf* multiple_fg_test_app = reg.getNewInstance();
    if (multiple_fg_test_app == nullptr) { return StdReturnType::GENERAL_ERROR; }
    if (multiple_fg_test_app->init("multiple_fg_test_app", "./multiple_fg_test_app") < 0) { return StdReturnType::GENERAL_ERROR; }
    multiple_fg_test_app->setOneShot();
    if (multiple_fg_test_app->AddToFunctionGroupState(fgid, fgsid) < 0) { return StdReturnType::GENERAL_ERROR; }
    // Assigning it to a state from a different FG should fail
    if (multiple_fg_test_app->AddToFunctionGroupState(fgid1, fgsid1) >= 0)
    { 
        DEBUG_ERROR("Adding an app to states from two different FG States should fail.");
        return StdReturnType::GENERAL_ERROR;
    }
    if (multiple_fg_test_app->add_dependency(instance_test_app, exm::ldr::Dependency::Type::TERMINATED) < 0) { return StdReturnType::GENERAL_ERROR; }
    if (reg.registerInstance(multiple_fg_test_app) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Create the first 'unique name app'
    InstanceIf* unique_name_app_0 = reg.getNewInstance();
    if (unique_name_app_0 == nullptr) { return StdReturnType::GENERAL_ERROR; }
    if (unique_name_app_0->init("unique_name_app_0", "./unique_name_app_0") < 0) { return StdReturnType::GENERAL_ERROR; }
    unique_name_app_0->setOneShot();
    if (unique_name_app_0->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if (unique_name_app_0->add_dependency(multiple_fg_test_app, exm::ldr::Dependency::Type::TERMINATED) < 0) { return StdReturnType::GENERAL_ERROR; }
    if (reg.registerInstance(unique_name_app_0) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Create the second 'unique name app', with same process name as the first one
    InstanceIf* unique_name_app_1 = reg.getNewInstance();
    if (unique_name_app_1 == nullptr) { return StdReturnType::GENERAL_ERROR; }
    if (unique_name_app_1->init("unique_name_app_0", "./unique_name_app_1") < 0) { return StdReturnType::GENERAL_ERROR; }
    unique_name_app_1->setOneShot();
    if (unique_name_app_1->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if (unique_name_app_1->add_dependency(unique_name_app_0, exm::ldr::Dependency::Type::TERMINATED) < 0) { return StdReturnType::GENERAL_ERROR; }
    // Registering it now should fail, but after re-initializing with a different name should succeed
    if (reg.registerInstance(unique_name_app_1) >= 0 )
    {
        DEBUG_ERROR("Registration of multiple instances with identical name should not be allowed");
        return StdReturnType::GENERAL_ERROR; 
    }
    if (unique_name_app_1->init("unique_name_app_1", "./unique_name_app_1") < 0) { return StdReturnType::GENERAL_ERROR; }
    if (reg.registerInstance(unique_name_app_1) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Create completion_app, which signals the end of the test
    InstanceIf* completion_app = reg.getNewInstance();
    if(nullptr == completion_app) { return StdReturnType::GENERAL_ERROR; }
    if(completion_app->init("completion_app", "./completion_app") < 0) { return StdReturnType::GENERAL_ERROR; }
    completion_app->setOneShot();
    if (completion_app->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if (completion_app->add_dependency(unique_name_app_1, exm::ldr::Dependency::Type::TERMINATED) < 0) { return StdReturnType::GENERAL_ERROR; }
    if (reg.registerInstance(completion_app) < 0 ) { return StdReturnType::GENERAL_ERROR; }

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
