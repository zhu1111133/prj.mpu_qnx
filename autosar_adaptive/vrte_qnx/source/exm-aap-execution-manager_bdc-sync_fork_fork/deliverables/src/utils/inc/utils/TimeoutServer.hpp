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

/// @file      TimeoutServer.hpp
/// @brief     Timeout Monitoring server
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#ifndef UTILS_TIMEOUTSERVER_HPP_INCLUDED
#define UTILS_TIMEOUTSERVER_HPP_INCLUDED

#include "log/Debug.hpp"
#include "utils/Expectations.hpp"
#include "utils/ITimeoutServer.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/Thread.hpp"
#include "utils/Time.hpp"
#include "utils/Timeout.hpp"

#include <atomic>
#include <cstdint>

namespace exm
{
namespace utils
{

/// @brief Time monitoring Sever
/// The template argument allows efficient deployment if few or many timeout elements are needed.
/* RULECHECKER_comment(2, 1, check_multiple_non_interface_bases, "WI 48449 - The class from which it is inherited is not recognized as an
 * interface class.", false) */
template <uint32_t MAX_TIMEOUTS>
class TimeoutServer : public ITimeoutServer, public ITimeoutServices, public ICondition, public IThread
{
public:
    /// @brief Constructor
    /// @param  PollingTime_ polling time
    explicit TimeoutServer(uint32_t PollingTime_) noexcept
            : ITimeoutServer(),
              ITimeoutServices(),
              ICondition(),
              IThread(),
              timeoutArray(),
              thread(),
              // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
              expectations(),
              next_free_timeout_object(0U),
              PollingTime(PollingTime_),
              isStarted(false),
              cancelFlag(false)
    {
    }

    /// @brief Destructor
    ~TimeoutServer() override
    {
        sesReporter = nullptr;
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    }

    /// @brief copy constructor not needed
    TimeoutServer(const TimeoutServer&) = delete;

    /// @brief copy assignment not needed
    TimeoutServer& operator=(const TimeoutServer&) = delete;

    /// @brief Return a timeout object to monitor one timeout.
    /// @param[out] timeOut A timeout object.
    /// @return OK on success, INSUFFICIENT_RESOURCES if no more elements are available.
    StdReturnType GetNew(ITimeout*& timeOut) override
    {
        StdReturnType ret = StdReturnType::OK;

        if (!isStarted) // Not covered: At least one monomorphisation is covering all branches.
        {
            log::Log(Severity::ERROR, "GetNew() - not started");
            ret = StdReturnType::GENERAL_ERROR;
        }
        else if (StdReturnType::OK != Lock()) // Not covered: At least one monomorphisation is
                                              // covering all branches.
        {
            log::Log(Severity::ERROR, "GetNew() - lock error");
            ret = StdReturnType::FATAL_ERROR;
        }
        else
        {
            if (next_free_timeout_object.load() < MAX_TIMEOUTS)
            {
                ITimeoutController& ctrl = timeoutArray[next_free_timeout_object.load()];
                ctrl.init(*this);

                timeOut = &timeoutArray[next_free_timeout_object.load()];
                next_free_timeout_object.fetch_add(1U);
            }
            else
            {
                log::Log(Severity::ERROR, "GetNew() - insufficient resources");
                ret = StdReturnType::INSUFFICIENT_RESOURCES;
            }

// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT can not cover true state as Unlock cannot be forced to fail. Uncovered route is reviewed that it matches design>
            #    pragma CTC SKIP
            #endif

            if (StdReturnType::OK != Unlock()) // Not covered: This is pretty much impossible to cover in its current
                                               // nature as failing to unlock marks the mutex as broken, but it is
                                               // being used on the TimeoutServer thread, which deadlocks it, as the
                                               // Mutex can never actually be unlocked again, but the condition
                                               // variable there wants to acquire the lock again.
            {
                log::Log(Severity::ERROR, "GetNew() - lock error");
                ret = StdReturnType::FATAL_ERROR; // Not covered: This is pretty much impossible to
                                                  // cover in its current nature as failing to
                                                  // unlock marks the mutex as broken, but it is
                                                  // being used on the TimeoutServer thread, which
                                                  // deadlocks it, as the Mutex can never actually
                                                  // be unlocked again, but the condition variable
                                                  // there wants to acquire the lock again.
            }
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on
        }

        return ret;
    }

    /// @brief Start the server.
    /// From here on, it can return new timeout objects and monitor timeouts.
    /// @param[in] Pollingtime.If not specified, no update.
    /// @param[in] An object pointer of the SesReporter class. If not specified, nullptr.
    /// @return OK on success, GENERAL_ERROR if already started or thread creation failed.
    StdReturnType Start(uint32_t pollingTime_ = 0U, exm::ses::ISesReporter* sesReporter_ = nullptr) override
    {
        // Do not overwrite when starting other than EM.
        if (pollingTime_ > 0U)
        {
            PollingTime = pollingTime_;
        }

        sesReporter = sesReporter_;

        if (isStarted) // Not covered: At least one monomorphisation is covering all branches.
        {
            log::Log(Severity::ERROR, "Start() - already started");
            return StdReturnType::GENERAL_ERROR;
        }
        const char* thread_name = "EM_TimerOutServer";
        if (thread.create(*this, thread_name) != StdReturnType::OK)
        {
            log::Log(Severity::ERROR, "Start() - not possible to create threads");
            return StdReturnType::GENERAL_ERROR;
        }
        else
        {
            isStarted = true;
        }

        return StdReturnType::OK;
    }

    /// @brief Stop threads if running.
    /// @return OK on success, error if not started or something fails.
    StdReturnType Join() override
    {
        StdReturnType ret = StdReturnType::OK;

        if (!isStarted)
        {
            log::Log(Severity::ERROR, "Join() - not started");
            ret = StdReturnType::GENERAL_ERROR;
        }
        else if (thread.join() != StdReturnType::OK) // Not covered: At least one monomorphisation
                                                     // is covering all branches.
        {
            ret = StdReturnType::GENERAL_ERROR;
        }
        else
        {
            isStarted = false;
        }

        return ret;
    }

    /// @brief Cancel operation.
    /// @return OK on success, error if not started or something fails.
    StdReturnType cancel() override
    {
        StdReturnType ret = StdReturnType::OK;

        if (!isStarted)
        {
            log::Log(Severity::ERROR, "cancel() - not started");
            ret = StdReturnType::GENERAL_ERROR;
        }
        else
        {
            cancelFlag.store(true);
            ret = InterruptServer();
        }

        return ret;
    }

private:
    Timeout timeoutArray[MAX_TIMEOUTS];             ///< Array of timeout objects.
    Thread thread;                                  ///< A thread to wait for timeouts.
    Expectations expectations;                      ///< Mechanism to allow communication with the timeout thread.
    std::atomic<uint32_t> next_free_timeout_object; ///< Hold the current object count.
    uint32_t PollingTime;                           ///< A constant at which the timout thread wakes up the latest.
    bool isStarted;                                 ///< Timeout Server is started
    std::atomic<bool> cancelFlag;                   ///< Timeout Server is required to cancel
    exm::ses::ISesReporter* sesReporter{nullptr};   ///< SesReporter class object pointer.

    /// @brief This method is executed in the timeout thread.
    void routine() override
    {
        while (!cancelFlag.load())
        {
            Time now;
            Time min_absolute_time(PollingTime);

            if (StdReturnType::OK != now.Now()) // Not covered: At least one monomorphisation is
                                                // covering all branches.
            {
                // TODO: Handle hard error.
                log::Log(Severity::ERROR, "Handle() - min_absolute_time.Now() failed");
                cancelFlag.store(true);
            }
            else
            {
// clang-format off
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ANNOTATION <UT can not cover true state as Accumulate cannot be forced to fail. Uncovered route is reviewed that it matches design>
                #    pragma CTC SKIP
                #endif

                if (min_absolute_time.Accumulate(now) != StdReturnType::OK)
                {
                    // TODO: Handle hard error.
                    log::Log(Severity::ERROR, "Handle() - min_absolute_time.Accumulate() failed");
                    cancelFlag.store(true);
                }

                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ENDSKIP
                #endif
                // clang-format on

                if (StdReturnType::OK != CheckAllTimeouts(now, min_absolute_time)) // Not covered: At least one monomorphisation is
                                                                                   // covering all branches.
                {
                    // TODO: Handle hard error.
                    log::Log(Severity::ERROR, "Handle() - while checking timeouts");
                    cancelFlag.store(true);
                }
                else
                {
                    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
                    WaitAndEval(min_absolute_time, cancelFlag);
                    // Determine whether EM is started by setting the object pointer.
                    if (sesReporter != nullptr)
                    {
                        sesReporter->notificateCheckpoint();
                    }
                }
            }
        }

        cancelFlag.store(false);
    }

    /// @brief Waits/blocks for a given time and evaluates the unblocking causes
    /// @param[in] time Time to wait
    /// @param[in/out] cancel Flag for cancelation
    void WaitAndEval(Time& time, std::atomic<bool>& cancel)
    {
        // A time in the past will unblock immediately.
        StdReturnType rv = expectations.StartWaiting(time, this);

        if (StdReturnType::OK == rv)
        {
            // We got interrupted.
            // All timeouts will be checked and re-evaluated when we re-enter the loop.
            if (StdReturnType::OK != expectations.IncrementExpectationsBy(1)) // Not covered: At least one monomorphisation is covering
                                                                              // all branches.
            {
                // TODO: Handle hard error.
                log::Log(Severity::ERROR, "Handle() - expectations.IncrementExpectationsBy(1) failed");
                cancel.store(true);
            }
        }
        else if (StdReturnType::TIMEOUT == rv) // Not covered: At least one
                                               // monomorphisation is covering all
                                               // branches.
        {
            // Nothing to do here.
            // All timeouts will be checked when we re-enter the loop.
        }
        else
        {
            // TODO: Handle hard error.
            log::Log(Severity::ERROR, "Handle() - expectations.StartWaiting() failed");
            cancel.store(true);
        }
    }

    /// @brief Iterate over all timeout element, and check if one needs to fire.
    /// In addition, find the new minimum absolute time on which to fire.
    /// @param[in]    now               The current time
    /// @param[inout] min_absolute_time The new minimum absolute time.
    /// @return OK on success, GENERAL_ERROR on failure.
    StdReturnType CheckAllTimeouts(const Time& now, Time& min_absolute_time)
    {
        StdReturnType ret = StdReturnType::OK;

        for (uint32_t i = 0U; i < next_free_timeout_object.load();
             i++) // Not covered: At least one monomorphisation is covering all branches.
        {
            ITimeoutController& ctrl = timeoutArray[i];

            // Check if this timeout needs to fire and return the next minimum time until target
            // time
            if (StdReturnType::OK != ctrl.Check(now, min_absolute_time)) // Not covered: At least one monomorphisation
                                                                         // is covering all branches.
            {
                ret = StdReturnType::GENERAL_ERROR;
            }
        }

        return ret;
    }

    /// @brief Implementation of ITImeoutServices interface method.
    /// @return OK on success, or FATAL_ERROR in such a case.
    StdReturnType InterruptServer() override
    {
        return expectations.SignalOneCall();
    }

    /// @brief Implementation of ITImeoutServices interface method.
    /// @return OK on success, or FATAL_ERROR in such a case.
    StdReturnType Lock() override
    {
        return expectations.Lock();
    }

    /// @brief Implementation of ITImeoutServices interface method.
    /// @return OK on success, or FATAL_ERROR in such a case.
    StdReturnType Unlock() override
    {
        return expectations.Unlock();
    }

    /// @brief Implementation of the ICondition method.
    /// See interface definition for details.
    /// @param[in] count Current expectation count.
    /// @return true if count<0, i.e. one or more interruption signals were sent.
    bool Fullfilled(int32_t count) override
    {
        return (count < 0);
    }
}; /* class TimeoutServer */
} /* namespace utils */
} /* namespace exm */
#endif
