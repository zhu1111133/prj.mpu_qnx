#include "utils/Time.hpp"
#include "log/Log.hpp"
#include <cstring>
namespace prd
{
namespace utils
{

const uint64_t Time::USEC_MAX;
const uint64_t Time::MSEC_MAX;

Time::Time()
    : usec(0U)
{

}

Time::Time(const uint32_t ms_time)
    : usec(static_cast<uint64_t>(ms_time) * 1000ULL)
{
    // static_assert(std::numeric_limits<uint32_t>::max() <= MSEC_MAX, "MSEC_MAX doesn't fit into 32 bits!");
}

Time& Time::operator=(const Time& other)
{
    if(this != &other) {
        this->usec = other.usec;
    }
    return *this;
}

bool Time::now()
{
    struct timespec tp;

    if (clock_gettime(CLOCK_MONOTONIC, &tp) != 0) {
        PRD_Log(Severity::ERROR, "now() - clock_gettime() failed");
        return false;
    }

    usec = (static_cast<uint64_t>(tp.tv_nsec) / 1000U);
    usec += (static_cast<uint64_t>(tp.tv_sec) * 1000000U);

    return true;
}

bool Time::relative_sleep() const
{
    struct timespec tp;

    get_timespec(tp);

    if (0 != nanosleep(&tp, nullptr)) {
        PRD_Log(Severity::ERROR, "relative_sleep() - nanosleep() failed, errorno: [%d], error message: [%s]", errno, strerror(errno));
        return false;
    }

    return true;
}

bool Time::set(const uint64_t new_ms_time)
{
    if (new_ms_time > MSEC_MAX) {
        return false;
    }

    usec = new_ms_time * 1000U;

    return true;
}

bool Time::accumulate(const uint64_t other_ms_time)
{
    if (other_ms_time > MSEC_MAX) {
        return false;
    }

    const uint64_t new_us_time = other_ms_time * 1000U;

    return accumulate_us(new_us_time);
}

bool Time::accumulate_us(const uint64_t other_us_time)
{
    if (other_us_time > USEC_MAX) {
        return false;
    }

    // Overflow may happen here but can be catch using provided checks.
    const uint64_t new_us_time = (usec + other_us_time); /*PRQA S 2912 ++ #RB_DEVIATION_PJ-W3_qacpp_2912*/

    // check that no overflow happens during the accumulation

    if (new_us_time < usec) {
        return false;
    }

    // if (new_us_time < other_us_time) { //Not Covered: After performing check with usec we can't reach the current condition
    //     return false;
    // }

    if (new_us_time > USEC_MAX) {
        return false;
    }

    usec = new_us_time;

    return true;
}

bool Time::accumulate(const Time& other) { return accumulate_us(other.usec); }

bool Time::greater_or_equal_than(const Time& other) const { return (usec >= other.usec); }

void Time::get_timespec(struct timespec& spec) const
{
    const uint64_t tv_sec = usec / 1000000U;
    spec.tv_sec = static_cast<int64_t>(tv_sec); // Maximum expected output is within limit, so can ignore it.

    const uint64_t tv_nsec = usec % 1000000U * 1000U;
    spec.tv_nsec = static_cast<int64_t>(tv_nsec); // Maximum expeected output is within limit, so can ignore it.
}

uint64_t Time::get_ms() const { return usec / 1000U; }

void Time::min(Time& that, const Time& other)
{
    if (that.usec > other.usec) {
        that = other;
    }
}
}
}
