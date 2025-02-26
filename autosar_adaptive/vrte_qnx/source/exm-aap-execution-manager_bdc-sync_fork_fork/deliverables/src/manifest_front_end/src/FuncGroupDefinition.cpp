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
/// @file      FuncGroupDefinition.cpp
/// @brief     Declaration/Definition of FuncGroupDefinition
/// @author    baetz
//====================================================================================
#include "mfe/FuncGroupDefinition.hpp"
#include "utils/c/string.hpp" //wrapper to prevent direct inclusion of libc headers
#include "ara/core/string.h"
#include "log/ILog.hpp"

namespace exm
{
namespace mfe
{

FuncGroupDefinition::FuncGroupDefinition() : name(), fgStateOff(), states(), usedStates(0U) {}

FuncGroupStateId FuncGroupDefinition::AddStateToGroup(const char* funcGroupStateName)
{
    // Check for nullptr
    if (nullptr == funcGroupStateName)
    {
        return FuncGroupStateId::INVALID;
    }

    // Off is always configured.
    if (fgStateOff.Eq(funcGroupStateName))
    {
        return FuncGroupStateId::OFF;
    }
    // Check if name exists.
    for (uint32_t i = 0U; i < usedStates; i++)
    {
        if (states[i].HasName(funcGroupStateName))
        {
            // Return ID.
            return GetStateIdFromIndex(i);
        }
    }
    // Check if full.
    if (usedStates == MAX_STATES_PER_FG)
    {
        return FuncGroupStateId::INVALID;
    }
    // Range is already checked.
    const StdReturnType result = states[usedStates].SetFuncGroupStateName(funcGroupStateName);
    if (result != StdReturnType::OK)
    {
        return FuncGroupStateId::INVALID;
    }
    // Could be done with: return GetStateIdFromIndex(usedStates++);
    FuncGroupStateId returnId = GetStateIdFromIndex(usedStates);
    usedStates++;
    return returnId;
}

StdReturnType FuncGroupDefinition::RemoveStateFromGroup(const char* funcGroupStateName)
{
    // Check for nullptr
    if (nullptr == funcGroupStateName)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // "Off" cannot be removed.
    if (fgStateOff.Eq(funcGroupStateName))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // Check if state exists.
    bool exists = false;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    uint32_t index = 0U;

    for (uint32_t i = 0U; i < usedStates; i++)
    {
        if (states[i].HasName(funcGroupStateName))
        {
            exists = true;
            index = i;
            break;
        }
    }

    if (!exists)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    states[index].ResetAllFields();

    return StdReturnType::OK;
}

StdReturnType FuncGroupDefinition::AddApplicationToState(FuncGroupStateId state, AppInstId application)
{
    uint32_t const index_value = GetIndexFromStateId(state);
    if ((index_value >= usedStates) || (index_value >= MAX_STATES_PER_FG))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return states[index_value].AddApplication(application);
}

StdReturnType FuncGroupDefinition::RemoveApplicationFromState(FuncGroupStateId state, AppInstId application)
{
    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "Removing Application From State (app %ld state %ld)", static_cast<int32_t>(application), static_cast<int32_t>(state)));

    log::Log(Severity::DEBUG, log_message.AsStr());
    uint32_t const index_value = GetIndexFromStateId(state);
    if ((index_value >= usedStates) || (index_value >= MAX_STATES_PER_FG))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return states[index_value].RemoveApplication(application);
}

StdReturnType FuncGroupDefinition::AllRemoveApplicationFromState(AppInstId application)
{
    StdReturnType ret_val = StdReturnType::INVALID_ARGUMENTS;
    exm::log::MessageString log_message;
    static_cast<void>(
            log_message.TryPrintIntoAsFarAsPossible("All Removing Application From State (app %ld)", static_cast<int32_t>(application)));

    log::Log(Severity::DEBUG, log_message.AsStr());

    for (uint32_t index_value = 0U; index_value < usedStates; index_value++)
    {
        if (states[index_value].RemoveApplication(application) == StdReturnType::OK)
        {
            ret_val = StdReturnType::OK;
        }
    }
    return ret_val;
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FuncGroupDefinition::GetListOfAppInstanceIDs(
        FuncGroupStateId funcGroupStateId, AppInstId* const appInstIdList, uint32_t* appInstIdListSize, uint32_t appInstIdListMaxSize)
{
    // Check for nullptr here, because of OFF shortcut.
    if (appInstIdListSize == nullptr)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    // Shortcut for OFF state. We do not waste memory for this state in every FG.
    if (FuncGroupStateId::OFF == funcGroupStateId)
    {
        *appInstIdListSize = 0U;
        return StdReturnType::OK;
    }
    uint32_t const index_value = GetIndexFromStateId(funcGroupStateId);
    if ((index_value >= usedStates) || (index_value >= MAX_STATES_PER_FG))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return states[index_value].GetListOfAppInstanceIDs(appInstIdList, appInstIdListSize, appInstIdListMaxSize);
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType
FuncGroupDefinition::GetListOfAllAppInstanceIDs(AppInstId* const appInstIdList, uint32_t* appInstIdListSize, uint32_t appInstIdListMaxSize)
{
    // Check for nullptr here, because of OFF shortcut.
    if (appInstIdListSize == nullptr)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    StdReturnType ret{StdReturnType::OK};
    for (uint32_t i{0U}; i < usedStates; ++i)
    {
        ret = states[i].GetUniqueListOfAppInstanceIDs(appInstIdList, appInstIdListSize, appInstIdListMaxSize);
        if (StdReturnType::OK != ret)
        {
            break;
        }
    }
    return ret;
}

StdReturnType FuncGroupDefinition::GetFuncGroupState(FuncGroupStateId funcGroupStateId, fga::FuncGroupStateArPath& funcGroupState)
{
    // Off state shortcut.
    if (FuncGroupStateId::OFF == funcGroupStateId)
    {
// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT can not cover true state as TrySetNonEmptyStr cannot be forced to fail. Uncovered route is reviewed that it matches design>
        #    pragma CTC SKIP
        #endif

        TRY(funcGroupState.TrySetNonEmptyStr(fgStateOff));
        
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on

        return StdReturnType::OK;
    }

    uint32_t const index_value = GetIndexFromStateId(funcGroupStateId);
    if ((index_value >= usedStates) || (index_value >= MAX_STATES_PER_FG))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return states[index_value].GetFuncGroupStateName(funcGroupState);
}

FuncGroupStateId FuncGroupDefinition::GetFuncGroupStateId(const char* const funcGroupStateName)
{
    if (nullptr == funcGroupStateName)
    {
        return FuncGroupStateId::INVALID;
    }

    // Off is always configured.
    if (fgStateOff.Eq(funcGroupStateName))
    {
        return FuncGroupStateId::OFF;
    }

    // Check if name exists.
    for (uint32_t i = 0U; i < usedStates; i++)
    {
        if (states[i].HasName(funcGroupStateName))
        {
            return GetStateIdFromIndex(i);
        }
    }

    return FuncGroupStateId::INVALID;
}

StdReturnType FuncGroupDefinition::GetListOfStateIDs(FuncGroupStateId stateIdList[], uint32_t* stateIdListSize, uint32_t stateIdListMaxSize)
{
    if ((stateIdListMaxSize < usedStates) || (nullptr == stateIdList) || (nullptr == stateIdListSize))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    for (uint32_t i = 0U; i < usedStates; ++i)
    {
        stateIdList[i] = GetStateIdFromIndex(i);
    }
    *stateIdListSize = usedStates;
    log::Log(Severity::CT_DEBUG, "FuncGroupDefinition::GetListOfStateIDs successfully executed");
    return StdReturnType::OK;
}

StdReturnType FuncGroupDefinition::GetFuncGroupName(fga::FuncGroupArPath& funcGroupName)
{
    TRY(funcGroupName.TrySetNonEmptyStr(name));

    return StdReturnType::OK;
}

bool FuncGroupDefinition::HasName(const char* groupName)
{
    if (nullptr == groupName)
    {
        return false;
    }

    return (name.Eq(groupName));
}

void FuncGroupDefinition::ResetAllFields()
{
    usedStates = 0U;
    name.Clear();
    // improve return value handling.
    static_cast<void>(fgStateOff.TrySetNonEmptyStr(fgStateOff));
}

uint32_t FuncGroupDefinition::GetIndexFromStateId(FuncGroupStateId id)
{
    if (id < FuncGroupStateId::FIRST_VALID_ID)
    {
        return MAX_STATES_PER_FG;
    }
    return static_cast<uint32_t>(id) - static_cast<uint32_t>(FuncGroupStateId::FIRST_VALID_ID);
}

StdReturnType FuncGroupDefinition::SetFuncGroupName(const char* funcGroupName)
{
    TRY(name.TrySetNonEmptyStr(funcGroupName));

    fgStateOff.Clear();
    (void)fgStateOff.TryAppendStr(funcGroupName);
    (void)fgStateOff.TryAppendStr("/Off");

    return StdReturnType::OK;
}

FuncGroupStateId FuncGroupDefinition::GetStateIdFromIndex(uint32_t index_value)
{
    if ((index_value > usedStates) || (index_value >= MAX_STATES_PER_FG))
    {
        return FuncGroupStateId::INVALID;
    }
    return func_group_state_id::FromIndex(index_value);
}

StdReturnType FuncGroupDefinition::CheckDependencyError(FuncGroupStateId state, AppInstId application)
{
    uint32_t const index_value = GetIndexFromStateId(state);
    if ((index_value >= usedStates) || (index_value >= MAX_STATES_PER_FG))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return states[index_value].CheckDependencyError(application);
}
} // namespace mfe
} // namespace exm
