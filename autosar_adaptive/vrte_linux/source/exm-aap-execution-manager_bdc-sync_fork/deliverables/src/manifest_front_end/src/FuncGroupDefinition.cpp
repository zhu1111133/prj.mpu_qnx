//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      FuncGroupDefinition.cpp
/// @brief     Declaration/Definition of FuncGroupDefinition
/// @author    baetz
//=============================================================================
#include "mfe/FuncGroupDefinition.hpp"
#include "utils/c/string.hpp"        //wrapper to prevent direct inclusion of libc headers

namespace exm
{
namespace mfe
{

FuncGroupDefinition::FuncGroupDefinition() : name(), fg_state_off(), states(), usedStates(0U) {(void) fg_state_off.TrySetNonEmptyStr(FuncGroupState::OFF);}

FuncGroupDefinition::~FuncGroupDefinition() {} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

FuncGroupStateId FuncGroupDefinition::AddStateToGroup(const char* funcGroupStateName)
{
    // Check for nullptr
    if (nullptr == funcGroupStateName)
    {
        return FuncGroupStateId::INVALID;
    }

    // Off is always configured.
    if ( fg_state_off.Eq(funcGroupStateName))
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
    if ( fg_state_off.Eq(funcGroupStateName))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // Check if state exists.
    bool exists = false;
    uint32_t index = 0;

    for (uint32_t i = 0U; i < usedStates; i++)
    {
        if (states[i].HasName(funcGroupStateName))
        {
            exists = true;
            index = i;
            break;
        }
    }

    if(!exists){
        return StdReturnType::GENERAL_ERROR;
    }

    states[index].ResetAllFields();

    return StdReturnType::OK;
}

StdReturnType
FuncGroupDefinition::AddApplicationToState(FuncGroupStateId state, AppInstId application)
{
    uint32_t const index_value = GetIndexFromStateId(state);
    if (index_value >= usedStates)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return states[index_value].AddApplication(application);
}

StdReturnType
FuncGroupDefinition::RemoveApplicationFromState(FuncGroupStateId state, AppInstId application)
{
    log::Log(Severity::DEBUG, "Removing Application From State (app %d state %d)", application, state);
    uint32_t const index_value = GetIndexFromStateId(state);
    if (index_value >= usedStates)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return states[index_value].RemoveApplication(application);
}

StdReturnType FuncGroupDefinition::GetListOfAppInstanceIDs(
    FuncGroupStateId funcGroupStateId,
    AppInstId* const appInstIdList,
    uint32_t* appInstIdListSize,
    uint32_t appInstIdListMaxSize)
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
    if ((index_value >= usedStates))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return states[index_value].GetListOfAppInstanceIDs(
        appInstIdList, appInstIdListSize, appInstIdListMaxSize);
}

StdReturnType FuncGroupDefinition::GetFuncGroupState(
    FuncGroupStateId funcGroupStateId, fga::FuncGroupStateName& funcGroupState)
{
    // Off state shortcut.
    if (FuncGroupStateId::OFF == funcGroupStateId)
    {
        TRY(funcGroupState.TrySetNonEmptyStr(FuncGroupState::OFF));
        return StdReturnType::OK;
    }
    uint32_t const index_value = GetIndexFromStateId(funcGroupStateId);
    if ((index_value >= usedStates))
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
    if (fg_state_off.Eq(funcGroupStateName))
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

StdReturnType FuncGroupDefinition::GetListOfStateIDs(FuncGroupStateId* const stateIdList, uint32_t *stateIdListSize, uint32_t stateIdListMaxSize){
    if ((stateIdListMaxSize < usedStates) || (nullptr == stateIdList)
        || (nullptr == stateIdListSize))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    for(uint32_t i = 0; i < usedStates; ++i){
        stateIdList[i] = GetStateIdFromIndex(i);
    }
    *stateIdListSize = usedStates;
    return StdReturnType::OK;
}


StdReturnType FuncGroupDefinition::GetFuncGroupName(fga::FuncGroupName& funcGroupName)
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

void FuncGroupDefinition::ResetAllFields(){
    usedStates = 0U;
    name.Clear();
    // improve return value handling.
    static_cast<void>(fg_state_off.TrySetNonEmptyStr(FuncGroupState::OFF));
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
    return StdReturnType::OK;
}

FuncGroupStateId FuncGroupDefinition::GetStateIdFromIndex(uint32_t index_value)
{
    if (index_value > usedStates)
    {
        return FuncGroupStateId::INVALID;
    }
    return func_group_state_id::FromIndex(index_value);
}

StdReturnType
FuncGroupDefinition::CheckDependencyError(FuncGroupStateId state, AppInstId application)
{
    uint32_t const index_value = GetIndexFromStateId(state);
    if (index_value >= usedStates)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return states[index_value].CheckDependencyError(application);
}
} // namespace mfe
} // namespace exm
