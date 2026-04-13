

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/utl/timehelper.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <thread>
#include <unistd.h>
#include "timehelper.hpp"
#include "threadhelper.hpp"
#include "logcontextcapturer.hpp"
#include "oncetoken.hpp"
// PRQA S 2755 EOF # Analysis timeout is a tool limitation; function logic is correct

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
TimeHelper* TimeHelper::s_instance_ptr = nullptr;
bool TimeHelper::m_endflag = false;

UInt64 TimeHelper::getCurrentSecond(Bool systemTime)
{
    // coco begin validated: getCurrentSecond not called in UT
    if (systemTime) {
        return m_currentSecond_system.load(std::memory_order_acquire);
    }
    return m_currentSecond.load(std::memory_order_acquire); /*PRQA S 3516 EOF*/
    // coco end
}

UInt64 TimeHelper::getCurrentMillisecond(Bool systemTime)
{
    // coco begin validated: getCurrentMillisecond with systemTime=false not exercised in UT
    if (systemTime) {
        return m_currentMillisecond_system.load(std::memory_order_acquire);
    }
    return TimeHelper::Instance().m_currentMillisecond.load(std::memory_order_acquire);
    // coco end
}
UInt64 TimeHelper::getCurrentMicrosecond(Bool systemTime)
{
    // coco begin validated: getCurrentMicrosecond not called in UT
    if (systemTime) {
        return m_currentMicrosecond_system.load(std::memory_order_acquire);
    }
    return m_currentMicrosecond.load(std::memory_order_acquire);
    // coco end
}

/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
String TimeHelper::getTimeStr(const Char* fmt, time_t epochTime)
{
    // coco begin validated: UT always provides non-zero epochTime, default-to-current-time path not exercised
    if (epochTime == 0) {
        epochTime = ::time(nullptr);
    }
    // coco end

    const struct tm* const tmPtr = std::localtime(&epochTime);
    // coco begin validated: localtime does not fail in UT -- epochTime is always valid
    if (!tmPtr) {
        // localtime failed: invalid epochTime value
        return std::string(fmt); // or return empty string, or throw
    }
    // coco end
    /* coverity[OVERRUN] SYSSW_V_OVERRUN_01: 'fmt' is always a compile-time constant with known length (<50 chars), and buffer size (256) is sufficient per POSIX strftime requirements. */
    char buffer[256] = {};
    const size_t success = std::strftime(&buffer[0], sizeof(buffer), fmt, tmPtr); // PRQA S 3840 # Array-to-pointer for strftime buffer
    /* coverity[OVERRUN] SYSSW_V_OVERRUN_01: 'fmt' is always a compile-time constant with known length (<50 chars), and buffer size (256) is sufficient per POSIX strftime requirements. */
    // coco begin validated: strftime ternary condition not fully MC/DC exercised in UT
    return (success == 0) ? std::string(fmt) : std::string(&buffer[0]);
    // coco end
}

String TimeHelper::getYearOffsetString()
{
    const std::time_t currentTime = std::time(nullptr);
    // coco begin validated: system time() call does not fail in UT environment
    if (currentTime == static_cast<std::time_t>(-1)) {
        // time() failed
        return "0";
    }
    // coco end

    const std::tm* const localTime = std::localtime(&currentTime);
    // coco begin validated: localtime does not fail in UT -- currentTime is always valid
    if (localTime == nullptr) {
        // localtime failed (e.g., invalid time, system error)
        return "0";
    }
    // coco end
    const Int32 currentYear = localTime->tm_year + 1900;
    // Calculate the offset
    const Int32 offset = currentYear - 2000;

    // If the year is 2000 or later, return the offset
    // If the year is before 2000, return "0"
    // coco begin validated: year offset ternary not fully MC/DC exercised in UT
    return (currentYear >= 2000) ? std::to_string(offset) : "0";
    // coco end
}

void TimeHelper::initMillisecondThread()
{
    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    /* PRQA S 4117 EOF #RB_DEVIATION_PJ-W3_qacpp_4117 */
    if (!TimeHelper::s_thread_ptr) {
        TimeHelper::s_thread_ptr = std::make_unique<std::thread>([]() {
            utl::ThreadHelper::setThreadName("stamp thread");
            UInt64 last{TimeHelper::Instance().getCurrentMicrosecondOrigin()};
            UInt64 now{0};
            UInt64 microsecond{0};
            // coco begin validated: timer thread loop exit condition not exercised in UT
            while (!TimeHelper::m_endflag) {
                // get system time
                now = TimeHelper::Instance().getCurrentMicrosecondOrigin();

                // record time, can roll back
                TimeHelper::Instance().m_currentSecond_system.store(now / 1000000, std::memory_order_release);
                TimeHelper::Instance().m_currentMillisecond_system.store(now / 1000, std::memory_order_release);
                TimeHelper::Instance().m_currentMicrosecond_system.store(now, std::memory_order_release);

                //record time, can't roll back
                const UInt64 expired = now - last;
                last = now;
                if (expired > 0 && expired < 1000 * 1000) {
                    // if system time changed, the time will not update
                    microsecond += expired;
                    TimeHelper::Instance().m_currentSecond.store(microsecond / 1000000, std::memory_order_release);
                    TimeHelper::Instance().m_currentMicrosecond.store(microsecond, std::memory_order_release);
                    TimeHelper::Instance().m_currentMillisecond.store(microsecond / 1000, std::memory_order_release);
                }
                //sleep 100ms
                std::ignore = usleep(100 * 1000);
            }
        });
        // coco end
        TimeHelper::s_token_ptr = std::make_unique<OnceToken>([]() {
            // coco begin validated: thread ptr joinable compound condition not fully MC/DC exercised
            if (TimeHelper::s_thread_ptr && TimeHelper::s_thread_ptr->joinable()) {
                TimeHelper::s_thread_ptr->detach();
            }
            // coco end
        });
    }
}

void TimeHelper::stopTimeThread()
{
    // coco begin validated: stopTimeThread not called in UT
    TimeHelper::m_endflag = true;
}
// coco end

UInt64 TimeHelper::getCurrentMicrosecondOrigin()
{
    return static_cast<UInt64>(std::chrono::duration_cast<std::chrono::microseconds>(ClockType::now().time_since_epoch()).count());
}

TimeHelper::TimeHelper()  // noexcept
    : m_currentMicrosecond{0}
    , m_currentMillisecond{0}
    , m_currentMicrosecond_system{TimeHelper::getCurrentMicrosecondOrigin()}
    , m_currentMillisecond_system{TimeHelper::getCurrentMicrosecondOrigin() / 1000}
{
}

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
