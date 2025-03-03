//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file   LoaderRegistrar.cpp
/// @brief  Realization of interface ILoaderRegistrar
//====================================================================================

#include "mfe/ManifestFrontEnd.hpp"

namespace exm
{
namespace mfe
{

ldr::InstanceIf* ManifestFrontEnd::getNewInstance(const char* name_, const char* path_)
{
    ldr::InstanceIf* instance = getNewInstance();

    if (nullptr != instance)
    {
        if (0 == instance->init(name_, path_))
        {
            log::Log(Severity::CT_DEBUG, "ManifestFrontEnd::getNewInstance - return the instance successfully");
            return instance;
        }
    }

    return nullptr;
}

ldr::InstanceIf* ManifestFrontEnd::getNewInstance()
{
    /* get the next available index */
    ldr::id_t const ins_id = getDb().instance_alloc();

    if (ins_id == ldr::INVALID_ID)
    {
        return nullptr;
    }

    InstanceGetter& getter = inst_getter();
    InstancePriv* const iPriv = getter.obj_by_id(ins_id);

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as ins_id is already checked and obj_by_id never returns nullptr>
    #    pragma CTC SKIP
    #endif

    if (nullptr == iPriv) // Not covered: We already preemptively checked for invalid instances.
    {
        return nullptr; // Not covered: We already preemptively checked for invalid instances.
    }
    
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on
    ldr::Instance* const instance = &iPriv->staticData;

    instance->setCredentials(getuid(), getgid());

    return &iPriv->staticData;
}

int32_t ManifestFrontEnd::registerInstance(ldr::InstanceIf* instance)
{
    ldr::Instance* const inst = static_cast<ldr::Instance*>( // PRQA S 3076 # 'InstanceIf' is a public type for instances.
            instance);                                       // Internally type 'Instance'. Users are not allowed to
                                                             // derive 'InstanceIf'

    if (nullptr == inst)
    {
        log::Log(Severity::ERROR, "registerInstance() - nullptr");
        return -1;
    }
    else if (inst->get_dbid() == -1)
    {
        log::Log(Severity::ERROR, "registerInstance() - get_dbid returned -1");
        return -1;
    }
    else if (inst->GetResourceGroupId() == ResourceGroupId::INVALID)
    {
        log::Log(Severity::ERROR, "registerInstance() - GetResourceGroupId returned -1");
        return -1;
    }
    else if (StdReturnType::GENERAL_ERROR == install_instance(*inst))
    {
        log::Log(Severity::ERROR, "registerInstance() - install_instance returned StdReturnType::GENERAL_ERROR");
        return -1;
    }
    else
    {
        return 0;
    }
}

int32_t ManifestFrontEnd::unregisterInstance(ldr::InstanceIf* instance)
{
    ldr::Instance* const inst = static_cast<ldr::Instance*>( // PRQA S 3076 # 'InstanceIf' is a public type for instances.
            instance);                                       // Internally type 'Instance'. Users are not allowed to
                                                             // derive 'InstanceIf'

    if (nullptr == inst)
    {
        log::Log(Severity::ERROR, "unregisterInstance() - nullptr");
        return -1;
    }
    else if (inst->get_dbid() == -1)
    {
        log::Log(Severity::ERROR, "unregisterInstance() - get_dbid returned -1");
        return -1;
    }
    else if (inst->GetResourceGroupId() == ResourceGroupId::INVALID)
    {
        log::Log(Severity::ERROR, "unregisterInstance() - GetResourceGroupId returned -1");
        return -1;
    }
    else if (StdReturnType::GENERAL_ERROR == uninstall_instance(*inst))
    {
        log::Log(Severity::ERROR, "unregisterInstance() - uninstall_instance returned StdReturnType::GENERAL_ERROR");
        return -1;
    }
    else
    {
        return 0;
    }
}

/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
int32_t ManifestFrontEnd::reloadregisterInstance(ldr::InstanceIf* instance, const char* name_, const char* path_)
{
    ldr::Instance* const inst = static_cast<ldr::Instance*>( // PRQA S 3076 # 'InstanceIf' is a public type for instances.
            instance);                                       // Internally type 'Instance'. Users are not allowed to
                                                             // derive 'InstanceIf'

    if (nullptr == inst)
    {
        log::Log(Severity::ERROR, "reloadregisterInstance() - nullptr");
        return -1;
    }
    else if (inst->get_dbid() == -1)
    {
        log::Log(Severity::ERROR, "reloadregisterInstance() - get_dbid returned -1");
        return -1;
    }
    else if (inst->GetResourceGroupId() == ResourceGroupId::INVALID)
    {
        log::Log(Severity::ERROR, "reloadregisterInstance() - GetResourceGroupId returned -1");
        return -1;
    }
    else if (StdReturnType::GENERAL_ERROR == clear_instance(*inst))
    {
        log::Log(Severity::ERROR, "reloadregisterInstance() - clear_instance returned StdReturnType::GENERAL_ERROR");
        return -1;
    }
    else if (0 != inst->init(name_, path_))
    {
        log::Log(Severity::ERROR, "reloadregisterInstance() - init returned StdReturnType::GENERAL_ERROR");
        return -1;
    }
    else
    {
        log::Log(Severity::CT_DEBUG, "ManifestFrontEnd::reloadregisterInstance successfully executed");
        return 0;
    }
}

utils::IMutex& ManifestFrontEnd::getFdGuard()
{
    return fdLock;
}

int32_t ManifestFrontEnd::AddFuncGroupState(ldr::InstanceIf* f_pInstIf, FuncGroupId f_funcGroupId, FuncGroupStateId f_funcGroupStateId)
{
    ldr::Instance* const pInstance = static_cast<ldr::Instance*>( // PRQA S 3076 # 'InstanceIf' is a public type for instances.
            f_pInstIf);                                           // Internally type 'Instance'. Users are not allowed to
                                                                  // derive 'InstanceIf'

    if (nullptr == pInstance)
    {
        log::Log(Severity::ERROR, "AddFuncGroupState() - nullptr");
        return -1;
    }
    else if (pInstance->get_dbid() == -1)
    {
        log::Log(Severity::ERROR, "AddFuncGroupState() - get_dbid returned -1");
        return -1;
    }
    else if (pInstance->GetResourceGroupId() == ResourceGroupId::INVALID)
    {
        log::Log(Severity::ERROR, "AddFuncGroupState() - GetResourceGroupId returned -1");
        return -1;
    }
    else if (
            StdReturnType::OK
            != fgData.AddApplicationToState(f_funcGroupId, f_funcGroupStateId, app_inst_id::FromId(pInstance->get_dbid())))
    {
        log::Log(Severity::ERROR, "AddFuncGroupState() - AddApplicationToState returned ERROR");
        return -1;
    }
    else
    {
        log::Log(Severity::CT_DEBUG, "AddFuncGroupState() - Func Group State successfully added");
        return 0;
    }
}

} // namespace mfe
} // namespace exm
