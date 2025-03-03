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
/// @file   LoaderRegistrar.cpp
/// @brief  Realization of interface ILoaderRegistrar
//=============================================================================

#include "mfe/ManifestFrontEnd.hpp"

namespace exm
{
namespace mfe
{

ldr::InstanceIf* ManifestFrontEnd::getNewInstance(const char* name_, const char* path_)
{
    ldr::InstanceIf* instance = getNewInstance();

    if(nullptr != instance)
    {
        if(0 == instance->init(name_, path_))
        {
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

    if (nullptr == iPriv) // Not covered: We already preemptively checked for invalid instances.
    {
        return nullptr; // Not covered: We already preemptively checked for invalid instances.
    }

    ldr::Instance* const instance = &iPriv->staticData;

    instance->setCredentials(getuid(), getgid());

    return &iPriv->staticData;
}

int32_t ManifestFrontEnd::registerInstance(ldr::InstanceIf* instance)
{
    ldr::Instance* const inst
        = static_cast<ldr::Instance*>( // PRQA S 3076 # 'InstanceIf' is a public type for instances.
            instance);                 // Internally type 'Instance'. Users are not allowed to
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
    else if(inst->GetResourceGroupId() == ResourceGroupId::INVALID)
    {
        log::Log(Severity::ERROR, "registerInstance() - GetResourceGroupId returned -1");
        return -1;
    }
    else if(StdReturnType::GENERAL_ERROR == install_instance(*inst))
    {
        log::Log(Severity::ERROR, "registerInstance() - install_instance returned StdReturnType::GENERAL_ERROR");
        return -1;
    }
    else
    {
        return 0;
    }
}

int32_t ManifestFrontEnd::unregisterInstance(ldr::InstanceIf* instance){
    ldr::Instance* const inst
        = static_cast<ldr::Instance*>( // PRQA S 3076 # 'InstanceIf' is a public type for instances.
            instance);                 // Internally type 'Instance'. Users are not allowed to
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
    else if(inst->GetResourceGroupId() == ResourceGroupId::INVALID)
    {
        log::Log(Severity::ERROR, "unregisterInstance() - GetResourceGroupId returned -1");
        return -1;
    }
    else if(StdReturnType::GENERAL_ERROR == uninstall_instance(*inst))
    {
        log::Log(Severity::ERROR, "unregisterInstance() - uninstall_instance returned StdReturnType::GENERAL_ERROR");
        return -1;
    }
    else
    {
        return 0;
    }

}

utils::IMutex& ManifestFrontEnd::getFdGuard()
{
    return fdLock;
}

} /* namespace */
} /* namespace */
