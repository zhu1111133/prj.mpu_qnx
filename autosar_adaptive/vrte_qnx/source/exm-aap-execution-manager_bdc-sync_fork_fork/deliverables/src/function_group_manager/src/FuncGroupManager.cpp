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

/// @file      FuncGroupManager.cpp
/// @brief     Function Group Manager Implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Schwager

#include "fgm/FuncGroupManager.hpp"
#include "fgm/FuncGroup.hpp"
#include "ara/core/string.h"
#include "log/Debug.hpp"
#include "log/ILog.hpp"

namespace exm
{
FuncGroupManager::FuncGroupManager(
        fga::IFuncGroupStaticDataAccessor& funcGroupStaticDataAccessor,
        IAppInstanceWorker& appInstanceLauncher,
        rep::ICriticalError& setErrorReporter)
        : IFuncGroup(),
          appInstanceController(appInstanceLauncher, funcGroupStaticDataAccessor, funcGroupContainer, setErrorReporter),
          // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
          funcGroupContainer(appInstanceController, funcGroupStaticDataAccessor, setErrorReporter),
          errorReporter(setErrorReporter)
{
    static_cast<void>(funcGroupContainer);
}

/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType FuncGroupManager::SetState(const FuncGroupId& group, const FuncGroupStateId& state, IFuncGroupNotificator& callback)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    if (FuncGroupId::INVALID == group)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroupManager::SetState(group=%d, state=%d) - Group is invalid",
                static_cast<int32_t>(group),
                static_cast<int32_t>(state)));

        log::Log(Severity::ERROR, log_message.AsStr());
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else if (FuncGroupStateId::INVALID == state)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroupManager::SetState(group=%d, state=%d) - State is invalid",
                static_cast<int32_t>(group),
                static_cast<int32_t>(state)));

        log::Log(Severity::ERROR, log_message.AsStr());
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else
    {
        fgm::FuncGroup* fg = nullptr;
        rv = funcGroupContainer.GetFuncGroupInstance(group, fg);
        if (rv != StdReturnType::OK)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "FGM::FuncGroupManager::SetState(group=%d, state=%d) - Could not get FuncGroupInstance",
                    static_cast<int32_t>(group),
                    static_cast<int32_t>(state)));

            log::Log(Severity::ERROR, log_message.AsStr());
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
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "FGM::FuncGroupManager::SetState(group=%d, state=%d) - FuncGroup->SetState() failed",
                        static_cast<int32_t>(group),
                        static_cast<int32_t>(state)));

                log::Log(Severity::ERROR, log_message.AsStr());
            }
            else
            {
                log::Log(Severity::CT_DEBUG, "FuncGroupManager::SetState successfully executed");
            }
        }
    }

    return rv;
}

StdReturnType FuncGroupManager::GetState(const FuncGroupId& group, FuncGroupStateId* const state)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    if (nullptr == state)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroupManager::GetState(group=%d) - state is invalid", static_cast<int32_t>(group)));

        log::Log(Severity::ERROR, log_message.AsStr());
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else if (FuncGroupId::INVALID == group)
    {
        *state = FuncGroupStateId::INVALID;
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroupManager::GetState(group=%d) - Group is invalid", static_cast<int32_t>(group)));

        log::Log(Severity::ERROR, log_message.AsStr());
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else
    {
        fgm::FuncGroup* fg = nullptr;
        rv = funcGroupContainer.GetFuncGroupInstance(group, fg);
        if (rv != StdReturnType::OK)
        {
            *state = FuncGroupStateId::INVALID;
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "FGM::FuncGroupManager::GetState(group=%d) - Could not get FuncGroupInstance", static_cast<int32_t>(group)));

            log::Log(Severity::ERROR, log_message.AsStr());
        }
        else
        {
            rv = fg->GetState(state);

// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT can not cover true state as GetState cannot be forced to fail.Uncovered route is reviewed that it matches design>
            #    pragma CTC SKIP
            #endif

            if (StdReturnType::OK != rv)
            {
                *state = FuncGroupStateId::INVALID;
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "FGM::FuncGroupManager::GetState(group=%d) - FuncGroup->GetState() failed", static_cast<int32_t>(group)));

                log::Log(Severity::ERROR, log_message.AsStr());
            }
            
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on

            else
            {
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "FGM::FuncGroupManager::GetState(group=%d) - State: ", static_cast<int32_t>(group), static_cast<int32_t>(*state)));

                log::Log(Severity::DEBUG, log_message.AsStr());
                rv = StdReturnType::OK;
                log::Log(Severity::CT_DEBUG, "FuncGroupManager::GetState successfully executed");
            }
        }
    }
    return rv;
}

StdReturnType FuncGroupManager::GetExecutionError(const FuncGroupId& group, AppInstId& processId)
{
    FuncGroupStateId state = FuncGroupStateId::INVALID;
    StdReturnType rv = GetState(group, &state);
    if ((StdReturnType::OK != rv))
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroupManager::GetExecutionError(group = %d) - Could not get State of function group",
                static_cast<int32_t>(group)));

        log::Log(Severity::ERROR, log_message.AsStr());

        return StdReturnType::GENERAL_ERROR;
    }
    if (state != FuncGroupStateId::ERROR)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroupManager::GetExecutionError(group = %d) - FunctionGroup is not in error state", static_cast<int32_t>(group)));

        log::Log(Severity::INFO, log_message.AsStr());

        return StdReturnType::INVALID_ARGUMENTS;
    }

    fgm::FuncGroup* fg = nullptr;
    rv = funcGroupContainer.GetFuncGroupInstance(group, fg);

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as GetFuncGroupInstance cannot be forced to fail.Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    if (rv != StdReturnType::OK)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroupManager::GetExecutionError(group = %d) - Could not get FuncGroupInstance", static_cast<int32_t>(group)));

        log::Log(Severity::ERROR, log_message.AsStr());

        return StdReturnType::GENERAL_ERROR;
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    processId = fg->GetFailedAppInstId();
    log::Log(Severity::CT_DEBUG, "FuncGroupManager::GetExecutionError successfully executed");
    return StdReturnType::OK;
}

StdReturnType FuncGroupManager::GetTransitionErrorCause(const FuncGroupId& group, ::bosch::vrte::exm::StateClientResult& cause)
{
    FuncGroupStateId state = FuncGroupStateId::INVALID;
    StdReturnType rv = GetState(group, &state);
    if ((StdReturnType::OK != rv))
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroupManager::GetTransitionErrorCause(group = %d) - Could not get State of function group",
                static_cast<int32_t>(group)));

        log::Log(Severity::ERROR, log_message.AsStr());

        return StdReturnType::GENERAL_ERROR;
    }
    if (state != FuncGroupStateId::ERROR)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroupManager::GetTransitionErrorCause(group = %d) - FunctionGroup is not in error state",
                static_cast<int32_t>(group)));

        log::Log(Severity::INFO, log_message.AsStr());

        return StdReturnType::INVALID_ARGUMENTS;
    }

    fgm::FuncGroup* fg = nullptr;
    rv = funcGroupContainer.GetFuncGroupInstance(group, fg);

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as GetFuncGroupInstance cannot be forced to fail.Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    if (rv != StdReturnType::OK)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroupManager::GetTransitionErrorCause(group = %d) - Could not get FuncGroupInstance",
                static_cast<int32_t>(group)));

        log::Log(Severity::ERROR, log_message.AsStr());

        return StdReturnType::GENERAL_ERROR;
    }
    
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    cause = fg->GetTransitionErrorCause();

    return StdReturnType::OK;
}

StdReturnType FuncGroupManager::GetMachineFGStartupErrorCause(FuncGroupId group, ::bosch::vrte::exm::StateClientResult& cause)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    if (FuncGroupId::INVALID == group)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroupManager::GetMachineFGStartupErrorCause(group=%d) - Group is invalid", static_cast<int32_t>(group)));

        log::Log(Severity::ERROR, log_message.AsStr());
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else
    {
        fgm::FuncGroup* fg = nullptr;
        rv = funcGroupContainer.GetFuncGroupInstance(group, fg);
        if (rv != StdReturnType::OK)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "FGM::FuncGroupManager::GetMachineFGStartupErrorCause(group=%d) - Could not get FuncGroupInstance",
                    static_cast<int32_t>(group)));

            log::Log(Severity::ERROR, log_message.AsStr());
        }
        else
        {
            rv = fg->GetMachineFGStartupErrorCause(cause);
            if (rv == StdReturnType::INVALID_STATE)
            {
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "FGM::FuncGroupManager::GetMachineFGStartupErrorCause(group=%d) - MachineFG.Startup is processing",
                        static_cast<int32_t>(group)));

                log::Log(Severity::DEBUG, log_message.AsStr());
            }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION < UT cannot cover else if condition as GetMachineFGStartupErrorCause can never return something other than \
                        StdReturnType::INVALID_STATE                                                                              \
        or StdReturnType::OK.Uncovered route is reviewed to match the design>
#pragma CTC SKIP
#endif

            else if (rv != StdReturnType::OK)
            {
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "FGM::FuncGroupManager::GetMachineFGStartupErrorCause(group=%d) - FuncGroup->GetMachineFGStartupErrorCause() "
                        "failed",
                        static_cast<int32_t>(group)));

                log::Log(Severity::ERROR, log_message.AsStr());
            }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ENDSKIP
#endif

            else
            {
                log::Log(Severity::CT_DEBUG, "FuncGroupManager::GetMachineFGStartupErrorCause successfully executed");
            }
        }
    }
    return rv;
}

StdReturnType FuncGroupManager::SetMachineFGStartupResult(FuncGroupId group, ::bosch::vrte::exm::StateClientResult cause)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    if (FuncGroupId::INVALID == group)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroupManager::SetMachineFGStartupResult(group=%d) - Group is invalid", static_cast<int32_t>(group)));

        log::Log(Severity::ERROR, log_message.AsStr());
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else
    {
        fgm::FuncGroup* fg = nullptr;
        rv = funcGroupContainer.GetFuncGroupInstance(group, fg);
        if (rv != StdReturnType::OK)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "FGM::FuncGroupManager::SetMachineFGStartupResult(group=%d) - Could not get FuncGroupInstance",
                    static_cast<int32_t>(group)));

            log::Log(Severity::ERROR, log_message.AsStr());
        }
        else
        {
            fg->SetMachineFGStartupResult(cause);
            rv = StdReturnType::OK;
            log::Log(Severity::CT_DEBUG, "FuncGroupManager::SetMachineFGStartupResult successfully executed");
        }
    }
    return rv;
}

StdReturnType FuncGroupManager::SetAppPropertiesAccessor(
        apl::IAppInstPropertiesAccessor& processAccessor, const FuncGroupId funcGroupId, fga::IFuncGroupUniqueIdTranslator& translator)
{
    fgm::FuncGroup* fg = nullptr;
    StdReturnType rv = funcGroupContainer.GetFuncGroupInstance(funcGroupId, fg);

    if (rv != StdReturnType::OK)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroupManager::SetAppPropertiesAccessor(group = %d) - Could not get FuncGroupInstance",
                static_cast<int32_t>(funcGroupId)));

        log::Log(Severity::ERROR, log_message.AsStr());

        return StdReturnType::GENERAL_ERROR;
    }

    fga::FuncGroupArPath funcGroupName;

    rv = translator.GetFuncGroup(funcGroupId, funcGroupName);

    if (rv != StdReturnType::OK)
    {
        log::Log(Severity::DEBUG, "FuncGroupManager::SetAppPropertiesAccessor - unable to get function group name.");
    }
    else
    {
        log::Log(Severity::CT_DEBUG, "FuncGroupManager::SetAppPropertiesAccessor successfully executed");
        return fg->SetAppPropertiesAccessor(processAccessor, funcGroupName);
    }

    return StdReturnType::OK;
}

} /* namespace exm */
