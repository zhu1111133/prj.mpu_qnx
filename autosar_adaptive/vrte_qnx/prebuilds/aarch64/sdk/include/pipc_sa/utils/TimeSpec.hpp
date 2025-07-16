//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_UTILS_TIMESPEC_HPP
#define PIPC_SA_UTILS_TIMESPEC_HPP

#include <chrono>
#include <cstdint>

namespace pipc_sa
{
namespace utils
{
/**
 * @brief Wrapper for a posix timespec.
 *
 * This class provides a user-friendly interface
 * for using timespec structs and setting some time with them.
 *
 * @todo
 * Properly support all std::chrono types.
 */
class TimeSpec
{
public:
    /** @brief Constructor with optional initialization to the currrent time. */
    inline TimeSpec(bool initCurrentTime = true)
    {
        if (initCurrentTime)
        {
            setCurrentTime();
        }
    }

    /** @brief Set the timespec to the current time. */
    inline void setCurrentTime()
    {
        static_cast<void>(clock_gettime(CLOCK_MONOTONIC, &time_));
    }

    /** @brief Get the posix timespec struct. */
    inline const timespec& get() const
    {
        return time_;
    }

    /** @brief Increment the time by x seconds. */
    void incr(std::chrono::seconds seconds)
    {
        if (seconds.count() <= 0)
        {
            return;
        }

        constexpr time_t sizeMax = std::numeric_limits<time_t>::max();
        if ((sizeMax - seconds.count()) < time_.tv_sec)
        {
            time_.tv_sec = sizeMax;
        }
        else
        {
            time_.tv_sec += seconds.count();
        }
    }

    /** @brief Increment the time by x milliseconds. */
    void incr(std::chrono::milliseconds milliseconds)
    {
        if (milliseconds.count() <= 0)
        {
            return;
        }

        int64_t sec      = milliseconds.count() / 1000;
        int64_t millisec = sec * 1000;
        int64_t msec     = 0;
        if (milliseconds.count() > millisec)
        {
            msec = milliseconds.count() - millisec;
        }

        constexpr int64_t sizeMax = std::numeric_limits<int64_t>::max();
        if ((sizeMax - sec) < time_.tv_sec)
        {
            time_.tv_sec = sizeMax;
        }
        else
        {
            time_.tv_sec += sec;
        }

        long nsec = msec * 1000000;
        if (time_.tv_nsec > 999999999)
        {
            time_.tv_nsec = 999999999;
        }
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] The maximum value of msec is 999, so it will never exceed the limit.
        time_.tv_nsec += nsec;

        // Check for wrap-around
        if (time_.tv_nsec > 999999999)
        {
            if (time_.tv_sec < sizeMax)
            {
                time_.tv_sec += 1;
                time_.tv_nsec -= 1000000000;
            }
            else
            {
                time_.tv_sec  = sizeMax;
                time_.tv_nsec = 999999999;
            }
        }
    }

private:
    /** @brief The timespec. */
    struct timespec time_
    {
    };
};

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_TIMESPEC_HPP
