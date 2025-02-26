//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
#ifndef NM_TIMER_H_INCLUDED
#define NM_TIMER_H_INCLUDED

#include <LogManager.h>
#include <algorithm>
#include <ara/core/map.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <functional>
#include <memory>
#include <set>
#include <thread>

#include <queue>

#define TIMER_MAX_EPOCH static_cast<NmTimerDurationValue>(0xFFFFFFFFU) // maximum timer epoch
#define MAX_TIMER_ID 65535U                                            // maximum value for m_timer_id
#define SLEEP_DURATION 10 // duration of the delay used in checking time continuously(in milliseconds)

namespace nm
{
using NmTimerDurationValue = double;
using NmTimerDuration      = std::chrono::duration<NmTimerDurationValue>;

class CTimerInfoStruct
{
public:
    CTimerInfoStruct()
        : m_name(), m_isPeriodic(false), m_endTime(0.0), m_startTime(0.0), m_interval(0), m_callback(nullptr)
    {
    }

    CTimerInfoStruct(bool f_isPeriodic,
                     NmTimerDurationValue f_endTime,
                     NmTimerDurationValue f_startTime,
                     NmTimerDuration f_interval,
                     const std::function<void(void)>& f_callback)
        : m_name(),
          m_isPeriodic(f_isPeriodic),
          m_endTime(f_endTime),
          m_startTime(f_startTime),
          m_interval(f_interval),
          m_callback(f_callback)
    {
    }

    CTimerInfoStruct(const ara::core::String& f_name,
                     bool f_isPeriodic,
                     NmTimerDurationValue f_endTime,
                     NmTimerDurationValue f_startTime,
                     NmTimerDuration f_interval,
                     const std::function<void(void)>& f_callback)
        : m_name(f_name),
          m_isPeriodic(f_isPeriodic),
          m_endTime(f_endTime),
          m_startTime(f_startTime),
          m_interval(f_interval),
          m_callback(f_callback)
    {
    }
    /* RULECHECKER_comment(1, 6, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ara::core::String m_name;
    bool m_isPeriodic;
    NmTimerDurationValue m_endTime;
    NmTimerDurationValue m_startTime;
    NmTimerDuration m_interval;
    std::function<void(void)> m_callback;
};

class CNmTimer
{
public:
    static const uint16_t m_nmTimerInvalidId;

public:
    //=============================================================================================
    /// \brief Constructor
    //---------------------------------------------------------------------------------------------
    constexpr CNmTimer() = default;
    //=============================================================================================
    /// \brief Destructor
    //---------------------------------------------------------------------------------------------
    ~CNmTimer() = default;

    // rule of five
    CNmTimer(const CNmTimer&)            = delete;
    CNmTimer(CNmTimer&&)                 = delete;
    CNmTimer& operator=(const CNmTimer&) = delete;
    CNmTimer& operator=(CNmTimer&&)      = delete;

    //=============================================================================================
    /// \brief Starts the waiting threads.
    //---------------------------------------------------------------------------------------------
    void initialize();
    //=============================================================================================
    /// \brief Finishs the waiting threads.
    //---------------------------------------------------------------------------------------------
    void terminate();
    //=============================================================================================
    /// \brief Starts the timer.
    ///
    /// \param[in] f_id Unique identifier of the timer
    /// \return True if the timer is started, otherwise False
    //---------------------------------------------------------------------------------------------
    bool startTimer(uint16_t f_id);
    //=============================================================================================
    /// \brief Restarts the timer.
    ///
    /// \param[in] f_id Unique identifier of the timer
    /// \return True if the timer is restarted, otherwise False
    //---------------------------------------------------------------------------------------------
    bool restartTimer(uint16_t f_id);
    //=============================================================================================
    /// \brief Stops the timer.
    ///
    /// \param[in] f_id Unique identifier of the timer
    //---------------------------------------------------------------------------------------------
    void stopTimer(uint16_t f_id);
    //=============================================================================================
    /// \brief Registers the timer information and the callback function to be invoked once the timer expires.
    ///
    /// \param f_name Timer name to be used as additional identifier
    /// \param f_interval The interval/delay to be set in milliseconds unit
    /// \param f_callback Function to be invoked when timer expires
    /// \param f_isPeriodic True if periodic timer, otherwise False
    /// \return unique identifier of the timer
    //---------------------------------------------------------------------------------------------
    uint16_t registerTimer(const ara::core::String& f_name,
                           const NmTimerDuration f_interval,
                           const std::function<void(void)>& f_callback,
                           const bool f_isPeriodic = false);
    //=============================================================================================
    /// \brief check the timer id validation
    ///
    /// \param[in] f_id target timer Id
    /// \return True if the timer Id is registered, otherwise False
    //---------------------------------------------------------------------------------------------
    bool isValidId(uint16_t f_id);
    //=============================================================================================
    /// \brief check the timer running status
    ///
    /// \param[in] f_id Unique identifier of the timer
    /// \return True if the timer is running, otherwise False
    //---------------------------------------------------------------------------------------------
    bool isRunning(uint16_t f_id) const;

private:
    //=============================================================================================
    /// \brief Thread used to wait for the expiration of timers.
    //---------------------------------------------------------------------------------------------
    void waitThread();
    //=============================================================================================
    /// \brief Updates timer id to ensure its uniqueness.
    //---------------------------------------------------------------------------------------------
    void updateTimerId();
    uint16_t m_timerId{m_nmTimerInvalidId};
    std::atomic<bool> m_stopWait{false};
    std::shared_ptr<std::thread> m_waitThread{};
    std::condition_variable m_waitConditionVar{};
    ara::core::Map<uint16_t, CTimerInfoStruct> m_timerInfoMap{};
    ara::core::Map<NmTimerDurationValue, ara::core::Vector<uint16_t>> m_startIdMap{};
    std::set<uint16_t> m_runningIds{};
};

extern CNmTimer s_nmTimer;
} // namespace nm

#endif
