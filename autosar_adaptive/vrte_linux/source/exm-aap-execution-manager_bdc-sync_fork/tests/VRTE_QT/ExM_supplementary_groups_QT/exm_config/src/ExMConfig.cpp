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
#include <string.h>

namespace exm
{
namespace ldr
{

ExMConfig myloader;
ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    // Create Function Group MachineState with STARTUP
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);
    if (fgid == FuncGroupId::INVALID)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);
    if (fgsid == FuncGroupStateId::INVALID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    gid_t exm_grp_list[N_EXM_GRP] = { LIST_OF_EXM_GRP };

    if (0 != setgid(EXM_GID))
    {
        printf("not able to call setgid()\n");
        return StdReturnType::GENERAL_ERROR;
    }
    if (0 != setuid(EXM_UID))
    {
        printf("not able to call setuid()\n");
        return StdReturnType::GENERAL_ERROR;
    }
    if (0 != setgroups(5, exm_grp_list))
    {
        printf("not able to call setgroups()\n");
        return StdReturnType::GENERAL_ERROR;
    }

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    InstanceIf* T_SUPPL_GROUP_UID_GID_BOB = reg.getNewInstance();
    if (nullptr == T_SUPPL_GROUP_UID_GID_BOB)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_BOB->init("T_SUPPL_GROUP_UID_GID_BOB", "./SUPPL_GROUP_EXEC") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_BOB->arguments.add_arg("T_SUPPL_GROUP_UID_GID_BOB.*") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_BOB->setCredentialsByName("bob", "bobs_group") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    T_SUPPL_GROUP_UID_GID_BOB->setTimeout(1000, 1000);
    T_SUPPL_GROUP_UID_GID_BOB->reportsProcessState(true);
    T_SUPPL_GROUP_UID_GID_BOB->setOneShot();

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    InstanceIf* T_SUPPL_GROUP_UID_GID_EVE = reg.getNewInstance();
    if (nullptr == T_SUPPL_GROUP_UID_GID_EVE)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_EVE->init("T_SUPPL_GROUP_UID_GID_EVE", "./SUPPL_GROUP_EXEC") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_EVE->arguments.add_arg("T_SUPPL_GROUP_UID_GID_EVE.*") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_EVE->setCredentialsByName("eve", "eves_group") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    T_SUPPL_GROUP_UID_GID_EVE->setTimeout(1000, 1000);
    T_SUPPL_GROUP_UID_GID_EVE->reportsProcessState(true);
    T_SUPPL_GROUP_UID_GID_EVE->setOneShot();

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    InstanceIf* T_SUPPL_GROUP_UID_GID_TED = reg.getNewInstance();
    if (nullptr == T_SUPPL_GROUP_UID_GID_TED)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_TED->init("T_SUPPL_GROUP_UID_GID_TED", "./SUPPL_GROUP_EXEC") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_TED->arguments.add_arg("T_SUPPL_GROUP_UID_GID_TED.*") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_TED->setCredentialsByName("ted", "groupG") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    T_SUPPL_GROUP_UID_GID_TED->setTimeout(1000, 1000);
    T_SUPPL_GROUP_UID_GID_TED->reportsProcessState(true);
    T_SUPPL_GROUP_UID_GID_TED->setOneShot();

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    InstanceIf* T_SUPPL_GROUP_UID_GID_ALICE = reg.getNewInstance();
    if (nullptr == T_SUPPL_GROUP_UID_GID_ALICE)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_ALICE->init("T_SUPPL_GROUP_UID_GID_ALICE", "./SUPPL_GROUP_EXEC") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_ALICE->arguments.add_arg("T_SUPPL_GROUP_UID_GID_ALICE.*") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_ALICE->setCredentialsByName("alice", "groupG") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    T_SUPPL_GROUP_UID_GID_ALICE->setTimeout(1000, 1000);
    T_SUPPL_GROUP_UID_GID_ALICE->reportsProcessState(true);
    T_SUPPL_GROUP_UID_GID_ALICE->setOneShot();

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    InstanceIf* T_SUPPL_GROUP_UID_GID = reg.getNewInstance();
    if (nullptr == T_SUPPL_GROUP_UID_GID)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID->init("T_SUPPL_GROUP_UID_GID", "./SUPPL_GROUP_EXEC") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID->arguments.add_arg("T_SUPPL_GROUP_UID_GID.*") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID->add_dependency(T_SUPPL_GROUP_UID_GID_BOB, exm::ldr::Dependency::Type::TERMINATED) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID->add_dependency(T_SUPPL_GROUP_UID_GID_EVE, exm::ldr::Dependency::Type::TERMINATED) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID->add_dependency(T_SUPPL_GROUP_UID_GID_TED, exm::ldr::Dependency::Type::TERMINATED) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID->add_dependency(T_SUPPL_GROUP_UID_GID_ALICE, exm::ldr::Dependency::Type::TERMINATED) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    T_SUPPL_GROUP_UID_GID->setCredentials(APPLICATION_UID, APPLICATION_GID);
    T_SUPPL_GROUP_UID_GID->setTimeout(1000, 1000);
    T_SUPPL_GROUP_UID_GID->reportsProcessState(true);
    T_SUPPL_GROUP_UID_GID->setOneShot();

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    InstanceIf* T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID = reg.getNewInstance();
    if (nullptr == T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID->init("T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID", "./SUPPL_GROUP_EXEC") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID->arguments.add_arg("T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID.*") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID->add_dependency(T_SUPPL_GROUP_UID_GID, exm::ldr::Dependency::Type::TERMINATED) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    TRY_MSG(T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID->pushSupplementaryGroup(8001), "failed to push supplementary group");
    TRY_MSG(T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID->pushSupplementaryGroup(8002), "failed to push supplementary group");
    TRY_MSG(T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID->pushSupplementaryGroup(8003), "failed to push supplementary group");
    TRY_MSG(T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID->pushSupplementaryGroup(8004), "failed to push supplementary group");
    TRY_MSG(T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID->pushSupplementaryGroup(8005), "failed to push supplementary group");
    T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID->setTimeout(1000, 1000);
    T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID->reportsProcessState(true);
    T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID->setOneShot();

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    InstanceIf* T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID = reg.getNewInstance();
    if (nullptr == T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID->init("T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID", "./SUPPL_GROUP_EXEC") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID->arguments.add_arg("T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID.*") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID->add_dependency(T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID, exm::ldr::Dependency::Type::TERMINATED) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID->instattr.set_credentials(500, 501);
    TRY_MSG(T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID->pushSupplementaryGroup(502), "failed to push supplementary group");
    TRY_MSG(T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID->pushSupplementaryGroup(503), "failed to push supplementary group");
    TRY_MSG(T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID->pushSupplementaryGroup(504), "failed to push supplementary group");
    TRY_MSG(T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID->pushSupplementaryGroup(505), "failed to push supplementary group");
    TRY_MSG(T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID->pushSupplementaryGroup(506), "failed to push supplementary group");

    T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID->setTimeout(1000, 1000);
    T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID->reportsProcessState(true);
    T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID->setOneShot();

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    InstanceIf* T_SUPPL_GROUP_NO_UID_GID = reg.getNewInstance();
    if (nullptr == T_SUPPL_GROUP_NO_UID_GID)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_NO_UID_GID->init("T_SUPPL_GROUP_NO_UID_GID", "./SUPPL_GROUP_EXEC") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_NO_UID_GID->arguments.add_arg("T_SUPPL_GROUP_NO_UID_GID.*") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_NO_UID_GID->add_dependency(T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID, exm::ldr::Dependency::Type::TERMINATED) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    T_SUPPL_GROUP_NO_UID_GID->setTimeout(1000, 1000);
    T_SUPPL_GROUP_NO_UID_GID->reportsProcessState(true);
    T_SUPPL_GROUP_NO_UID_GID->setOneShot();

    if (T_SUPPL_GROUP_UID_GID->AddToFunctionGroupState(fgid, fgsid) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_EVE->AddToFunctionGroupState(fgid, fgsid) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_BOB->AddToFunctionGroupState(fgid, fgsid) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_TED->AddToFunctionGroupState(fgid, fgsid) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_UID_GID_ALICE->AddToFunctionGroupState(fgid, fgsid) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID->AddToFunctionGroupState(fgid, fgsid) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_NO_UID_GID->AddToFunctionGroupState(fgid, fgsid) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID->AddToFunctionGroupState(fgid, fgsid) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Registering all the instances
    if (reg.registerInstance(T_SUPPL_GROUP_NO_UID_GID) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (reg.registerInstance(T_SUPPL_GROUP_UID_GID) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (reg.registerInstance(T_SUPPL_GROUP_UID_GID_EVE) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (reg.registerInstance(T_SUPPL_GROUP_UID_GID_BOB) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (reg.registerInstance(T_SUPPL_GROUP_UID_GID_TED) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (reg.registerInstance(T_SUPPL_GROUP_UID_GID_ALICE) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (reg.registerInstance(T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (reg.registerInstance(T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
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
    (void)sch_policy;
    // Priority of the EM
    (void)sch_param;
    // Don't change the scheduling parameters for the EM
    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace */
} /* namespace */
