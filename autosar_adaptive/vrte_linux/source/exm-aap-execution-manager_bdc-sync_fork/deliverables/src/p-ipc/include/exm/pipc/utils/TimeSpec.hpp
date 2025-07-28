#ifndef EXM_PIPC_UTILS_TIME_SPEC_HPP
#define EXM_PIPC_UTILS_TIME_SPEC_HPP

#include <chrono>
#include <stdint.h>
#include <time.h>

namespace exmpipc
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
    inline explicit TimeSpec(bool initCurrentTime = true)
    {
        if (initCurrentTime)
        {
            setCurrentTime();
        }
    }

    /** @brief Set the timespec to the current time. */
    inline void setCurrentTime()
    {
        // improve return value handling.
        static_cast<void>(clock_gettime(CLOCK_REALTIME, &time_));
    }

    /** @brief Get the posix timespec struct. */
    inline const timespec& get() const
    {
        return time_;
    }

    /** @brief Increment the time by x seconds. */
    void incr(std::chrono::seconds seconds)
    {
        time_.tv_sec += seconds.count();
    }

    /** @brief Increment the time by x milliseconds. */
    void incr(std::chrono::milliseconds milliseconds)
    {
        size_t sec = milliseconds.count() / 1000;
        size_t msec = milliseconds.count() - (sec * 1000);

        time_.tv_sec += sec;
        time_.tv_nsec += msec * 1000000;

        // Check for wrap-around
        if (time_.tv_nsec > 999999999)
        {
            time_.tv_sec += 1;
            time_.tv_nsec -= 1000000000;
        }
    }

private:
    struct timespec time_;
};

} // namespace utils
} // namespace exmpipc

#endif // PIPC_UTILS_TIME_SPEC_HPP
