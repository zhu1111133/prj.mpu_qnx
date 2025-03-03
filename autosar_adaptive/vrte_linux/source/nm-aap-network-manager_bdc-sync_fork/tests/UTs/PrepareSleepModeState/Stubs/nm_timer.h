#ifndef NM_TIMER_H_INCLUDED
#define NM_TIMER_H_INCLUDED

#include "ara/core/map.h"
#include "ara/core/string.h"

#include "gmock/gmock.h"
#include <chrono>
#include <functional>
#include <nm_timer.h>
#include <thread>

#define DEFAULT_INVOKER_COUNT 5     // default invoker count

namespace nm
{

using NmTimerDurationValue = double;
using NmTimerDuration      = std::chrono::duration<NmTimerDurationValue>;

struct CTimerInfoStruct
{
    CTimerInfoStruct() : m_isPeriodic(false), m_endTime(0.0), m_startTime(0.0), m_interval(0), m_callback(nullptr)
    {
    }

    CTimerInfoStruct(bool f_isPeriodic,
                     NmTimerDurationValue f_endTime,
                     NmTimerDurationValue f_startTime,
                     NmTimerDuration f_interval,
                     std::function<void(void)> f_callback)
        : m_isPeriodic(f_isPeriodic),
          m_endTime(f_endTime),
          m_startTime(f_startTime),
          m_interval(f_interval),
          m_callback(f_callback)
    {
    }

    CTimerInfoStruct(ara::core::String f_name,
                     bool f_isPeriodic,
                     NmTimerDurationValue f_endTime,
                     NmTimerDurationValue f_startTime,
                     NmTimerDuration f_interval,
                     std::function<void(void)> f_callback)
        : m_name(f_name),
          m_isPeriodic(f_isPeriodic),
          m_endTime(f_endTime),
          m_startTime(f_startTime),
          m_interval(f_interval),
          m_callback(f_callback)
    {
    }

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
    static const uint16_t m_nmTimerInvalidId = 0U;
public:
    CNmTimer(){};
    ~CNmTimer()
    {
        m_timerInfoMap.clear();
    };

    uint16_t m_timerId = 0;
    ara::core::Map<uint16_t, CTimerInfoStruct> m_timerInfoMap;

    MOCK_METHOD1(initialize, void(uint16_t));
    MOCK_METHOD0(terminate, void(void));
    MOCK_METHOD1(restartTimer, bool(const uint16_t));
    MOCK_METHOD1(stopTimer, void(const uint16_t));

    bool startTimer(const uint16_t f_id)
    {
        bool isStarted{false};
        auto itr = m_timerInfoMap.find(f_id);
        if (itr != m_timerInfoMap.end())
        {
            isStarted             = true;
            itr->second.m_endTime = static_cast<uint32_t>(
                                        std::chrono::duration_cast<std::chrono::seconds>(
                                            std::chrono::high_resolution_clock::now().time_since_epoch())
                                            .count())
                                    + itr->second.m_interval.count();
            std::this_thread::sleep_for(std::chrono::seconds(1));
            uint32_t current_time = static_cast<uint32_t>(
                std::chrono::duration_cast<std::chrono::seconds>(
                    std::chrono::high_resolution_clock::now().time_since_epoch())
                    .count());
            if (itr->second.m_endTime <= current_time)
            {
                itr->second.m_callback();
            }
        }
        return isStarted;
    }

    uint16_t registerTimer(const ara::core::String& f_name,
                           const NmTimerDuration& f_interval,
                           std::function<void(void)> f_callback,
                           const bool& f_isPeriodic = false)
    {
        if (f_interval.count() > 0)
        {
            m_timerId++;
            m_timerInfoMap[m_timerId] = CTimerInfoStruct(f_name, f_isPeriodic, 0, 0, f_interval, f_callback);
        }
        return m_timerId;
    }
    MOCK_METHOD1(isValidId, bool(uint16_t));
    MOCK_METHOD1(isRunning, bool(uint16_t));

    void initialize()
    {
        initialize(DEFAULT_INVOKER_COUNT);
    }
};

extern CNmTimer s_nmTimer;
} // namespace nm

#endif
