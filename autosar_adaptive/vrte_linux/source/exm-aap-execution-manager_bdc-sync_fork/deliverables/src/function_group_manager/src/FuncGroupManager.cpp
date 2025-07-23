//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      FuncGroupManager.cpp
/// @brief     Function Group Manager Implementation
/// @copyright Robert Bosch GmbH  2018
/// @author    Christopher Schwager


#include "fgm/FuncGroupManager.hpp"
#include "fgm/FuncGroup.hpp"

#include "log/Debug.hpp"

namespace exm
{

FuncGroupManager::FuncGroupManager(
        fga::IFuncGroupStaticDataAccessor &funcGroupStaticDataAccessor,
        IAppInstanceWorker &appInstanceLauncher,
        rep::ICriticalError &setErrorReporter) :
        IFuncGroup(), appInstanceController(appInstanceLauncher, funcGroupStaticDataAccessor,
                funcGroupContainer, setErrorReporter), funcGroupContainer(
                appInstanceController, funcGroupStaticDataAccessor,
                setErrorReporter), errorReporter(setErrorReporter)
{
    static_cast<void>(funcGroupContainer);
}

FuncGroupManager::~FuncGroupManager()
{
    // intentionally left empty
}

StdReturnType FuncGroupManager::SetState(const FuncGroupId &group,
        const FuncGroupStateId &state, IFuncGroupNotificator& callback)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    fgm::FuncGroup * fg = nullptr;

    if (FuncGroupId::INVALID == group)
    {
        log::Log(Severity::ERROR, "FGM::FuncGroupManager::SetState(group=%d, state=%d) - Group is invalid",
                static_cast<int32_t>(group), static_cast<int32_t>(state));
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else if (FuncGroupStateId::INVALID == state)
    {
        log::Log(Severity::ERROR, "FGM::FuncGroupManager::SetState(group=%d, state=%d) - State is invalid",
                static_cast<int32_t>(group), static_cast<int32_t>(state));
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else
    {
        rv = funcGroupContainer.GetFuncGroupInstance(group, &fg);
        if (rv != StdReturnType::OK)
        {
            log::Log(Severity::ERROR, "FGM::FuncGroupManager::SetState(group=%d, state=%d) - Could not get FuncGroupInstance",
                    static_cast<int32_t>(group), static_cast<int32_t>(state));
        }
        else
        {
            rv = fg->SetState(state, callback);
            if (rv == StdReturnType::NOT_APPLICABLE)
            {
                // the StdReturnType::NOT_APPLICABLE value is used to signal the kInTransitionToSameState error has occured
                log::Log(Severity::DEBUG, "FGM::FuncGroupManager::SetState() returned kInTransitionToSameState!");
            }
            else if (rv != StdReturnType::OK)
            {
                log::Log(Severity::ERROR, "FGM::FuncGroupManager::SetState(group=%d, state=%d) - FuncGroup->SetState() failed",
                        static_cast<int32_t>(group), static_cast<int32_t>(state));
            }
        }
    }

    return rv;
}

StdReturnType FuncGroupManager::GetState(const FuncGroupId &group,
        FuncGroupStateId * const state)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    fgm::FuncGroup * fg = nullptr;

    if (nullptr == state)
    {
        log::Log(Severity::ERROR, "FGM::FuncGroupManager::GetState(group=%d) - state is invalid",
                static_cast<int32_t>(group));
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else if (FuncGroupId::INVALID == group)
    {
        *state = FuncGroupStateId::INVALID;
        log::Log(Severity::ERROR, "FGM::FuncGroupManager::GetState(group=%d) - Group is invalid",
                static_cast<int32_t>(group));
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else
    {
        rv = funcGroupContainer.GetFuncGroupInstance(group, &fg);
        if (rv != StdReturnType::OK)
        {
            *state = FuncGroupStateId::INVALID;
            log::Log(Severity::ERROR, "FGM::FuncGroupManager::GetState(group=%d) - Could not get FuncGroupInstance",
                    static_cast<int32_t>(group));
        }
        else
        {
            rv = fg->GetState(state);
            if (StdReturnType::OK != rv)
            {
                *state = FuncGroupStateId::INVALID;
                log::Log(Severity::ERROR, "FGM::FuncGroupManager::GetState(group=%d) - FuncGroup->GetState() failed",
                        static_cast<int32_t>(group));
            }
            else
            {
                log::Log(Severity::DEBUG,"FGM::FuncGroupManager::GetState(group=%d) - State: %d",
                        static_cast<int32_t>(group), static_cast<int32_t>(*state));
                rv = StdReturnType::OK;
            }
        }
    }
    return rv;
}

StdReturnType FuncGroupManager::GetExecutionError(const FuncGroupId &group, AppInstId &processId)
{
    FuncGroupStateId state = FuncGroupStateId::INVALID;
    StdReturnType rv = GetState(group, &state);
    if((StdReturnType::OK != rv))
    {
        log::Log(Severity::ERROR, "FGM::FuncGroupManager::GetExecutionError(group = %d) - Could not get State of function group",
                static_cast<int32_t>(group));
                
        return StdReturnType::GENERAL_ERROR;
    }
    if( state != FuncGroupStateId::ERROR )
    {
        log::Log(Severity::INFO, "FGM::FuncGroupManager::GetExecutionError(group = %d) - FunctionGroup is not in error state",
                static_cast<int32_t>(group));
                
        return StdReturnType::INVALID_ARGUMENTS;
    }
    
    fgm::FuncGroup * fg = nullptr;
    rv = funcGroupContainer.GetFuncGroupInstance(group, &fg);

    if (rv != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "FGM::FuncGroupManager::GetExecutionError(group = %d) - Could not get FuncGroupInstance",
                static_cast<int32_t>(group));

        return StdReturnType::GENERAL_ERROR;
    }

    processId = fg->GetFailedAppInstId();
    return StdReturnType::OK;

}

StdReturnType FuncGroupManager::GetTransitionErrorCause(const FuncGroupId &group, ::bosch::vrte::exm::StateClientResult& cause){
    FuncGroupStateId state = FuncGroupStateId::INVALID;
    StdReturnType rv = GetState(group, &state);
    if((StdReturnType::OK != rv))
    {
        log::Log(Severity::ERROR, "FGM::FuncGroupManager::GetTransitionErrorCause(group = %d) - Could not get State of function group",
                static_cast<int32_t>(group));
                
        return StdReturnType::GENERAL_ERROR;
    }
    if( state != FuncGroupStateId::ERROR )
    {
        log::Log(Severity::INFO, "FGM::FuncGroupManager::GetTransitionErrorCause(group = %d) - FunctionGroup is not in error state",
                static_cast<int32_t>(group));
                
        return StdReturnType::INVALID_ARGUMENTS;
    }
    
    fgm::FuncGroup * fg = nullptr;
    rv = funcGroupContainer.GetFuncGroupInstance(group, &fg);

    if (rv != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "FGM::FuncGroupManager::GetTransitionErrorCause(group = %d) - Could not get FuncGroupInstance",
                static_cast<int32_t>(group));

        return StdReturnType::GENERAL_ERROR;
    }

    cause = fg->GetTransitionErrorCause();

    return StdReturnType::OK;
}

StdReturnType FuncGroupManager::GetMachineFGStartupErrorCause(FuncGroupId group, ::bosch::vrte::exm::StateClientResult& cause)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    fgm::FuncGroup * fg = nullptr;

    if (FuncGroupId::INVALID == group)
    {
        log::Log(Severity::ERROR, "FGM::FuncGroupManager::GetMachineFGStartupErrorCause(group=%d) - Group is invalid",
                static_cast<int32_t>(group));
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else
    {
        rv = funcGroupContainer.GetFuncGroupInstance(group, &fg);
        if (rv != StdReturnType::OK)
        {
            log::Log(Severity::ERROR, "FGM::FuncGroupManager::GetMachineFGStartupErrorCause(group=%d) - Could not get FuncGroupInstance",
                    static_cast<int32_t>(group));
        }
        else
        {
            rv = fg->GetMachineFGStartupErrorCause(cause);
            if ( rv == StdReturnType::INVALID_STATE)
            {
                log::Log(Severity::DEBUG, "FGM::FuncGroupManager::GetMachineFGStartupErrorCause(group=%d) - MachineFG.Startup is processing",
                        static_cast<int32_t>(group));
            }
            else if (rv != StdReturnType::OK)
            {
                log::Log(Severity::ERROR, "FGM::FuncGroupManager::GetMachineFGStartupErrorCause(group=%d) - FuncGroup->GetMachineFGStartupErrorCause() failed",
                        static_cast<int32_t>(group));
            }
            else
            {
                // do nothing
            }
        }
    }
    return rv;
}

StdReturnType FuncGroupManager::SetMachineFGStartupResult(FuncGroupId group, ::bosch::vrte::exm::StateClientResult cause)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    fgm::FuncGroup * fg = nullptr;

    if (FuncGroupId::INVALID == group)
    {
        log::Log(Severity::ERROR, "FGM::FuncGroupManager::SetMachineFGStartupResult(group=%d) - Group is invalid",
                static_cast<int32_t>(group));
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else
    {
        rv = funcGroupContainer.GetFuncGroupInstance(group, &fg);
        if (rv != StdReturnType::OK)
        {
            log::Log(Severity::ERROR, "FGM::FuncGroupManager::SetMachineFGStartupResult(group=%d) - Could not get FuncGroupInstance",
                    static_cast<int32_t>(group));
        }
        else
        {
            rv = fg->SetMachineFGStartupResult(cause);
            if (rv != StdReturnType::OK)
            {
                log::Log(Severity::ERROR, "FGM::FuncGroupManager::SetMachineFGStartupResult(group=%d, cause=%d) - FuncGroup->SetMachineFGStartupResult() failed",
                        static_cast<int32_t>(group), static_cast<int32_t>(cause));
            }
        }
    }
    return rv;
}

} /* namespace exm */
