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

/// @file      Database.cpp
/// @brief     Database Implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#include "mfe/ManifestFrontEnd.hpp"
#include "mfe/Database.hpp"
#include "mfe/ManifestFrontEndConfig.hpp"
#include "log/Debug.hpp"
#include "ara/core/string.h"
#include "log/ILog.hpp"

namespace exm
{
namespace mfe
{

Database::Database() : instanceObj(), n_of_inst(0U), instance_getter(instanceObj) //SEM: Ordered same as class header
{
    for (ldr::id_t i = 0; i < static_cast<int32_t>(MAX_INSTANCES); i++)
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
        exm::log::MessageString log_message;
        static_cast<void>(
                log_message.TryPrintIntoAsFarAsPossible("no of instances exceeded the maximum number of processes %lu", MAX_INSTANCES));

        log::Log(Severity::ERROR, log_message.AsStr());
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

StdReturnType Database::instance_init(const ldr::id_t ins_id, ldr::IAppInstanceFuncGroupRegistration* appRegistration)
{
    constexpr ldr::id_t IDX_ZERO{0};
    if ((ins_id >= static_cast<int>(MAX_INSTANCES)) || (ins_id < IDX_ZERO))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    uint32_t tmp_idx{static_cast<uint32_t>(ins_id)};

    if (instanceObj[tmp_idx].staticData.state_machine.get_state() != exm::ldr::InstanceState::INSTALLING)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Instance in wrong state: %s", instanceObj[tmp_idx].get_name()));

        log::Log(Severity::ERROR, log_message.AsStr());
        return StdReturnType::GENERAL_ERROR;
    }

    // if Instance name is already present in database, return duplicate instance error
    for (uint32_t i = 0U; i < (n_of_inst - 1U); i++)
    {
        if (i != tmp_idx)
        {
            if (instanceObj[i].is_name_matching(instanceObj[tmp_idx].staticData.get_instance_name()))
            {
                log::Log(Severity::ERROR, "Duplicate Instance Error, Instance with same name is already installed");
                return StdReturnType::GENERAL_ERROR;
            }
        }
    }

    if (instanceObj[tmp_idx].staticData.RegisterFgStates(appRegistration) == -1)
    {
        log::Log(Severity::ERROR, "instance_init() - failed to call RegisterFgStates()");
        return StdReturnType::GENERAL_ERROR;
    }

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as current state is already checked and set_state cannot be failed>
    #    pragma CTC SKIP
    #endif

    if (instanceObj[tmp_idx].staticData.state_machine.set_state(exm::ldr::InstanceState::INSTALLED) == -1)
    {
        // It is not possible to get init_instance() to reach this point and fail to set the state to INSTALLED
        // (with the current implementation) and return GENERAL_ERROR because at the start of this function
        // it first checks to make sure the state is INSTALLING and inside set_state() it will only fail to
        // change the state to INSTALLED if it was not in INSTALLING.
        log::Log(Severity::ERROR, "instance_init() - failed to call set_state()");
        return StdReturnType::GENERAL_ERROR;
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    return StdReturnType::OK;
}

StdReturnType Database::instance_remove(ldr::id_t ins_id, ldr::IAppInstanceFuncGroupRegistration* appRegistration)
{
    // NOTE(Sarmis) we cannot remove/uninstall an app that isn't installed
    constexpr ldr::id_t IDX_ZERO{0};
    if ((ins_id >= static_cast<int>(MAX_INSTANCES)) || (ins_id < IDX_ZERO))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    if (instanceObj[ins_id].staticData.state_machine.get_state() != exm::ldr::InstanceState::INSTALLED)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Instance in wrong state: %s", instanceObj[ins_id].get_name()));

        log::Log(Severity::ERROR, log_message.AsStr());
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

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as current state is already checked and set_state cannot be failed>
    #    pragma CTC SKIP
    #endif

    if (instanceObj[ins_id].staticData.state_machine.set_state(exm::ldr::InstanceState::PREVIOUSLY_REMOVED) == -1)
    {
        log::Log(Severity::ERROR, "instance_remove() - failed to call set_state()");
        return StdReturnType::GENERAL_ERROR;
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    instanceObj[ins_id].staticData.resetAllFields();

    return StdReturnType::OK;
}

StdReturnType Database::instance_clear(ldr::id_t ins_id, ldr::IAppInstanceFuncGroupRegistration* appRegistration)
{
    constexpr ldr::id_t IDX_ZERO{0};
    if ((ins_id >= static_cast<int>(MAX_INSTANCES)) || (ins_id < IDX_ZERO))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    if (instanceObj[ins_id].staticData.state_machine.get_state() != exm::ldr::InstanceState::INSTALLED)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Instance in wrong state: %s", instanceObj[ins_id].get_name()));

        log::Log(Severity::ERROR, log_message.AsStr());
        return StdReturnType::GENERAL_ERROR;
    }

    if (instanceObj[ins_id].staticData.AllClearregisterFgStates(*appRegistration) == -1)
    {
        log::Log(Severity::ERROR, "instance_clear() - failed to call AllClearregisterFgStates()");
        return StdReturnType::GENERAL_ERROR;
    }

    instanceObj[ins_id].staticData.ClearStartupConfiguration();

    instanceObj[ins_id].staticData.state_machine.reload_state();

    return StdReturnType::OK;
}

} /* namespace mfe */
} /* namespace exm */
