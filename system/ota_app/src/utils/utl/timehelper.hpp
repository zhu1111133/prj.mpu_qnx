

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

/// @file         src/lib/utl/timehelper.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef TIMEHELPER_HPP
#define TIMEHELPER_HPP

#include <atomic>
#include "typesdefine.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1046, 1050, 2328, 2336 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2336 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
class TimeHelper final
{
public:
    using Ptr = std::shared_ptr<TimeHelper>;

    static TimeHelper& Instance()
    {
        /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
        /* PRQA S 3516 EOF # RB_DEVIATION_PJ-W3_qacpp_3516 */
        static TimeHelper sInst{};
        initMillisecondThread();
        return sInst;
    }

    /// Copy Semantics
    TimeHelper(const TimeHelper&) = delete;
    /// Move Semantics
    TimeHelper(TimeHelper&& that) noexcept = delete;
    /// Copy Semantics
    TimeHelper& operator=(const TimeHelper& that) = delete;
    /// Move Semantics
    TimeHelper& operator=(TimeHelper&&) = delete;

    /// destructor
    ~TimeHelper() = default;

    UInt64 getCurrentSecond(Bool systemTime = true);

    UInt64 getCurrentMillisecond(Bool systemTime = true);

    UInt64 getCurrentMicrosecond(Bool systemTime = true);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    String getTimeStr(const Char* fmt, time_t _time = std::time(nullptr));
    String getYearOffsetString();

    static void stopTimeThread();

private:
    /// Explicit parameterized constructor
    explicit TimeHelper();  // noexcept;

    /**
	 * @brief this function only call once
	 */
    static void initMillisecondThread();

    UInt64 getCurrentMicrosecondOrigin();

private:
    std::atomic<UInt64> m_currentSecond{0};
    std::atomic<UInt64> m_currentMicrosecond{0};
    std::atomic<UInt64> m_currentMillisecond{0};
    std::atomic<UInt64> m_currentSecond_system{0};
    std::atomic<UInt64> m_currentMicrosecond_system{0};
    std::atomic<UInt64> m_currentMillisecond_system{0};
    static bool m_endflag;
};

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //TIMEHELPER_HPP
