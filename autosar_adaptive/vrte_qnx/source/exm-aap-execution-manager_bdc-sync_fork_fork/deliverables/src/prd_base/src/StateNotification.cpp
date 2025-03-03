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

/// @file        StateNotification.hpp
/// @brief       Implementation of the StateNotification class
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Arnaud Riess

#include "prd_base/StateNotification.hpp"

namespace exm
{
namespace prd
{
StateNotification::StateNotification(rep::ICriticalError& repRef)
        : ICondition(),
          utils::IThread(),
          criticalError(repRef),
          iprocess(nullptr),
          thread(),
          // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
          expectation(),
          ring(expectation) // PRQA S 2966 # The argument and all the members of the RingBuffer seem to
                            // be properly initialized.
          ,
          isStarted(false),
          cancelFlag(false)
{
    // left empty
}

StdReturnType StateNotification::Start(apl::IProcess& iproc)
{
    if (isStarted)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    iprocess = &iproc; // PRQA S 2516 # Starting the StateNotification with an `iproc` that does
                       // not outlive the started thread is explicitly
                       // disallowed. The caller has to ensure that `Cancel`
                       // and `Join` are called before the destructor runs
                       // on the `iproc`.
                       //
                       // In practice the value passed here is the PRD which
                       // is alive for the whole duration of the main
                       // thread. The main thread however never finishes in
                       // practice as the execution manager is not meant to
                       // be shut down. This means that the `iproc` being
                       // passed in here should always outlive the thread in
                       // practice.

    const char* const name = "EM_StateNotification";

    if (thread.create(*this, name) != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        isStarted = true;
    }

    return StdReturnType::OK;
}

StdReturnType StateNotification::Join()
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
        // Nothing to do
    }

    isStarted = false;

    return StdReturnType::OK;
}

StdReturnType StateNotification::Cancel()
{
    if (!isStarted)
    {
        log::Log(Severity::WARN, "Not possible to cancel, StateNotification is not started");
        return StdReturnType::GENERAL_ERROR;
    }

    cancelFlag.store(true);

    return StdReturnType::OK;
}

StdReturnType StateNotification::Send(AppInstId appid_, Type type_)
{
    uint8_t appState = iprocess->GetApplicationState(appid_);
    if ((appState != 2U) && (type_ == Type::RUNNING))
    {
        // SWS_EM_02243
        log::Log(
                Severity::ERROR, "StateNotification::Send - process cannot be set to RUNNING state from any state other than INITIALIZING");
        return StdReturnType::INVALID_ARGUMENTS;
    }

    /* RULECHECKER_comment(1, 1, check_union_object, "Union type defined in external library is used.", true) */
    siginfo_t info{};
    return Send(appid_, type_, apl::IProcess::AppTermState::TERM_FAILURE, info);
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType StateNotification::Send(AppInstId appid_, Type type_, apl::IProcess::AppTermState termState_, const siginfo_t& info_)
{
    StdReturnType ret = StdReturnType::OK;
    Message message(appid_, type_, termState_, info_);

    if (StdReturnType::OK != ring.write(message, RING_WRITE_TIMEOUT, ring.RING_MS_RETRY_DEFAULT))
    {
        ret = StdReturnType::INSUFFICIENT_RESOURCES;
    }

    return ret;
}

bool StateNotification::Fullfilled(int32_t const count)
{
    return (count < 0);
}

void StateNotification::routine()
{
    while (!cancelFlag.load())
    {
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
        StdReturnType const ret = expectation.StartWaiting(POLL_TIMEOUT, this);

        if (StdReturnType::OK == ret)
        {
// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT can not cover false state as infinite loop occurs if ReceiveAndNotify returns OK.Uncovered route is reviewed that it matches design>
            #    pragma CTC SKIP
            #endif
            if (StdReturnType::OK != ReceiveAndNotify())
            {
                log::Log(Severity::ERROR, "Handle() - Receive() failed");
                criticalError.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
                cancelFlag.store(true);
            }
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on           
        }
        else if (StdReturnType::TIMEOUT == ret)
        {
            // do nothing
        }
        else
        {
            log::Log(Severity::ERROR, "Handle() - expectation.StartWaiting() failed");
            criticalError.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
            cancelFlag.store(true);
        }
    }

    cancelFlag.store(false);
}

StdReturnType StateNotification::ReceiveAndNotify()
{
    StdReturnType ret = StdReturnType::OK;
    Message message;

    StdReturnType const ring_ret = ring.read(&message);

    if (nullptr == iprocess)
    {
        ret = StdReturnType::GENERAL_ERROR;
    }
    else if (StdReturnType::OK == ring_ret)
    {
        switch (message.type)
        {
            case Type::UNEXPECTED:
            {
                break; // todo: PJIF-15228: report unexpected process state changes
            }
            case Type::RUNNING:
            {
                iprocess->running(message.appid);
                break;
            }
            case Type::TERMINATING:
            {
                iprocess->terminating(message.appid);
                break;
            }
            case Type::TERMINATED:
            {
                iprocess->terminated(message.appid, message.termState, &message.info);
                break;
            }
            default:
            {
                ret = StdReturnType::GENERAL_ERROR;
                break;
            }
        }
    }
    else if (StdReturnType::INSUFFICIENT_RESOURCES == ring_ret)
    {
        // do nothing
    }
    else
    {
        ret = ring_ret;
    }

    return ret;
}
} // namespace prd
} // namespace exm
