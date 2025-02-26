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
/// @file      ExecutionManagerBase.cpp
/// @brief     Declaration/Definition of ExecutionManagerBase
/// @author    Bastian Baetz
//====================================================================================

#include "em_base/ExecutionManagerBase.hpp"
#include "ara/core/string.h"
#include "ara/core/array.h"
#include "utils/Time.hpp"
#include "log/ILog.hpp"
#include <csignal>
#include <cerrno>
#include <cstring>
#include <atomic>

// Signal reception flag initial value
volatile sig_atomic_t gTerminateFlg(static_cast<sig_atomic_t>(false));

// Catch termination signal type
volatile sig_atomic_t gSigtype(0);

namespace exm
{

namespace em
{

const char* ExecutionManagerBase::helpMessage =
        "\n\n VRTE Execution Manager \n"
        "Usage: \n"
        "   -h          Print this help message. \n";

ExecutionManagerBase::ExecutionManagerBase(utils::ITimeoutServer& timeoutServer)
        : IThread(),
          toutserver(timeoutServer)

          ,
          fdsObject(),
          // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
          mfeObject(fdsObject.getServerGuard()),
          repObject(mfeObject, fdsObject.getServerGuard()),
          prdObject(repObject, fdsObject, fdsObject, mfeObject, mfeObject),
          aplObject(mfeObject, prdObject, repObject, repObject, toutserver, sesrepObject),
          apwObject(aplObject, repObject),
          signalThread(),
          sesrepObject(),
          cancelFlag(false),
          emProcessConfig()

{
    static_cast<void>(fdsObject);
    static_cast<void>(fdsObject);
    static_cast<void>(repObject);
    static_cast<void>(prdObject);
}

// clang-format off
// This heap allocation occurs in the startup phase of exm-daemon therefore is accepted because it happens before MachineFG startup.
// clang-format on
StdReturnType ExecutionManagerBase::start(ldr::ILoaderControl& ldrctrl)
{
    utils::Pipe ApwInternalPipe;

    StdReturnType retGetConfig = mfeObject.GetEmProcessConfig(emProcessConfig);
    if ((retGetConfig != StdReturnType::OK) && (retGetConfig != StdReturnType::NOT_APPLICABLE))
    {
        log::Log(Severity::ERROR, "Failed to get execution management daemon configuration");
        return StdReturnType::GENERAL_ERROR;
    }

    if (mfeObject.InitMachineFG() == StdReturnType::GENERAL_ERROR)
    {
        log::Log(Severity::ERROR, "failed to initialize MachineFGData");
        return StdReturnType::FATAL_ERROR;
    }
    // It is crucial, that the default exm scheduling is already set before the process installation!
    if (em_scheduling(ldrctrl) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "Scheduling parameters for exmd not correct");
        return StdReturnType::GENERAL_ERROR;
    }
    if (SetTerminateBehavior() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "terminate behavior set failed");
        return StdReturnType::FATAL_ERROR;
    }
    if (toutserver.Start(emProcessConfig.maxPollingTime, &sesrepObject) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "timeout server start failed");
        return StdReturnType::FATAL_ERROR;
    }
    if (ldrctrl.start(mfeObject) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "failed to initialize mfe");
        return StdReturnType::FATAL_ERROR;
    }
    if (prdObject.start(&aplObject, ldrctrl.getISecurityPolicy()) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "prd start failed");
        return StdReturnType::FATAL_ERROR;
    }
    if (fdsObject.GetNewPipe(ApwInternalPipe) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "creating pipe failed");
        return StdReturnType::FATAL_ERROR;
    }
    if (apwObject.Start(ApwInternalPipe) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "apw start failed");
        return StdReturnType::FATAL_ERROR;
    }
    if (StartEMUserMode() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "EM user specialization start failed because the timeout value is 0.");
        return StdReturnType::FATAL_ERROR;
    }
    log::Log(Severity::CT_DEBUG, "ExecutionManagerBase::start successfully executed");
    return StdReturnType::OK;
}

void ExecutionManagerBase::routine()
{
    log::Log(Severity::INFO, "Signal monitoring start");

    // wait value
    const utils::Time t(SIGNALPOLLING_TIME);

    while (!cancelFlag)
    {
        if (static_cast<bool>(gTerminateFlg))
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Catch termination signal: %s (%d)", strsignal(gSigtype), gSigtype));

            log::Log(Severity::INFO, log_message.AsStr());

            // Check that there are running child processes
            bool status = aplObject.isRunChildProc();

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION < The branches are already covered by 090060_ExM_signal_handling_QT>
#pragma CTC SKIP
#endif

            if (!status)
            {
                log::Log(Severity::INFO, "Child processes not running - Cancel start");
                // Execute cancellation of each class
                cancel();
                break;
            }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION < The branch is already covered by 090060_ExM_signal_handling_QT>
#pragma CTC SKIP
#endif

            else
            {
                log::Log(Severity::INFO, "Child process is running, ignore signal");
                gTerminateFlg = static_cast<sig_atomic_t>(false);
            }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ENDSKIP
#endif
            // clang-format on
        }

// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT can not cover true state as RelativeSleep is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
        #    pragma CTC SKIP
        #endif

        if (StdReturnType::OK != t.RelativeSleep())
        {
            log::Log(Severity::ERROR, "signalhand_routine() - error while sleeping");
        }

        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on
    }

    log::Log(Severity::INFO, "Signal monitoring finished");
}

void ExecutionManagerBase::cancel()
{
    // TODO: ldrctrl cancel and join not called. No issue, as no thread is spawned.
    if (CancelEMUserMode() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "specialEM cancel failed");
    }
    if (apwObject.Cancel() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "apw cancel failed");
    }

    if (prdObject.cancel() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "prd cancel tracking failed");
    }

    if (toutserver.cancel() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "toutserver cancel failed");
    }
    log::Log(Severity::CT_DEBUG, "ExecutionManagerBase::cancel successfully executed");
    cancelFlag = true;
}

void ExecutionManagerBase::join()
{
    if (JoinEMUserMode() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "specialEM join failed");
    }

    if (apwObject.Join() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "apw join failed");
    }

    if (prdObject.join() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "prd join tracking failed");
    }

    if (toutserver.Join() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "toutserver join failed");
    }

    if (signalThread.join() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "signalThread join failed");
    }
    log::Log(Severity::CT_DEBUG, "ExecutionManagerBase::join successfully executed");
}

void ExecutionManagerBase::preCleanup()
{
    mfeObject.preCleanup();
}

StdReturnType ExecutionManagerBase::ParseArguments(const Integer argc, char* const argv[])
{
    OptString opt_string;

    const char* const opt_str = "h";

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as TrySetStr is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    TRY(opt_string.TrySetStr(opt_str));
    
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    // Extend options depending on subclass
    TRY(ExtendOptString(opt_string));

    StdReturnType retVal = StdReturnType::OK; // PRQA S 2981 #Removing this initialization will result in level 8 warning ID 4101
    bool stop_loop = false;

    // Read in the input arguments for emxd
    while (!stop_loop)
    {
        Integer const selection = getopt(argc, argv, opt_string.AsStr());

        switch (selection)
        {
            // -h: Help message
            case static_cast<Integer>('h'):
            {
                retVal = StdReturnType::INVALID_ARGUMENTS;
                break;
            }
            // Let subclass check if -1 is ok or not.
            case -1:
            // Let subclass check if it knows the argument.
            default:
            {
                retVal = ParseMoreArguments(selection);
                break;
            }
        }

        if ((selection == -1) || (StdReturnType::OK != retVal))
        {
            stop_loop = true;
        }
    }

    if (retVal != StdReturnType::OK)
    {
        // For some reason, parsing did not work, or help message was requested
        const char* const extension = GetSubclassHelpMessage();
        if (extension != nullptr)
        {
            // Display the help message
            (void)printf("%s\n%s", helpMessage, extension); // PRQA S 5127 # yes, but needed here, as we want to print help for the user
        }
        else
        {
            (void)printf("%s", helpMessage); // PRQA S 5127 # yes, but needed here, as we want to print help for the user
        }
    }
    log::Log(Severity::CT_DEBUG, "ExecutionManagerBase::ParseArguments executed");
    return retVal;
}

StdReturnType ExecutionManagerBase::em_scheduling(ldr::ILoaderControl& ldrctrl)
{
    /* RULECHECKER_comment(1, 1, check_union_object, "Union type defined in external library is used.", true) */
    sched_param sch_param;
    sch_param.sched_priority = 0;
    Integer sch_policy = 0;
    // Get the scheduling priority and policy from the ExMConfig
    StdReturnType retVal = ldrctrl.get_em_sched(sch_policy, sch_param);

    if (retVal == StdReturnType::OK)
    {
        // Check that the given parameters for EM are correct
        if (((sch_policy == SCHED_FIFO) || (sch_policy == SCHED_RR) || (sch_policy == SCHED_OTHER))
            && ((sch_param.sched_priority >= utils::SchedulingParameters::GetPriorityMin(sch_policy))
                && (sch_param.sched_priority <= utils::SchedulingParameters::GetPriorityMax(sch_policy))))
        {
            // Set the scheduling priority and policy
            if (0 != sched_setscheduler(0, sch_policy, &sch_param))
            {
                // An error occurred
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "ERROR: SetScheduler failed with policy %d not supported and priority %d and Poxix Errno %d",
                        sch_policy,
                        sch_param.sched_priority,
                        errno));

                log::Log(Severity::ERROR, log_message.AsStr());
                retVal = StdReturnType::FATAL_ERROR;
            }
        }
        else
        {
            // The given parameters were not in a correct format
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "ERROR: Invalid scheduling parameters (policy %d and priority  %d)", sch_policy, sch_param.sched_priority));

            log::Log(Severity::ERROR, log_message.AsStr());
            retVal = StdReturnType::FATAL_ERROR;
        }
    }
    else if (retVal == StdReturnType::NOT_APPLICABLE)
    {
        DEBUG_INFO("Scheduling of EM not to be changed");
        // if the return type is NOT_APPLICABLE, we do nothing
        retVal = StdReturnType::OK;
    }
    else
    {
        // An error has occurred
        log::Log(Severity::ERROR, "ERROR: Getting the schedule parameters from ExMConfig failed");
        retVal = StdReturnType::FATAL_ERROR;
    }

    return retVal;
}

StdReturnType ExecutionManagerBase::SetTerminateBehavior()
{
    // Registering signals
    if (RegisterSignalHandlers() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "RegisterSignalHandlers failed");
        return StdReturnType::GENERAL_ERROR;
    }

    // Creating a thread for signal monitoring.
    char const* const name = "EM_ExecutionManagerBase";
    if (signalThread.create(*this, name) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "EM_ExecutionManagerBase create failed");
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ExecutionManagerBase::RegisterSignalHandlers()
{
    /* RULECHECKER_comment(1, 1, check_union_object, "Union type defined in external library is used.", true) */
    struct sigaction action;

    sigemptyset(&action.sa_mask);
    action.sa_handler = SignalHandler;
    action.sa_flags = 0;

    ara::core::Array<int, SIGNAL_REG_MAX> signalTable = {
            // SIGABRT, is intentionally left out of this list (see #71490)
            SIGALRM,
            // SIGBUS, is intentionally left out of this list (see #71490)
            // SIGFPE, is intentionally left out of this list (see #71490)
            SIGHUP,
            // SIGILL, is intentionally left out of this list (see #71490)
            SIGINT,
            SIGIO,
            // SIGPOLL, is commented out because of the same value as SIGIO
            // SIGPIPE, is intentionally left out of this list (see #71490)
            SIGPROF,
            // SIGPWR, is intentionally left out of this list (see #71490)
            SIGQUIT,
            // SIGSEGV is intentionally left out of this list (see #57823)
            // SIGSYS, is intentionally left out of this list (see #71490)
            SIGTERM,
            // SIGTRAP, is intentionally left out of this list (see #71490)
            SIGUSR1,
            SIGUSR2,
            SIGVTALRM,
    // SIGXCPU, is intentionally left out of this list (see #71490)
    // SIGXFSZ, is intentionally left out of this list (see #71490)
#ifdef __QNX__
    // SIGDEADLK, is intentionally left out of this list (see #71490)
    // SIGEMT, is intentionally left out of this list (see #71490)
#endif
    };

    for (const auto& entry : signalTable)
    {
        if (0 != sigaction(entry, &action, NULL))
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("sigaction failed signal type: %d)", entry));

            log::Log(Severity::ERROR, log_message.AsStr());

            return StdReturnType::GENERAL_ERROR;
        }
    }

    log::Log(Severity::INFO, "All signal types registration completed");
    return StdReturnType::OK;
}

void ExecutionManagerBase::SignalHandler(int signal)
{
    gSigtype = signal;

    // terminateflg update (false -> true)
    gTerminateFlg = static_cast<sig_atomic_t>(true);
}

} // namespace em
} // namespace exm
