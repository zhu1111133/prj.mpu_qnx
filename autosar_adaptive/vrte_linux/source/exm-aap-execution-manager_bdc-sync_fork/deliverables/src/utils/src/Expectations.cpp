//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Expectations.cpp
/// @brief     Declaration/Definition of Expectations
/// @author    baetz
//=============================================================================

#include "utils/Expectations.hpp"
#include "log/Debug.hpp"
#include "utils/Types.hpp"

namespace exm
{
namespace utils
{

/// @brief Default constructor
Expectations::Expectations()
    : Mutex(), ICondition(), cond(), nrOfExpectations(0), wasCreated(false)
{
    pthread_condattr_t condattr;

    if (0 != pthread_condattr_init(&condattr))
    {
        log::Log(Severity::ERROR, "Expectations() - error while initializing the cond var");
        return;
    }

    if (0 != set_condattr(condattr))
    {
        log::Log(Severity::ERROR, "Expectations() - error while initializing the cond var");
    }
    else
    {
        wasCreated = true;
    }

    (void)pthread_condattr_destroy(&condattr);
    (void)condattr;
}

int32_t Expectations::set_condattr(pthread_condattr_t& condattr)
{
    if (0 != pthread_condattr_setclock(&condattr, CLOCK_MONOTONIC))
    {
        log::Log(Severity::ERROR, "Expectations() - error while initializing the cond var");
        return -1;
    }

    if (0 != pthread_condattr_setpshared(&condattr, PTHREAD_PROCESS_PRIVATE))
    {
        log::Log(Severity::ERROR, "Expectations() - error while initializing the cond var");
        return -1;
    }

    if (0 != pthread_cond_init(&cond, &condattr))
    {
        log::Log(Severity::ERROR, "Expectations() - error while initializing the cond var");
        return -1;
    }

    (void)cond;
    return 0;
}

/// @brief Destructor
Expectations::~Expectations()
{
    if (wasCreated)
    {
        if (0 != pthread_cond_destroy(&cond))
        {
            // error
            // do nothing
        }
    }
    (void)cond;
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

/// @brief Call to set expectations.
/// @param amount Number of expected calls.
/// @return OK if success
StdReturnType Expectations::IncrementExpectationsBy(const int16_t amount)
{
    StdReturnType ret = StdReturnType::OK;

    if (!wasCreated)
    {
        ret = StdReturnType::FATAL_ERROR;
    }
    else if (StdReturnType::OK != this->Lock())
    {
        ret = StdReturnType::FATAL_ERROR;
    }
    else
    {
        nrOfExpectations += amount;

        if (StdReturnType::OK != this->Unlock())
        {
            ret = StdReturnType::FATAL_ERROR;
        }
    }

    return ret;
}

/// @brief Signal a single fulfilled expectation.
/// @return OK if success
StdReturnType Expectations::SignalOneCall()
{
    StdReturnType ret = StdReturnType::OK;

    if (!wasCreated)
    {
        ret = StdReturnType::FATAL_ERROR;
    }
    else if (StdReturnType::OK != this->Lock())
    {
        ret = StdReturnType::FATAL_ERROR;
    }
    else
    {
        nrOfExpectations--;

        if (pthread_cond_signal(&cond) != 0)
        {
            ret = StdReturnType::FATAL_ERROR;
        }

        if (StdReturnType::OK != this->Unlock())
        {
            ret = StdReturnType::FATAL_ERROR;
        }
    }

    return ret;
}

/// @brief Broadcast a single fulfilled expectation.
/// @return OK if success
StdReturnType Expectations::BroadcastOneCall()
{
    if (!wasCreated)
    {
        return StdReturnType::FATAL_ERROR;
    }

    if (StdReturnType::OK != this->Lock())
    {
        return StdReturnType::FATAL_ERROR;
    }

    {
        nrOfExpectations--;

        StdReturnType ret = StdReturnType::OK;

        if (pthread_cond_broadcast(&cond) != 0)
        {
            ret = StdReturnType::FATAL_ERROR;
        }

        if (StdReturnType::OK != this->Unlock())
        {
            ret = StdReturnType::FATAL_ERROR;
        }

        return ret;
    }
}

/// @brief Starts synchronizing for expectations.
/// The calling thread blocks until as many #SignalOneCall or #BroadcastOneCall calls were
/// made as expectations were set with #IncrementExpectationsBy.
/// @param ms_relative_timeout Timeout value for waiting for the expectation.
/// @param condition Condition to wait on. This is an optional parameter. If set to nullptr, then
/// the default condition (counter==0) will be used.
/// @return OK if success, TIMEOUT if the timeout value overruns. Any other value is a fatal error.
StdReturnType
Expectations::StartWaiting(const uint32_t ms_relative_timeout, ICondition* const condition)
{
    if (!wasCreated)
    {
        return StdReturnType::FATAL_ERROR;
    }

    if (StdReturnType::OK != this->Lock())
    {
        return StdReturnType::FATAL_ERROR;
    }

    StdReturnType ret = StdReturnType::OK; // PRQA S 2981 # Removing this initialisation is not an
                                           // option, would cause high level MISRA Warning (4101)

    {
        Time AbsTimeout;

        if (StdReturnType::OK != AbsTimeout.Now())
        {
            log::Log(Severity::ERROR, "StartWaiting() - AbsTimeout.Now() failed");
            ret = StdReturnType::FATAL_ERROR;
        }
        else
        {
            ret = AbsTimeout.Accumulate(static_cast<uint64_t>(ms_relative_timeout));

            if (StdReturnType::OK == ret)
            {
                ret = StartWaitingInternal(AbsTimeout, condition);
            }
            (void)AbsTimeout;
        }

        if (StdReturnType::OK != this->Unlock())
        {
            ret = StdReturnType::FATAL_ERROR;
        }
    }

    return ret;
}

StdReturnType Expectations::StartWaiting(const Time& AbsTimeout, ICondition* const condition)
{
    if (!wasCreated)
    {
        return StdReturnType::FATAL_ERROR;
    }

    StdReturnType ret = StdReturnType::OK; // PRQA S 2981 # Removing this initialisation is not an
                                           // option, would cause high level MISRA Warning (4101)

    if (StdReturnType::OK != this->Lock())
    {
        return StdReturnType::FATAL_ERROR;
    }
    else
    {
        ret = StartWaitingInternal(AbsTimeout, condition);

        if (StdReturnType::OK != this->Unlock())
        {
            return StdReturnType::FATAL_ERROR;
        }
    }

    return ret;
}

StdReturnType Expectations::StartWaitingInternal(const Time& AbsTimeout, ICondition* condition)
{
    if (nullptr == condition)
    {
        condition = this;
    }

    timespec timeout_spec;

    AbsTimeout.getTimespec(timeout_spec);

    StdReturnType ret = StdReturnType::OK;

    while (!condition->Fullfilled(nrOfExpectations))
    {
        const Integer rc = pthread_cond_timedwait(&cond, &pmutex, &timeout_spec);
        if (0 == rc)
        {
            // nothing to do
        }
        else if (ETIMEDOUT == rc)
        {
            ret = StdReturnType::TIMEOUT;
            break;
        }
        else
        {
            log::Log(Severity::ERROR, "StartWaiting() - pthread_cond_timedwait() failed: %s", strerror(rc));
            ret = StdReturnType::FATAL_ERROR;
            break;
        }
    }
    (void)cond;
    (void)pmutex;
    return ret;
}

/// @brief Helper to check condition.
/// @return true if the expactation is fulfilled
bool Expectations::Fullfilled(const int32_t count) { return (0 == count); }
}
}
