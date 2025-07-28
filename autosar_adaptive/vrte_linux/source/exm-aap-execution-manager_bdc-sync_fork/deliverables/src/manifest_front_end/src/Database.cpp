//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      Database.cpp
/// @brief     Database Implementation
/// @copyright Robert Bosch GmbH  2018
/// @author

#include "mfe/ManifestFrontEnd.hpp"
#include "mfe/Database.hpp"
#include "mfe/ManifestFrontEndConfig.hpp"
#include "log/Debug.hpp"

namespace exm
{
namespace mfe
{

Database::Database()
    : instance_getter(instanceObj), instanceObj(), n_of_inst(0U)
{
    for (id_t i = 0; i < static_cast<int32_t>(MAX_INSTANCES); i++)
    {
        instanceObj[i].staticData.set_dbid(i);
    }
}

/// @brief Instance allocation
/// @return id_t = success <BR>
///           -1 = failed
ldr::id_t Database::instance_alloc()
{
    if (n_of_inst > MAX_INSTANCES)
    {
        log::Log(Severity::ERROR, "no of instances exceeded the maximum number of processes %u", MAX_INSTANCES );
        return ldr::INVALID_ID;
    }

    for (ldr::id_t i = 0; i < static_cast<int32_t>(MAX_INSTANCES); i++)
    {
        if (instanceObj[i].staticData.state_machine.set_state(exm::ldr::InstanceState::INSTALLING) >= 0)
        {
            n_of_inst++;
            return i;
        }
    }

    log::Log(Severity::ERROR, "not possible to put the instance to installing state");
    return ldr::INVALID_ID;
}

StdReturnType
Database::instance_init(ldr::id_t ins_id, ldr::IAppInstanceFuncGroupRegistration* appRegistration)
{
    if (instanceObj[ins_id].staticData.state_machine.get_state() != exm::ldr::InstanceState::INSTALLING)
    {
        log::Log(Severity::ERROR, "Instance in wrong state: %s",instanceObj[ins_id].get_name());
        return StdReturnType::GENERAL_ERROR;
    }

    // if Instance name is already present in database, return duplicate instance error
    for (uint32_t i = 0U; i < (n_of_inst - 1U); i++)
    {
        if (i != (static_cast<uint32_t>(ins_id)))
        {
            if (instanceObj[i].is_name_matching(instanceObj[ins_id].staticData.get_instance_name()))
            {
                log::Log(Severity::ERROR, "Duplicate Instance Error, Instance with same name is already installed");
                return StdReturnType::GENERAL_ERROR;
            }
        }
    }

    if (instanceObj[ins_id].staticData.RegisterFgStates(appRegistration) == -1)
    {
        log::Log(Severity::ERROR, "instance_init() - failed to call RegisterFgStates()");
        return StdReturnType::GENERAL_ERROR;
    }

    if(instanceObj[ins_id].staticData.state_machine.set_state(exm::ldr::InstanceState::INSTALLED) == -1)
    {
        // It is not possible to get init_instance() to reach this point and fail to set the state to INSTALLED
        // (with the current implementation) and return GENERAL_ERROR because at the start of this function
        // it first checks to make sure the state is INSTALLING and inside set_state() it will only fail to
        // change the state to INSTALLED if it was not in INSTALLING.
        log::Log(Severity::ERROR, "instance_init() - failed to call set_state()");
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType
Database::instance_remove(ldr::id_t ins_id, ldr::IAppInstanceFuncGroupRegistration* appRegistration){
    // NOTE(Sarmis) we cannot remove/uninstall an app that isn't installed
    if (instanceObj[ins_id].staticData.state_machine.get_state() != exm::ldr::InstanceState::INSTALLED) {
        log::Log(Severity::ERROR, "Instance in wrong state: %s",instanceObj[ins_id].get_name());
        return StdReturnType::GENERAL_ERROR;
    }

    // NOTE(Sarmis) remove from the fg states
    if (instanceObj[ins_id].staticData.UnregisterFgStates(appRegistration) == -1)
    {
        log::Log(Severity::ERROR, "instance_remove() - failed to call UnregisterFgStates()");
        return StdReturnType::GENERAL_ERROR;
    }

    // NOTE(Sarmis) mark it as PREVIOUSLY_REMOVED so future apps
    // can not be installed in its place
    if(instanceObj[ins_id].staticData.state_machine.set_state(exm::ldr::InstanceState::PREVIOUSLY_REMOVED) == -1) {
        log::Log(Severity::ERROR, "instance_remove() - failed to call set_state()");
        return StdReturnType::GENERAL_ERROR;
    }

    instanceObj[ins_id].staticData.resetAllFields();

    return StdReturnType::OK;
}

} /* namespace mfe */
} /* namespace exm */
