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
/// @file      FuncGroupStateDefinition.cpp
/// @brief     Declaration/Definition of FuncGroupStateDefinition
/// @author    baetz
//====================================================================================
#include "mfe/FuncGroupStateDefinition.hpp"
#include "utils/c/string.hpp" //wrapper to prevent direct inclusion of libc headers
#include "ara/core/string.h"
#include "log/ILog.hpp"

namespace exm
{

namespace mfe
{

FuncGroupStateDefinition::FuncGroupStateDefinition() : name(), referencedApplications{AppInstId::INVALID}, usedAppInstances(0U) {}

StdReturnType FuncGroupStateDefinition::SetFuncGroupStateName(const char* funcGroupStateName)
{
    TRY(name.TrySetNonEmptyStr(funcGroupStateName));
    return StdReturnType::OK;
}

StdReturnType FuncGroupStateDefinition::GetFuncGroupStateName(fga::FuncGroupStateArPath& funcGroupStateName)
{
    // Copy length and NULL at end of string.
    TRY(funcGroupStateName.TrySetNonEmptyStr(name));
    return StdReturnType::OK;
}

bool FuncGroupStateDefinition::HasName(const char* stateName)
{
    if (nullptr == stateName)
    {
        return false;
    }

    return (name.Eq(stateName));
}

StdReturnType FuncGroupStateDefinition::GetAppIndexById(AppInstId id, int& index)
{
    if (id < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    for (uint32_t i = 0U; i < usedAppInstances; ++i)
    {
        if (referencedApplications[i] == id)
        {
            index = static_cast<int>(i);
            return StdReturnType::OK;
        }
    }

    return StdReturnType::INVALID_ARGUMENTS;
}

bool FuncGroupStateDefinition::ApplicationInFunctionGroupState(AppInstId application)
{
    for (uint32_t i = 0U; i < usedAppInstances; ++i)
    {
        if (referencedApplications[i] == application)
        {
            return true;
        }
    }
    return false;
}

StdReturnType FuncGroupStateDefinition::AddApplication(AppInstId application)
{
    if (application < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    if (usedAppInstances >= MAX_APPLICATIONS_PER_FG_STATE)
    {
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }

    if (!ApplicationInFunctionGroupState(application))
    {
        referencedApplications[usedAppInstances] = application;
        usedAppInstances++;
    }
    else
    {
        fga::FuncGroupStateArPath stateName;
        // improve return value handling.
        static_cast<void>(GetFuncGroupStateName(stateName));

        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FuncGroupStateDefinition::AddApplication - application already present in state(%s), ignoring state", stateName.AsStr()));

        log::Log(Severity::INFO, log_message.AsStr());
    }

    return StdReturnType::OK;
}

StdReturnType FuncGroupStateDefinition::RemoveApplication(AppInstId application)
{
    if (application < AppInstId::FIRST_VALID_ID)
    {
        log::Log(Severity::ERROR, "FuncGroupStateDefinition::RemoveApplication() - Invalid application id");
        return StdReturnType::INVALID_ARGUMENTS;
    }
    if (usedAppInstances >= MAX_APPLICATIONS_PER_FG_STATE)
    {
        return StdReturnType::FATAL_ERROR;
    }
    int index{};
    StdReturnType status = GetAppIndexById(application, index);
    if (status != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "FuncGroupStateDefinition::RemoveApplication() - Couldn't get app index by id");
        return StdReturnType::INVALID_ARGUMENTS;
    }
    // coverity[autosar_cpp14_a5_2_5_violation:FALSE] In the design, it is ensured that overruns do not occur.
    // coverity[cert_str31_c_violation:FALSE] In the design, it is ensured that overruns do not occur.
    // coverity[cert_str50_cpp_violation:FALSE] In the design, it is ensured that overruns do not occur.
    referencedApplications[index] = AppInstId::INVALID;
    // NOTE(Sarmis) shift everything form the right of index, by 1 to the left
    // to keep everything contiguous, this way new apps can be added the old way.

    for (uint32_t i = static_cast<uint32_t>(index); i < usedAppInstances - 1U; ++i)
    {
        referencedApplications[i] = referencedApplications[i + 1U];
    }
    --usedAppInstances;

    return StdReturnType::OK;
}

StdReturnType FuncGroupStateDefinition::GetListOfAppInstanceIDs(
        AppInstId* const appInstIdList, uint32_t* appInstIdListSize, uint32_t appInstIdListMaxSize)
{
    if ((appInstIdListMaxSize < usedAppInstances) || (nullptr == appInstIdList) || (nullptr == appInstIdListSize))
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FuncGroupStateDefinition::GetListOfAppInstanceIDs() - Cannot copy array of size %u  into something that can only hold %u",
                usedAppInstances,
                appInstIdListMaxSize));

        log::Log(Severity::ERROR, log_message.AsStr());
        return StdReturnType::INVALID_ARGUMENTS;
    }
    (void)memcpy(appInstIdList, referencedApplications, sizeof(AppInstId) * usedAppInstances);
    *appInstIdListSize = usedAppInstances;
    return StdReturnType::OK;
}

StdReturnType FuncGroupStateDefinition::GetUniqueListOfAppInstanceIDs(
        AppInstId appInstIdList[], uint32_t* appInstIdListSize, uint32_t appInstIdListMaxSize)
{
    if ((appInstIdListMaxSize < usedAppInstances) || (nullptr == appInstIdList) || (nullptr == appInstIdListSize))
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FuncGroupStateDefinition::GetUniqueListOfAppInstanceIDs() - Cannot copy array of size %u into something that can only "
                "hold %u",
                usedAppInstances,
                appInstIdListMaxSize));

        log::Log(Severity::ERROR, log_message.AsStr());
        return StdReturnType::INVALID_ARGUMENTS;
    }
    const uint32_t beforeAppInstIdListSize{*appInstIdListSize};
    for (uint32_t i{0U}; i < usedAppInstances; ++i)
    {
        bool alreadyListed{false};
        for (uint32_t j{0U}; j < beforeAppInstIdListSize; ++j)
        {
            if (referencedApplications[i] == appInstIdList[j])
            {
                // already listed.
                alreadyListed = true;
                break;
            }
        }
        if (!alreadyListed)
        {
            if (appInstIdListMaxSize <= *appInstIdListSize)
            {
                log::Log(Severity::ERROR, "FuncGroupStateDefinition::GetUniqueListOfAppInstanceIDs() - Invalid application id list");
                return StdReturnType::INSUFFICIENT_RESOURCES;
            }
            appInstIdList[*appInstIdListSize] = referencedApplications[i];
            (*appInstIdListSize)++;
        }
    }
    return StdReturnType::OK;
}

void FuncGroupStateDefinition::ResetAllFields()
{
    name.Clear();
    for (uint32_t i = 0U; i < MAX_APPLICATIONS_PER_FG_STATE; ++i)
    {
        referencedApplications[i] = AppInstId::INVALID;
    }
    usedAppInstances = 0U;
}

StdReturnType FuncGroupStateDefinition::CheckDependencyError(AppInstId application)
{
    fga::FuncGroupStateArPath stateName;
    // improve return value handling.
    static_cast<void>(GetFuncGroupStateName(stateName));

    if (application < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    if (usedAppInstances >= MAX_APPLICATIONS_PER_FG_STATE)
    {
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }
    if (!ApplicationInFunctionGroupState(application)) // SWS_EM_01001
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FuncGroupStateDefinition::CheckDependencyError - Dependent application not present in state(%s)", stateName.AsStr()));

        log::Log(Severity::ERROR, log_message.AsStr());
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FuncGroupStateDefinition::CheckDependencyError - application is  present in state(%s)", stateName.AsStr()));

        log::Log(Severity::INFO, log_message.AsStr());
    }

    return StdReturnType::OK;
}

} // namespace mfe
} // namespace exm
