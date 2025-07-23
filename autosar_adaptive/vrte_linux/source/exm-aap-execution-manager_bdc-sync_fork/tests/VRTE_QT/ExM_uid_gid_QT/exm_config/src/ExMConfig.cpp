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
#include "ldr/Loader.hpp"

#include "testconfig.hpp"

namespace exm {
namespace ldr {

ExMConfig myloader;
ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{

    // Create Function Group MachineState with STARTUP
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);

    if(fgid == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgsid_Startup = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);
    if(fgsid_Startup == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    // Create Instance InsUID_GID_ByName for verifying the setCredentialsByName() function by user name and group name
    // setCredentialsByName() will look up the uid from /etc/passwd based on the user name and look up the gid from
    // /etc/group based on the group name and set the credentials accordingly.
    InstanceIf* InsUID_GID_ByName = reg.getNewInstance();
    if ( nullptr == InsUID_GID_ByName ) { return StdReturnType::GENERAL_ERROR; }
    if ( InsUID_GID_ByName->init("UID_GID_BY_NAME", "./UID_GID_BY_NAME") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( InsUID_GID_ByName->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    InsUID_GID_ByName->setTimeout(500, 1000);
    const char * const userName = "eve";
    const char * const userGroup = "eves_group";
#ifdef __QNX__
    if ( InsUID_GID_ByName->setCredentialsByName(userName, userGroup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
#else
    // Workaround: set credentials by uid and gid in Linux since setting credentials by user name
    // and group name currently does not work
    // TODO: add the user name and group name in the Linux VM and remove the workaround
    InsUID_GID_ByName->setCredentials(APPLICATION_UID, APPLICATION_GID); //uid = 1000, gid = 100
#endif
    if ( InsUID_GID_ByName->arguments.add_arg(userName) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( InsUID_GID_ByName->arguments.add_arg(userGroup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    InsUID_GID_ByName->reportsProcessState(true);
    InsUID_GID_ByName->setOneShot();


    //////////////////////////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////////////////////////
    // Create Instance InsUID_GID for verifying the setCredentials() function by UID and GID
    InstanceIf* InsUID_GID = reg.getNewInstance();
    if ( nullptr == InsUID_GID ) { return StdReturnType::GENERAL_ERROR; }
    if ( InsUID_GID->init("UID_GID", "./UID_GID") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( InsUID_GID->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    InsUID_GID->add_dependency(InsUID_GID_ByName, Dependency::Type::TERMINATED);
    InsUID_GID->setTimeout(500, 1000);
    InsUID_GID->setCredentials(APPLICATION_UID, APPLICATION_GID); //uid = 1000, gid = 1000
    InsUID_GID->reportsProcessState(true);
    InsUID_GID->setOneShot();


    //////////////////////////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////////////////////////
    // Test app, which will not run if any of the above tests failed.
    InstanceIf* completionTestApp = reg.getNewInstance();
    if (completionTestApp->init("UID_GID_terminator", "./UID_GID_terminator") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if ( completionTestApp->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    completionTestApp->reportsProcessState(true);
    completionTestApp->setOneShot();
    if (completionTestApp->add_dependency(InsUID_GID_ByName, Dependency::Type::TERMINATED) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (reg.registerInstance(completionTestApp) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if ( reg.registerInstance(InsUID_GID) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(InsUID_GID_ByName) < 0 ) { return StdReturnType::GENERAL_ERROR; }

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
