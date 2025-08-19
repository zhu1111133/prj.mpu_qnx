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

/// @file        StateReporter.cpp
/// @brief       Implemnetation of the StateReporter class
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Arnaud Riess

#include "prd_base/StateReporter.hpp"
#include "exclt/ExecutionClientImpl.hpp"
#include "utils/DaemonMemoryPool.hpp"
#include "log/Debug.hpp"
#include "utils/EnVariables.hpp"
#include "utils/MutexGuard.hpp"
#include "utils/Try.hpp"
#include "utils/Types.hpp"
#include "log/ILog.hpp"

#include <fcntl.h>
#include <unistd.h>

#include "ara/core/string.h"
#include "utils/c/errno.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/string.hpp" //wrapper to prevent direct inclusion of libc headers

namespace exm
{
namespace prd
{
StateReporter::StateReporter(rep::ICriticalError& repRef, fds::IFileDescriptor& fdGetter_)
        : IThread(),
          m_processes{exm::utils::DaemonMemoryPool::get().get_memory_resource()},
          sockets(),
          guard(),
          // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
          stateNotif(repRef),
          iprocess(nullptr),
          criticalError(repRef),
          fdGetter(fdGetter_),
          thread(),
          isStarted(false),
          cancelStateReporter(false),
          nOfProcesses(0)
{
}

StateReporter::~StateReporter()
{
    for (uint32_t i = static_cast<uint32_t>(1); i < nOfProcesses; i++)
    {
        static_cast<void>(sockets[i].close());
    }

    cancelStateReporter.store(true);
}
// clang-format off
// This heap allocation occurs in the startup phase of exm-daemon therefore is accepted because it happens before MachineFG startup.
// clang-format on
StdReturnType StateReporter::Start(apl::IProcess* iproc)
{

    if (isStarted)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (nullptr == iproc)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    if (stateNotif.Start(*iproc) != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    const char* const name = "EM_StateReporter";

    if (thread.create(*this, name) != StdReturnType::OK)
    {
// The other thread already started, make sure we end it properly, so
// that there is no inconsistency with one thread being started and the
// other isn't.

// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT can not cover false state as Cancel cannot be forced to fail. Uncovered route is reviewed that it matches design>
        #    pragma CTC SKIP
        #endif

        if (stateNotif.Cancel()
            == StdReturnType::OK) // Not covered: We can't easily cover this. The only way the thread fails to get cancelled here is if the
                                  // thread failed while we tried to start the second thread, which is too non-deterministic to cover.
        {
            (void)stateNotif.Join(); // The function return value is of no relevance: The software is already in an error path, so that,
                                     // independent of the function return value, an error will be returned anyway.
        }

        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on

        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        isStarted = true;
        iprocess = iproc;
    }

    return StdReturnType::OK;
}

StdReturnType StateReporter::Join()
{
    if (!isStarted)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else if (thread.join() != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        // Do nothing
    }

    if (stateNotif.Join() != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    isStarted = false;

    // If the thread ever cancelled itself, cancelling it manually through the
    // StateReporter's public method will "store" the cancellation state until
    // the next time the thread gets spawned, which will immediately cancel it.
    // So to prevent this, we make sure there is no outstanding cancellation.
    cancelStateReporter.store(false);

    return StdReturnType::OK;
}

StdReturnType StateReporter::Cancel()
{
    if (!isStarted)
    {
        log::Log(Severity::WARN, "Not possible to cancel, StateReporter is not started");
        return StdReturnType::GENERAL_ERROR;
    }

    const StdReturnType ret = stateNotif.Cancel();

    cancelStateReporter.store(true);

    return ret;
}

void StateReporter::routine()
{
    while (!cancelStateReporter.load())
    {
        HandleRepPipes();
    }

    cancelStateReporter.store(false);
}

void StateReporter::HandleRepPipes()
{
    if (HandleReportingPipes() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "Handle(): error in HandleReportingPipes()");

        criticalError.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
    }
    else
    {
        // Do nothing
    }
}
/* RULECHECKER_comment(1, 1, check_max_control_nesting_depth, "We need to verify the not applicable case", true); */
StdReturnType StateReporter::HandleReportingPipes()
{
    utils::PmrMap<AppInstId, pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE>*>::iterator process;
    PipcMessage* message{};

    if (guard.Lock() != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (guard.Unlock() != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    for (process = m_processes.begin(); process != m_processes.end(); process++)
    {
        if (process->second->tryPeek(message) == pipc_sa::ReturnCode::kOk)
        {
            auto res = ReportStateChangesIfPossible(process->first);
            if (res == StdReturnType::OK)
            {
                auto ret = ReportClientFeedback(process->first, StdReturnType::OK);
                if (ret != StdReturnType::OK)
                {
                    return ret;
                }
            }
            else
            {
                log::Log(Severity::INFO, "HandleReportingPipes(): reporting to the client INVALID_STATE");
                auto ret = ReportClientFeedback(process->first, StdReturnType::INVALID_STATE);
                if (ret != StdReturnType::OK)
                {
                    return ret;
                }
                return StdReturnType::GENERAL_ERROR;
            }
        }
    }
    // 10ms sleep
    struct timespec t_spec;
    t_spec.tv_sec = 0;
    t_spec.tv_nsec = 10000000;
    static_cast<void>(clock_nanosleep(CLOCK_MONOTONIC, 0, &t_spec, nullptr));

    return StdReturnType::OK;
}

StdReturnType StateReporter::ReportClientFeedback(const AppInstId appId, StdReturnType response)
{
    PipcMessage pipcMessage{};
    pipcMessage.transactionId = static_cast<int8_t>(response);

    if (m_processes[appId]->trySend(pipcMessage) != pipc_sa::ReturnCode::kOk)
    {
        auto log =
                "StateReporter::ReportClientFeedback - Failed to send message to process " + ara::core::to_string(static_cast<int>(appId));
        log::Log(Severity::ERROR, log.c_str());
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType StateReporter::ReportStateChangesIfPossible(const AppInstId appId)
{
    if (AppInstId::INVALID == appId)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (appId < AppInstId::FIRST_VALID_ID)
    {
        // If no state change is possible, don't do anything
        return StdReturnType::OK;
    }
    else
    {
        // Report the state change
        return ReportStateChange(appId);
    }
}

StdReturnType StateReporter::ReadNextMessage(PipcMessage& message, const AppInstId appId)
{
    auto res = m_processes[appId]->tryReceive(message);
    if (res == pipc_sa::ReturnCode::kOk)
    {
        return StdReturnType::OK;
    }

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover else condition as tryReceive is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    else if (res == pipc_sa::ReturnCode::kQueueEmpty)
    {
        return StdReturnType::NOT_APPLICABLE;
    }

    else
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "StateReporter::ReadNextMessage - Failure to read execution state message for appId: ", pipc_sa::ToString(res)));

        log::Log(Severity::ERROR, log_message.AsStr());
        return StdReturnType::GENERAL_ERROR;
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on
}

StdReturnType StateReporter::ReportStateChange(const AppInstId appId)
{
    PipcMessage message;
    auto res = ReadNextMessage(message, appId);
    if (res == StdReturnType::OK)
    {
        StateNotification::Type type = StateNotification::Type::UNEXPECTED;

        switch (message.transactionId2)
        {
            case static_cast<int8_t>(exm::exclt::ExecutionState::kRunning):
            {
                type = StateNotification::Type::RUNNING; // SWS_EM_01004
                break;
            }
            case static_cast<int8_t>(exm::exclt::ExecutionState::kTerminating): // SWS_EM_01005, SWS_EM_01405
            {
                type = StateNotification::Type::TERMINATING;
                break;
            }
            default:
            {
                log::Log(Severity::WARN, "ReportStateChange(): wrong data reported");
                break;
            }
        }

        if (StdReturnType::OK != stateNotif.Send(appId, type))
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "ReportStateChange(): error while sending RUNNING notification; errno='%s'", strerror(errno)));

            log::Log(Severity::ERROR, log_message.AsStr());
            return StdReturnType::GENERAL_ERROR;
        }
        return StdReturnType::OK;
    }

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover else condition as ReadNextMessage cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    else if (res == StdReturnType::NOT_APPLICABLE)
    {
        return StdReturnType::NOT_APPLICABLE;
    }

    else
    {
        log::Log(Severity::ERROR, "ReportStateChange(): Error while reading the message from the socket");
        return StdReturnType::GENERAL_ERROR;
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on
}

StdReturnType StateReporter::PrepareProcess(const AppInstId appId)
{
    if (!isStarted)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    if (guard.Lock() != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    auto ret = InsertProcess(appId);

    if (guard.Unlock() != StdReturnType::OK || StdReturnType::OK != ret)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType StateReporter::DirectReportState(const AppInstId appId, StateNotification::Type type)
{
    return stateNotif.Send(appId, type);
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType StateReporter::DirectReportState(
        const AppInstId appId, StateNotification::Type type, apl::IProcess::AppTermState termState, siginfo_t& info)
{
    return stateNotif.Send(appId, type, termState, info);
}

bool StateReporter::HasProcess(const AppInstId appId)
{
    if (m_processes.find(appId) != m_processes.end())
    {
        return true;
    }
    else
    {
        return false;
    }
}

StdReturnType StateReporter::InsertProcess(const AppInstId appId)
{
    if (m_processes.size() >= MAX_PROCESSES)
    {
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }

    if (!HasProcess(appId))
    {
        if (fdGetter.SetProcessEnv(appId, utils::EXE_CLIENT_ENV_VAR) != StdReturnType::OK)
        {
            exm::log::MessageString log_message;
            static_cast<void>(
                    log_message.TryPrintIntoAsFarAsPossible("PrepareProcess(): setting env var failed; errno=''%s'", strerror(errno)));

            log::Log(Severity::ERROR, log_message.AsStr());
            return StdReturnType::GENERAL_ERROR;
        }

        exm::utils::PmrString server{"EXM_ExecClient", exm::utils::DaemonMemoryPool::get().get_memory_resource()};

        ara::core::pmr::polymorphic_allocator<char> alloc(exm::utils::DaemonMemoryPool::get().get_memory_resource());
        exm::utils::PmrString buf{ara::core::to_string(static_cast<int>(appId), alloc)};

        server += buf;

// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT can not cover true state as create is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
        #    pragma CTC SKIP
        #endif
        
        /* RULECHECKER_comment(1, 1, check_octal_constant, "The API takes as a parameter an octal constant", true); */
        if (sockets[nOfProcesses].create(server.c_str(), 0660U) != pipc_sa::ReturnCode::kOk)
        {
            log::Log(Severity::ERROR, "StateReporter::InsertProcess() - Failed to create responseForExecClient socket");
            return StdReturnType::GENERAL_ERROR;
        }
        
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on

        std::pair<AppInstId, pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE>*> pair =
                std::make_pair(appId, &sockets[nOfProcesses]);
        nOfProcesses += static_cast<uint32_t>(1);
        static_cast<void>(m_processes.insert(pair));
    }

    return StdReturnType::OK;
}
} // namespace prd
} // namespace exm
