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
/// @file      Expectations.cpp
/// @brief     Declaration/Definition of Expectations
/// @author    baetz
//====================================================================================

#include "utils/Expectations.hpp"
#include "log/Debug.hpp"
#include "utils/Types.hpp"
#include "ara/core/string.h"
#include "UnrecoverableStateAccessor.hpp"
#include "log/ILog.hpp"
namespace exm
{
namespace utils
{

/// @brief Default constructor
Expectations::Expectations() : Mutex(), ICondition(), cond(), nrOfExpectations(0), wasCreated(false)
{
    /* RULECHECKER_comment(1, 1, check_union_object, "Union type defined in external library is used.", true) */
    pthread_condattr_t condattr;

    if (0 != pthread_condattr_init(&condattr))
    {
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
        exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
        unrecoverableStateAccessor.Open();
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
        log::Log(Severity::ERROR, "Expectations() - error while initializing the cond var");
        return;
    }
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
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
        exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
        unrecoverableStateAccessor.Open();
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
        log::Log(Severity::ERROR, "Expectations() - error while initializing the cond var");
        return -1;
    }

    if (0 != pthread_condattr_setpshared(&condattr, PTHREAD_PROCESS_PRIVATE))
    {
        exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
        unrecoverableStateAccessor.Open();
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
        log::Log(Severity::ERROR, "Expectations() - error while initializing the cond var");
        return -1;
    }

    if (0 != pthread_cond_init(&cond, &condattr))
    {
        exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
        unrecoverableStateAccessor.Open();
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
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
            // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
            exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
            unrecoverableStateAccessor.Open();
            unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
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
        // check that it is positive and does not overflow.
        if ((amount < 0 || nrOfExpectations >= std::numeric_limits<int32_t>::max() - amount))
        {
            log::Log(Severity::ERROR, "IncrementExpectationsBy() - An overflow has occurred.");
        }
        else
        {
            nrOfExpectations += amount;
        }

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
            exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
            unrecoverableStateAccessor.Open();
            unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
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
            exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
            unrecoverableStateAccessor.Open();
            unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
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
StdReturnType Expectations::StartWaiting(const uint32_t ms_relative_timeout, ICondition* const condition)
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

// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT can not cover false state as Accumulate cannot be forced to fail. Uncovered route is reviewed to match the method design.>
            #    pragma CTC SKIP
            #endif
            
            if (StdReturnType::OK == ret)
            {
                ret = StartWaitingInternal(AbsTimeout, condition);
            }
            
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on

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

    // coverity[autosar_cpp14_a0_1_1_violation] Removing this initialisation is not an ption, would cause high level MISRA Warning (4101).
    StdReturnType ret{StdReturnType::OK}; // PRQA S 2981 # Removing this initialisation is not an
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
        // coverity[CHECKER_FOR_USE_NON_STEADY_CLOCK] There is no problem because I confirmed that CLOCK_MONOTONIC is set in pthread_condattr_setclock().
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
            exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
            unrecoverableStateAccessor.Open();
            unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
            exm::log::MessageString log_message;
            static_cast<void>(
                    log_message.TryPrintIntoAsFarAsPossible("StartWaiting() - pthread_cond_timedwait() failed: %s", strerror(rc)));

            log::Log(Severity::ERROR, log_message.AsStr());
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
bool Expectations::Fullfilled(const int32_t count)
{
    return (0 == count);
}
} // namespace utils
} // namespace exm
