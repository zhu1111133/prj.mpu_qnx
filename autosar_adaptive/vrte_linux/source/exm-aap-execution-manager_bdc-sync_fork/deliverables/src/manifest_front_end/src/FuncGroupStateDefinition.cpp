//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      FuncGroupStateDefinition.cpp
/// @brief     Declaration/Definition of FuncGroupStateDefinition
/// @author    baetz
//=============================================================================
#include "mfe/FuncGroupStateDefinition.hpp"
#include "utils/c/string.hpp"          //wrapper to prevent direct inclusion of libc headers

namespace exm
{

namespace mfe
{

FuncGroupStateDefinition::FuncGroupStateDefinition()
    : name(), referencedApplications{ AppInstId::INVALID }, usedAppInstances(0U)
{}

FuncGroupStateDefinition::~FuncGroupStateDefinition() {}

StdReturnType FuncGroupStateDefinition::SetFuncGroupStateName(const char* funcGroupStateName)
{
    TRY(name.TrySetNonEmptyStr(funcGroupStateName));
    return StdReturnType::OK;
}

StdReturnType
FuncGroupStateDefinition::GetFuncGroupStateName(fga::FuncGroupStateName& funcGroupStateName)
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

StdReturnType FuncGroupStateDefinition::GetAppIndexById(AppInstId id, int* index){
    if (id < AppInstId::FIRST_VALID_ID) {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    for(uint32_t i = 0; i < usedAppInstances; ++i){
        if(referencedApplications[i] == id){
            *index = i;
            return StdReturnType::OK;
        }
    }
    
    return StdReturnType::INVALID_ARGUMENTS;
}

bool FuncGroupStateDefinition::ApplicationInFunctionGroupState(AppInstId application){
    for(uint32_t i = 0; i < usedAppInstances; ++i){
        if(referencedApplications[i] == application){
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

    if(!ApplicationInFunctionGroupState(application)){
        referencedApplications[usedAppInstances] = application;
        usedAppInstances++;
    } else {
        fga::FuncGroupStateName stateName;
        // improve return value handling.
        static_cast<void>(GetFuncGroupStateName(stateName));

        log::Log(Severity::INFO, "FuncGroupStateDefinition::AddApplication - application already present in state(%s), ignoring state", stateName.AsStr());
    }

    return StdReturnType::OK;
}

StdReturnType FuncGroupStateDefinition::RemoveApplication(AppInstId application) {
    if (application < AppInstId::FIRST_VALID_ID)
    {
        log::Log(Severity::ERROR, "FuncGroupStateDefinition::RemoveApplication() - Invalid application id");
        return StdReturnType::INVALID_ARGUMENTS;
    }

    int index;
    StdReturnType status = GetAppIndexById(application, &index);
    if(status != StdReturnType::OK){
        log::Log(Severity::ERROR, "FuncGroupStateDefinition::RemoveApplication() - Couldn't get app index by id");
        return StdReturnType::INVALID_ARGUMENTS;
    }

    referencedApplications[index] = AppInstId::INVALID;
    // NOTE(Sarmis) shift everything form the right of index, by 1 to the left
    // to keep everything contiguous, this way new apps can be added the old way.

    for(uint32_t i = index; i < usedAppInstances - 1; ++i){
        referencedApplications[i] = referencedApplications[i + 1];
    }
    --usedAppInstances;

    return StdReturnType::OK;
}

StdReturnType FuncGroupStateDefinition::GetListOfAppInstanceIDs(
    AppInstId* const appInstIdList, uint32_t* appInstIdListSize, uint32_t appInstIdListMaxSize)
{
    if ((appInstIdListMaxSize < usedAppInstances) || (nullptr == appInstIdList)
        || (nullptr == appInstIdListSize))
    {
        log::Log(Severity::ERROR, "FuncGroupStateDefinition::GetListOfAppInstanceIDs() - Cannot copy array of size %d into something that can only hold %d", usedAppInstances, appInstIdListMaxSize);
        return StdReturnType::INVALID_ARGUMENTS;
    }
    (void)memcpy(appInstIdList, referencedApplications, sizeof(AppInstId) * usedAppInstances);
    *appInstIdListSize = usedAppInstances;
    return StdReturnType::OK;
}

void FuncGroupStateDefinition::ResetAllFields(){
    name.Clear();
    for(uint32_t i = 0; i < MAX_APPLICATIONS_PER_FG_STATE; ++i){
        referencedApplications[i] = AppInstId::INVALID;
    }
    usedAppInstances = 0U;    
}

StdReturnType FuncGroupStateDefinition::CheckDependencyError(AppInstId application)
{
    fga::FuncGroupStateName stateName;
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
    if(!ApplicationInFunctionGroupState(application)) // SWS_EM_01001
    {
        
        log::Log(Severity::ERROR, "FuncGroupStateDefinition::CheckDependencyError - Dependent application not present in state(%s), Dependency Error", stateName.AsStr());
        return StdReturnType::GENERAL_ERROR;
    } 
    else 
    {
        

        log::Log(Severity::INFO, "FuncGroupStateDefinition::CheckDependencyError - application is  present in state(%s), ", stateName.AsStr());
    }

    return StdReturnType::OK;
}

} // namespace mfe
} // namespace exm
