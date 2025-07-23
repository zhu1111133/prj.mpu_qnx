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
/// @file      FuncGroupData.cpp
/// @brief     Declaration/Definition of FuncGroupData
/// @author    baetz
//====================================================================================
#include "../inc/mfe/FuncGroupData.hpp"
#include "ara/core/string.h"
#include "log/ILog.hpp"
#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace mfe
{
FuncGroupData::FuncGroupData()
        : fga::IFuncGroupUniqueIdTranslator(),
          IFuncGroupData(),
          ldr::IAppInstanceFuncGroupRegistration(),
          data(),
          m_usedFunctionGroups(0U),
          // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
          machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)}
{
}

StdReturnType FuncGroupData::InitMachineFGData() noexcept
{
    auto res = machineFgDataMap.create(0640U);

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover else condition as create is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    if (res == pipc_sa::ReturnCode::kOk)
    {
        return StdReturnType::OK;
    }
    else
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FuncGroupData::InitMachineFGData Init for FuncGroupData failed with pipc error: %s", pipc_sa::ToString(res)));
        log::Log(Severity::ERROR, log_message.AsStr());

        return StdReturnType::GENERAL_ERROR;
    }
    
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FuncGroupData::GetListOfAppInstanceIDs(
        const FuncGroupId& funcGroupId,
        const FuncGroupStateId& funcGroupStateId,
        AppInstId* const appInstIdList,
        uint32_t* appInstIdListSize,
        uint32_t appInstIdListMaxSize)
{
    const uint32_t index_value = GetIndexFromGroupId(funcGroupId);
    if ((index_value >= m_usedFunctionGroups) || (index_value >= utils::MAX_FUNC_GROUP))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return data[index_value].GetListOfAppInstanceIDs(funcGroupStateId, appInstIdList, appInstIdListSize, appInstIdListMaxSize);
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FuncGroupData::GetListOfAllAppInstanceIDs(
        const FuncGroupId& funcGroupId, AppInstId* const appInstIdList, uint32_t* appInstIdListSize, uint32_t appInstIdListMaxSize)
{
    const uint32_t index_value{GetIndexFromGroupId(funcGroupId)};
    if ((index_value >= m_usedFunctionGroups) || (index_value >= utils::MAX_FUNC_GROUP))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return data[index_value].GetListOfAllAppInstanceIDs(appInstIdList, appInstIdListSize, appInstIdListMaxSize);
}

StdReturnType FuncGroupData::GetFuncGroup(FuncGroupId funcGroupId, fga::FuncGroupArPath& funcGroupName)
{
    const uint32_t index_value = GetIndexFromGroupId(funcGroupId);
    if ((index_value >= m_usedFunctionGroups) || (index_value >= utils::MAX_FUNC_GROUP))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    StdReturnType ret = data[index_value].GetFuncGroupName(funcGroupName);

    if (ret == StdReturnType::INVALID_ARGUMENTS)
    {
        // It references a past FunctionGroup that is no longer valid.
        // Change the return value because it is the same as the error in acquiring the index of FunctionGroupId above.
        ret = StdReturnType::GENERAL_ERROR;
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("FuncGroupData::GetFuncGroup %s ", funcGroupName.AsStr()));
    log::Log(Severity::CT_DEBUG, log_message.AsStr());

    return ret;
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
            log::Log(Severity::CT_DEBUG, "FuncGroupData::GetFuncGroupId - returns existent funcGroup");
            return GetGroupIdFromIndex(i);
        }
    }
    return FuncGroupId::INVALID;
}

StdReturnType
FuncGroupData::GetFuncGroupState(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateArPath& funcGroupState)
{
    uint32_t const index_value = GetIndexFromGroupId(funcGroupId);
    if ((index_value >= m_usedFunctionGroups) || (index_value >= utils::MAX_FUNC_GROUP))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "FuncGroupData::GetFuncGroupState FuncGroupStateId = %d ", static_cast<Integer>(funcGroupId)));
    log::Log(Severity::CT_DEBUG, log_message.AsStr());

    return data[index_value].GetFuncGroupState(funcGroupStateId, funcGroupState);
}

FuncGroupStateId
FuncGroupData::GetFuncGroupStateId(FuncGroupId funcGroupId, const char funcGroupState[utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH])
{
    uint32_t const index_value = GetIndexFromGroupId(funcGroupId);
    if ((index_value >= m_usedFunctionGroups) || (index_value >= utils::MAX_FUNC_GROUP))
    {
        return FuncGroupStateId::INVALID;
    }
    log::Log(Severity::CT_DEBUG, "FuncGroupData::GetFuncGroupStateId - returns existent funcGroupState");
    return data[index_value].GetFuncGroupStateId(funcGroupState);
}

StdReturnType FuncGroupData::AddApplicationToState(FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application)
{
    uint32_t const index_value = GetIndexFromGroupId(funcGroupId);
    if ((index_value >= m_usedFunctionGroups) || (index_value >= utils::MAX_FUNC_GROUP))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return data[index_value].AddApplicationToState(state, application);
}

StdReturnType FuncGroupData::RemoveApplicationFromState(FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application)
{
    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "Removing Application From State (fg %d app %d state %d)",
            static_cast<Integer>(funcGroupId),
            static_cast<Integer>(application),
            static_cast<Integer>(state)));

    log::Log(Severity::DEBUG, log_message.AsStr());
    uint32_t const index_value = GetIndexFromGroupId(funcGroupId);
    if ((index_value >= m_usedFunctionGroups) || (index_value >= utils::MAX_FUNC_GROUP))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return data[index_value].RemoveApplicationFromState(state, application);
}

StdReturnType FuncGroupData::AllRemoveApplicationFromState(AppInstId application)
{
    StdReturnType status = StdReturnType::INVALID_ARGUMENTS;

    exm::log::MessageString log_message;
    static_cast<void>(
            log_message.TryPrintIntoAsFarAsPossible("All Removing Application From State (app %d)", static_cast<Integer>(application)));

    log::Log(Severity::DEBUG, log_message.AsStr());

    for (uint32_t index_value = 0U; index_value < m_usedFunctionGroups; index_value++)
    {
        if (data[index_value].AllRemoveApplicationFromState(application) == StdReturnType::OK)
        {
            status = StdReturnType::OK;
        }
    }
    return status;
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

    utils::String<utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH> auxiliaryString;
    static_cast<void>(auxiliaryString.TrySetNonEmptyStr(FG_name));

    fga::FuncGroupName shortFgName;
    static_cast<void>(shortFgName.TrySetNonEmptyStr(auxiliaryString.TryFindReverse('/')));

    if (strcmp(shortFgName.AsStr(), "/MachineFG") == 0)
    {
        strncpy(machineFgDataMap->MachineFG, FG_name, sizeof(machineFgDataMap->MachineFG) - 1U);
        machineFgDataMap->MachineFG[sizeof(machineFgDataMap->MachineFG) - 1U] = '\0';
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("FuncGroupData::FuncGroup_GetOrCreate %s ", FG_name));
    log::Log(Severity::CT_DEBUG, log_message.AsStr());

    return foundId;
}

StdReturnType FuncGroupData::FuncGroup_Remove(const char* FG_name)
{
    // You can only remove a function group if it was already
    // in the system
    FuncGroupId foundId = GetFuncGroupId(FG_name);
    if (FuncGroupId::INVALID == foundId)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // since we got a valid id, this check is a little redundant
    uint32_t index = GetIndexFromGroupId(foundId);

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as index is in valid range. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    if ((index >= m_usedFunctionGroups) || (index >= utils::MAX_FUNC_GROUP))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    data[index].ResetAllFields();

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("FuncGroupData::FuncGroup_Remove %s removed", FG_name));
    log::Log(Severity::CT_DEBUG, log_message.AsStr());

    return StdReturnType::OK;
}

FuncGroupStateId FuncGroupData::FuncGroupState_GetOrCreate(const char* FGState_name, FuncGroupId foundId)
{
    if (FuncGroupId::INVALID == foundId)
    {
        // Group does not exist. Cancel.
        return FuncGroupStateId::INVALID;
    }
    else if (nullptr == FGState_name) // Check for nullptr
    {
        return FuncGroupStateId::INVALID;
    }

    uint32_t const index_value = GetIndexFromGroupId(foundId);

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as index is in valid range. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    if ((index_value >= m_usedFunctionGroups) || (index_value >= utils::MAX_FUNC_GROUP))
    {
        return FuncGroupStateId::INVALID;
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on
    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("FuncGroupData::FuncGroupState_GetOrCreate %s", FGState_name));
    log::Log(Severity::CT_DEBUG, log_message.AsStr());

    utils::String<utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH> auxiliaryString;
    static_cast<void>(auxiliaryString.TrySetNonEmptyStr(FGState_name));

    fga::FuncGroupName shortFgName;
    static_cast<void>(shortFgName.TrySetNonEmptyStr(auxiliaryString.TryFindReverse('/')));

    if (strcmp(shortFgName.AsStr(), "/Startup") == 0)
    {
        strncpy(machineFgDataMap->StartupState, FGState_name, sizeof(machineFgDataMap->StartupState) - 1U);
        machineFgDataMap->StartupState[sizeof(machineFgDataMap->StartupState) - 1U] = '\0';
    }
    else
    {
        // do nothing
    }

    return data[index_value].AddStateToGroup(FGState_name);
}

StdReturnType FuncGroupData::FuncGroupState_Remove(const char* FGState_name, FuncGroupId foundId)
{
    if (FuncGroupId::INVALID == foundId)
    {
        // Group does not exist. Cancel.
        return StdReturnType::GENERAL_ERROR;
    }
    uint32_t const index_value = GetIndexFromGroupId(foundId);
    if ((index_value >= m_usedFunctionGroups) || (index_value >= utils::MAX_FUNC_GROUP))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("FuncGroupData::FuncGroupState_Remove %s", FGState_name));
    log::Log(Severity::CT_DEBUG, log_message.AsStr());

    return data[index_value].RemoveStateFromGroup(FGState_name);
}

StdReturnType FuncGroupData::GetListOfFuncGroupIds(
        FuncGroupId f_pFuncGroupIdList[], uint32_t* f_pFuncGroupIdListSize, uint32_t f_funcGroupIdListMaxSize) const
{
    if ((f_funcGroupIdListMaxSize < m_usedFunctionGroups) || (nullptr == f_pFuncGroupIdList) || (nullptr == f_pFuncGroupIdListSize))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    for (uint32_t i = 0U; i < m_usedFunctionGroups; i++)
    {
        f_pFuncGroupIdList[i] = GetGroupIdFromIndex(i);
    }
    *f_pFuncGroupIdListSize = m_usedFunctionGroups;

    log::Log(Severity::CT_DEBUG, "FuncGroupData::GetListOfIds - successfully executed");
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

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FuncGroupData::GetListOfStateIds(
        FuncGroupId f_funcGroupId,
        FuncGroupStateId* f_pFuncGroupStateIdList,
        uint32_t* f_pFuncGroupStateIdListSize,
        uint32_t f_funcGroupStateIdListMaxSize)
{
    uint32_t fgIndex = GetIndexFromGroupId(f_funcGroupId);
    if (fgIndex == utils::MAX_FUNC_GROUP)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    return data[fgIndex].GetListOfStateIDs(f_pFuncGroupStateIdList, f_pFuncGroupStateIdListSize, f_funcGroupStateIdListMaxSize);
}

StdReturnType FuncGroupData::CheckDependencyError(FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application)
{
    uint32_t const index_value = GetIndexFromGroupId(funcGroupId);
    if ((index_value >= m_usedFunctionGroups) || (index_value >= utils::MAX_FUNC_GROUP))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return data[index_value].CheckDependencyError(state, application);
}
} // namespace mfe
} // namespace exm
