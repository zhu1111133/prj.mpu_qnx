//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      FuncGroupData.cpp
/// @brief     Declaration/Definition of FuncGroupData
/// @author    baetz
//=============================================================================
#include "../inc/mfe/FuncGroupData.hpp"

namespace exm
{
namespace mfe
{

FuncGroupData::FuncGroupData()
    : fga::IFuncGroupUniqueIdTranslator()
    , IFuncGroupData()
    , ldr::IAppInstanceFuncGroupRegistration()
    , data()
    , m_usedFunctionGroups(0U) {}

FuncGroupData::~FuncGroupData() {} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

StdReturnType FuncGroupData::GetListOfAppInstanceIDs(
    const FuncGroupId& funcGroupId,
    const FuncGroupStateId& funcGroupStateId,
    AppInstId* const appInstIdList,
    uint32_t* appInstIdListSize,
    uint32_t appInstIdListMaxSize)
{
    const uint32_t index_value = GetIndexFromGroupId(funcGroupId);
    if (index_value >= m_usedFunctionGroups)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return data[index_value].GetListOfAppInstanceIDs(
        funcGroupStateId, appInstIdList, appInstIdListSize, appInstIdListMaxSize);
}

StdReturnType FuncGroupData::GetFuncGroup(
    FuncGroupId funcGroupId, fga::FuncGroupName& funcGroupName)
{
    const uint32_t index_value = GetIndexFromGroupId(funcGroupId);
    if (index_value >= m_usedFunctionGroups)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return data[index_value].GetFuncGroupName(funcGroupName);
}

FuncGroupId FuncGroupData::GetFuncGroupId(const char* const functionGroup)
{
    if (nullptr == functionGroup)
    {
        return FuncGroupId::INVALID;
    }
    // Check if name exists.
    for (uint32_t i = 0U; i < m_usedFunctionGroups; i++)
    {
        if (data[i].HasName(functionGroup))
        {
            return GetGroupIdFromIndex(i);
        }
    }
    return FuncGroupId::INVALID;
}

StdReturnType FuncGroupData::GetFuncGroupState(
    FuncGroupId funcGroupId,
    FuncGroupStateId funcGroupStateId,
    fga::FuncGroupStateName& funcGroupState)
    {
    uint32_t const index_value = GetIndexFromGroupId(funcGroupId);
    if (index_value >= m_usedFunctionGroups)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return data[index_value].GetFuncGroupState(funcGroupStateId, funcGroupState);
}

FuncGroupStateId
FuncGroupData::GetFuncGroupStateId(FuncGroupId funcGroupId, const char* const funcGroupState)
{
    uint32_t const index_value = GetIndexFromGroupId(funcGroupId);
    if (index_value >= m_usedFunctionGroups)
    {
        return FuncGroupStateId::INVALID;
    }
    return data[index_value].GetFuncGroupStateId(funcGroupState);
}

StdReturnType FuncGroupData::AddApplicationToState(
    FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application)
{
    uint32_t const index_value = GetIndexFromGroupId(funcGroupId);
    if (index_value >= m_usedFunctionGroups)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return data[index_value].AddApplicationToState(state, application);
}

StdReturnType FuncGroupData::RemoveApplicationFromState(
    FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application)
{
    log::Log(Severity::DEBUG, "Removing Application From State (fg %d app %d state %d)", funcGroupId, application, state);
    uint32_t const index_value = GetIndexFromGroupId(funcGroupId);
    if (index_value >= m_usedFunctionGroups)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return data[index_value].RemoveApplicationFromState(state, application);
}

uint32_t FuncGroupData::GetIndexFromGroupId(FuncGroupId id)
{
    if (id < FuncGroupId::FIRST_VALID_ID)
    {
        return utils::MAX_FUNC_GROUP;
    }
    return static_cast<uint32_t>(id) - static_cast<uint32_t>(FuncGroupId::FIRST_VALID_ID);
}

FuncGroupId FuncGroupData::FuncGroup_GetOrCreate(const char* FG_name)
{
    // Call performs nullptr check.
    FuncGroupId foundId = GetFuncGroupId(FG_name);
    if (FuncGroupId::INVALID != foundId)
    {
        // Name was found, group exists.
        return foundId;
    }
    // Check if space for new group is available
    if (m_usedFunctionGroups >= utils::MAX_FUNC_GROUP)
    {
        return FuncGroupId::INVALID;
    }
    // Call performs nullptr check.
    if (data[m_usedFunctionGroups].SetFuncGroupName(FG_name) != StdReturnType::OK)
    {
        return FuncGroupId::INVALID;
    }
    foundId = GetGroupIdFromIndex(m_usedFunctionGroups);
    m_usedFunctionGroups++;
    return foundId;
}

StdReturnType FuncGroupData::FuncGroup_Remove(const char* FG_name){
    // You can only remove a function group if it was already
    // in the system
    FuncGroupId foundId = GetFuncGroupId(FG_name);
    if (FuncGroupId::INVALID == foundId)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // since we got a valid id, this check is a little redundant
    uint32_t index = GetIndexFromGroupId(foundId);
    if (index >= m_usedFunctionGroups)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    data[index].ResetAllFields();

    return StdReturnType::OK;
}


FuncGroupStateId
FuncGroupData::FuncGroupState_GetOrCreate(const char* FGState_name, FuncGroupId foundId)
{
    if (FuncGroupId::INVALID == foundId)
    {
        // Group does not exist. Cancel.
        return FuncGroupStateId::INVALID;
    }
    uint32_t const index_value = GetIndexFromGroupId(foundId);
    if (index_value >= m_usedFunctionGroups)
    {
        return FuncGroupStateId::INVALID;
    }
    return data[index_value].AddStateToGroup(FGState_name);
}

StdReturnType
FuncGroupData::FuncGroupState_Remove(const char* FGState_name, FuncGroupId foundId)
{
    if (FuncGroupId::INVALID == foundId)
    {
        // Group does not exist. Cancel.
        return StdReturnType::GENERAL_ERROR;
    }
    uint32_t const index_value = GetIndexFromGroupId(foundId);
    if (index_value >= m_usedFunctionGroups)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    return data[index_value].RemoveStateFromGroup(FGState_name);
}

StdReturnType FuncGroupData::GetListOfFuncGroupIds(
    FuncGroupId f_pFuncGroupIdList[],
    uint32_t* f_pFuncGroupIdListSize,
    uint32_t f_funcGroupIdListMaxSize) const
{
    if ((f_funcGroupIdListMaxSize < m_usedFunctionGroups) || (nullptr == f_pFuncGroupIdList)
        || (nullptr == f_pFuncGroupIdListSize))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    for (uint32_t i = 0U; i < m_usedFunctionGroups; i++)
    {
        f_pFuncGroupIdList[i] = GetGroupIdFromIndex(i);
    }
    *f_pFuncGroupIdListSize = m_usedFunctionGroups;
    return StdReturnType::OK;
}

FuncGroupId FuncGroupData::GetGroupIdFromIndex(uint32_t index_value)
{
    if (index_value >= utils::MAX_FUNC_GROUP)
    {
        return FuncGroupId::INVALID;
    }
    return func_group_id::FromIndex(index_value);
}

StdReturnType FuncGroupData::GetListOfStateIds(FuncGroupId f_funcGroupId, FuncGroupStateId* f_pFuncGroupStateIdList, uint32_t* f_pFuncGroupStateIdListSize, uint32_t f_funcGroupStateIdListMaxSize){
    uint32_t fgIndex = GetIndexFromGroupId(f_funcGroupId);
    if(fgIndex == utils::MAX_FUNC_GROUP){
        return StdReturnType::GENERAL_ERROR;
    }
    return data[fgIndex].GetListOfStateIDs(f_pFuncGroupStateIdList, f_pFuncGroupStateIdListSize, f_funcGroupStateIdListMaxSize);
}

StdReturnType FuncGroupData::CheckDependencyError(FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application)
{
    uint32_t const index_value = GetIndexFromGroupId(funcGroupId);
    if (index_value >= m_usedFunctionGroups)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return data[index_value].CheckDependencyError(state, application);

}
} // namespace mfe
} // namespace exm
