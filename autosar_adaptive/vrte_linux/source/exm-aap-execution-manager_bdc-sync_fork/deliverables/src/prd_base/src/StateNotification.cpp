//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        StateNotification.hpp
/// @brief       Implementation of the StateNotification class
/// @copyright   Robert Bosch GmbH 2018
/// @author      Arnaud Riess

#include "prd_base/StateNotification.hpp"

namespace exm
{
namespace prd
{
StateNotification::StateNotification(rep::ICriticalError& repRef)
    : ICondition()
    , utils::IThread()
    , criticalError(repRef)
    , iprocess(nullptr)
    , thread()
    , expectation()
    , ring(expectation) // PRQA S 2966 # The argument and all the members of the RingBuffer seem to
                        // be properly initialized.
    , isStarted(false)
    , cancelFlag(false)
{
    // left empty
}

StateNotification::~StateNotification()
{
    // left empty
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

StdReturnType StateNotification::Start(apl::IProcess& iproc)
{
    if (isStarted)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    const char* const name = "EM_StateNotification";

    if (thread.create(*this, name) != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        isStarted = true;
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

    cancelFlag = true;

    return StdReturnType::OK;
}

StdReturnType StateNotification::Send(AppInstId appid_, Type type_)
{
    siginfo_t info;

    // Push current diagnostic state
    #pragma GCC diagnostic push
    // Disable the maybe-uninitialized warning
    #pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

    return Send(appid_, type_, apl::IProcess::AppTermState::TERM_FAILURE, info);

    // Pop diagnostic state (restore previous settings)
    #pragma GCC diagnostic pop
}

StdReturnType StateNotification::Send(
    AppInstId appid_, Type type_, apl::IProcess::AppTermState termState_, const siginfo_t& info_)
{
    StdReturnType ret = StdReturnType::OK;
    Message message(appid_, type_, termState_, info_);

    if (StdReturnType::OK != ring.write(message, RING_WRITE_TIMEOUT, ring.RING_MS_RETRY_DEFAULT))
    {
        ret = StdReturnType::INSUFFICIENT_RESOURCES;
    }

    return ret;
}

bool StateNotification::Fullfilled(int32_t const count) { return (count < 0); }

void StateNotification::routine()
{
    while (!cancelFlag)
    {
        StdReturnType const ret = expectation.StartWaiting(POLL_TIMEOUT, this);

        if (StdReturnType::OK == ret)
        {
            if (StdReturnType::OK != ReceiveAndNotify())
            {
                log::Log(Severity::ERROR, "Handle() - Receive() failed");
                criticalError.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
                cancelFlag = true;
            }
        }
        else if (StdReturnType::TIMEOUT == ret)
        {
            // do nothing
        }
        else
        {
            log::Log(Severity::ERROR, "Handle() - expectation.StartWaiting() failed");
            criticalError.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
            cancelFlag = true;
        }
    }

    cancelFlag = false;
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
}
}
