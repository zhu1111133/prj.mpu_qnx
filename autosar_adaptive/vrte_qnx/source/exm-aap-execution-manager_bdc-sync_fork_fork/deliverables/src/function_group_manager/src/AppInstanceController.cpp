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

/// @file      AppInstanceController.cpp
/// @brief     Function Group Container Implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Schwager

#include "fgm/AppInstanceController.hpp"
#include "fgm/FuncGroup.hpp"
#include "fgm/FuncGroupContainer.hpp"
#include "fgm/FuncGroupManagerConfig.hpp"
#include "log/Debug.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/Try.hpp"
#include "apl/IProcess.hpp"
#include "ara/core/string.h"
#include "log/ILog.hpp"

namespace exm
{
namespace fgm
{

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
AppInstanceController::AppInstanceController(
        IAppInstanceWorker& appInstanceLnchr,
        fga::IFuncGroupStaticDataAccessor& staticDataAccssr,
        FuncGroupContainer& funcGroupCntnr,
        rep::ICriticalError& setErrorReporter)
        : IAppInstanceWorkerNotificator(),
          appInstanceLauncher(appInstanceLnchr),
          staticDataAccessor(staticDataAccssr),
          funcGroupContainer(funcGroupCntnr),
          appInstanceCounters(),
          nextFreeAppInstanceCounter(0U),
          counterGuard(),
          errorReporter(setErrorReporter)
{

    for (uint32_t i = 0U; i < config::noOfSupportedApplicationInstances; i++)
    {
        appInstanceCounters[i].appInstId = AppInstId::INVALID;
        appInstanceCounters[i].noOfFuncGroupRequesters = 0U;
        appInstanceCounters[i].appInstIdIsRunning = false;
    }
}

StdReturnType AppInstanceController::StartAppInst(const AppInstId& appInstId, bool* const alreadyStarted)
{
    uint32_t index = 0U;

    exm::log::MessageString log_message;
    static_cast<void>(
            log_message.TryPrintIntoAsFarAsPossible("FGM::AppInstanceController::StartAppInst(app=%d)", static_cast<Integer>(appInstId)));

    log::Log(Severity::DEBUG, log_message.AsStr());

    if (nullptr == alreadyStarted)
    {
        exm::log::MessageString logMessageAlreadyStartedIsNullptr;
        static_cast<void>(logMessageAlreadyStartedIsNullptr.TryPrintIntoAsFarAsPossible(
                "FGM::AppInstanceController::StartAppInst(app=%d) - alreadyStarted is nullptr.", static_cast<Integer>(appInstId)));

        log::Log(Severity::WARN, logMessageAlreadyStartedIsNullptr.AsStr());
        return StdReturnType::INVALID_ARGUMENTS;
    }
    if (AppInstId::INVALID == appInstId)
    {
        exm::log::MessageString logMessageAppInstIdIsInvalid;
        static_cast<void>(logMessageAppInstIdIsInvalid.TryPrintIntoAsFarAsPossible(
                "FGM::AppInstanceController::StartAppInst(app=%d) - appInstId is INVALID.", static_cast<Integer>(appInstId)));

        log::Log(Severity::WARN, logMessageAppInstIdIsInvalid.AsStr());
        return StdReturnType::INVALID_ARGUMENTS;
    }

    exm::log::MessageString log_message1;
    static_cast<void>(log_message1.TryPrintIntoAsFarAsPossible(
            "FGM::AppInstanceController::StartAppInst(app=%d) - Mutex lock failed.", static_cast<Integer>(appInstId)));

    LOCK_REPORT(counterGuard, errorReporter, StdReturnType::FATAL_ERROR, log_message1.AsStr());

    exm::log::MessageString log_message2;
    static_cast<void>(log_message2.TryPrintIntoAsFarAsPossible(
            "FGM::AppInstanceController::StartAppInst(app=%d) - GetIndexOfAppInstCounter failed.", static_cast<Integer>(appInstId)));

    TRY_MSG(GetOrCreateIndexOfAppInstCounter(appInstId, index), log_message2.AsStr());

    if (true == appInstanceCounters[index].appInstIdIsRunning)
    {
        log::Log(Severity::DEBUG, "FGM::AppInstanceController::StartAppInst - already running");
        appInstanceCounters[index].noOfFuncGroupRequesters++;
        *alreadyStarted = true;
    }
    else if (0U < appInstanceCounters[index].noOfFuncGroupRequesters)
    {
        log::Log(Severity::DEBUG, "FGM::AppInstanceController::StartAppInst - not running but already requested");
        appInstanceCounters[index].noOfFuncGroupRequesters++;
    }
    else
    {
        log::Log(Severity::DEBUG, "FGM::AppInstanceController::StartAppInst - request start from app launcher");
        appInstanceCounters[index].noOfFuncGroupRequesters++;
        *alreadyStarted = false;
        return appInstanceLauncher.StartAppInst(appInstId, this);
    }

    return StdReturnType::OK;
}

StdReturnType AppInstanceController::StartCheckingForUnexpectedTermination(const AppInstId appInstId)
{
    log::Log(Severity::DEBUG, "FGM::AppInstanceController::VerifyUnexpectedTermination");

    if (appInstId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    return appInstanceLauncher.StartCheckingForUnexpectedTermination(appInstId, this);
}

StdReturnType AppInstanceController::StopAppInst(const AppInstId& appInstId, bool* const alreadyStopped)
{
    uint32_t index = 0U;

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "FGM::AppInstanceController::StopAppInst(app=%d,noOfFuncGroupRequesters=%lu,numberOfRestarts=%lu)",
            static_cast<Integer>(appInstId),
            appInstanceCounters[index].noOfFuncGroupRequesters,
            appInstanceCounters[index].numberOfRestarts));

    log::Log(Severity::DEBUG, log_message.AsStr());

    if (nullptr == alreadyStopped)
    {
        exm::log::MessageString logMessageAlreadyStoppedIsNullptr;
        static_cast<void>(logMessageAlreadyStoppedIsNullptr.TryPrintIntoAsFarAsPossible(
                "FGM::AppInstanceController::StopAppInst(app=%d) - alreadyStopped is nullptr.", static_cast<Integer>(appInstId)));

        log::Log(Severity::ERROR, logMessageAlreadyStoppedIsNullptr.AsStr());
        errorReporter.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return StdReturnType::FATAL_ERROR;
    }
    if (AppInstId::INVALID == appInstId)
    {
        exm::log::MessageString logMessageAppInstIdIsInvalid;
        static_cast<void>(logMessageAppInstIdIsInvalid.TryPrintIntoAsFarAsPossible(
                "FGM::AppInstanceController::StopAppInst(app=%d) - appInstId is INVALID.", static_cast<Integer>(appInstId)));

        log::Log(Severity::ERROR, logMessageAppInstIdIsInvalid.AsStr());
        errorReporter.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return StdReturnType::FATAL_ERROR;
    }

    exm::log::MessageString log_message1;
    static_cast<void>(log_message1.TryPrintIntoAsFarAsPossible(
            "FGM::AppInstanceController::StopAppInst(app=%d) - Mutex lock failed.", static_cast<Integer>(appInstId)));

    LOCK_REPORT(counterGuard, errorReporter, StdReturnType::FATAL_ERROR, log_message1.AsStr());

    exm::log::MessageString log_message2;
    static_cast<void>(log_message2.TryPrintIntoAsFarAsPossible(
            "FGM::AppInstanceController::StopAppInst(app=%d) - GetIndexOfAppInstCounter failed.", static_cast<Integer>(appInstId)));

    TRY_MSG(GetOrCreateIndexOfAppInstCounter(appInstId, index), log_message2.AsStr());

    if (0U == appInstanceCounters[index].noOfFuncGroupRequesters)
    {
        // Stopping an app was requested, but no one is associated with starting the app.
        // May happen during error recovery, therefore, do not throw critical error.
        exm::log::MessageString logMessageNoOfFuncGroupRequestersIsAlreadyZero;
        static_cast<void>(logMessageNoOfFuncGroupRequestersIsAlreadyZero.TryPrintIntoAsFarAsPossible(
                "FGM::AppInstanceController::StopAppInst(app=%d) - noOfFuncGroupRequesters is already zero",
                static_cast<Integer>(appInstId)));

        log::Log(Severity::ERROR, logMessageNoOfFuncGroupRequestersIsAlreadyZero.AsStr());
        *alreadyStopped = true;
        return StdReturnType::GENERAL_ERROR;
    }
    if (1u < appInstanceCounters[index].noOfFuncGroupRequesters)
    {
        log::Log(Severity::DEBUG, "FGM::AppInstanceController::StopAppInst - keep running");
        appInstanceCounters[index].noOfFuncGroupRequesters--;
        *alreadyStopped = true;
    }
    else
    {
        appInstanceCounters[index].noOfFuncGroupRequesters = 0U;
        appInstanceCounters[index].appInstIdIsRunning = false;
        *alreadyStopped = false;
        return appInstanceLauncher.StopAppInst(appInstId, this);
    }

    return StdReturnType::OK;
}

void AppInstanceController::AppInstStatusChanged(
        const AppInstId& appInstId, const AppInstStatus& appInstStatus, const apl::IProcess::AppTermState termState)
{
    FuncGroupIds funcGroupIdList;
    FuncGroup* group = nullptr;
    uint32_t index = 0U;

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "FGM::AppInstanceController::AppInstStatusChanged(app=%d, status=%d)",
            static_cast<Integer>(appInstId),
            static_cast<Integer>(appInstStatus)));

    log::Log(Severity::DEBUG, log_message.AsStr());

    if (StdReturnType::OK != staticDataAccessor.GetListOfFuncGroupIdsByAppId(appInstId, funcGroupIdList))
    {
        log::Log(Severity::WARN, "FGM::AppInstanceController::AppInstStatusChanged - no related function group found");
        return;
    }

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as counterGuard.Lock cannot be forced to fail.Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif
    
    if (StdReturnType::OK != counterGuard.Lock())
    {
        log::Log(Severity::ERROR, "FGM::AppInstanceController::AppInstStatusChanged - Mutex lock failed.");
        errorReporter.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return;
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    if (StdReturnType::OK != GetOrCreateIndexOfAppInstCounter(appInstId, index))
    {
        // Indicates a fatal error, an unknown application changed state.
        log::Log(Severity::ERROR, "FGM::AppInstanceController::AppInstStatusChanged - GetIndexOfAppInstCounter failed");
        errorReporter.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);

// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT can not cover true state as counterGuard. Unlock cannot be forced to fail. Uncovered route is reviewed that it matches design>
        #    pragma CTC SKIP
        #endif

        if (StdReturnType::OK != counterGuard.Unlock())
        {
            log::Log(Severity::ERROR, "FGM::AppInstanceController::AppInstStatusChanged - Mutex unlock failed.");
            errorReporter.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        }
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on

        return;
    }

    if (AppInstStatus::RUNNING == appInstStatus)
    {
        appInstanceCounters[index].appInstIdIsRunning = true;
    }
    else
    {
        // intentionally left empty
    }

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as counterGuard. Unlock cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    if (StdReturnType::OK != counterGuard.Unlock())
    {
        log::Log(Severity::ERROR, "FGM::AppInstanceController::AppInstStatusChanged - Mutex unlock failed.");
        errorReporter.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    else
    {
        // ok
    }

    exm::log::MessageString log_message1;
    static_cast<void>(log_message1.TryPrintIntoAsFarAsPossible(
            "FGM::AppInstanceController::AppInstStatusChanged() - Notifying %lu groups", funcGroupIdList.size()));

    log::Log(Severity::DEBUG, log_message1.AsStr());

    for (uint32_t i = 0U; i < funcGroupIdList.size(); i++)
    {
        // Index is by definition inside valid range
        StdReturnType rv = funcGroupContainer.GetFuncGroupInstance(funcGroupIdList[i], group);

// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT can not cover true state as index is inside valid range and GetFuncGroupInstance cannot be forced to fail. Uncovered route is reviewed that it matches design>
        #    pragma CTC SKIP
        #endif
        
        if (rv != StdReturnType::OK)
        {
            // Nominal, as an existing FunctionGroup may not have been started yet.
            exm::log::MessageString log_message2;
            static_cast<void>(log_message2.TryPrintIntoAsFarAsPossible(
                    "FGM::AppInstanceController::AppInstStatusChanged() - Group %d not (yet) in FuncGroupContainer.",
                    static_cast<int32_t>(funcGroupIdList[i])));

            log::Log(Severity::DEBUG, log_message2.AsStr());
        }
        
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on

        else
        {
            // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
            group->AppInstStatusChanged(appInstId, appInstStatus, termState);
        }
    }
}

StdReturnType AppInstanceController::GetOrCreateIndexOfAppInstCounter(const AppInstId& appInstId, uint32_t& index)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    for (uint32_t i = 0U; i < config::noOfSupportedApplicationInstances; i++)
    {
        if (appInstanceCounters[i].appInstId == appInstId)
        {
            index = i;
            rv = StdReturnType::OK;
            break;
        }
    }

    if (StdReturnType::OK != rv)
    {
        rv = CreateAppInstCounter(appInstId, index);
    }

    return rv;
}

StdReturnType AppInstanceController::CreateAppInstCounter(const AppInstId& appInstId, uint32_t& index)
{
    StdReturnType rv = StdReturnType::INSUFFICIENT_RESOURCES;

    if (nextFreeAppInstanceCounter >= config::noOfSupportedApplicationInstances)
    {
        log::Log(
                Severity::WARN,
                "FGM::AppInstanceController::CreateAppInstCounter() - number of available instance counters already reached");
    }
    else
    {
        index = nextFreeAppInstanceCounter;
        appInstanceCounters[nextFreeAppInstanceCounter].appInstId = appInstId;
        appInstanceCounters[nextFreeAppInstanceCounter].noOfFuncGroupRequesters = 0U;

        uint32_t numberOfRestarts = 0U;
        // improve return value handling.
        static_cast<void>(staticDataAccessor.GetNumberOfRestartAttempts(appInstId, numberOfRestarts));
        appInstanceCounters[nextFreeAppInstanceCounter].numberOfRestarts = numberOfRestarts;

        nextFreeAppInstanceCounter++;
        rv = StdReturnType::OK;
    }

    return rv;
}

} /* namespace fgm */
} /* namespace exm */
