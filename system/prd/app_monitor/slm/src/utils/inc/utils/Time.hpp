#ifndef TIME_HPP_INCLUDED
#define TIME_HPP_INCLUDED

#include <stdint.h>

#include <ctime> /*PRQA S 5186 ++ #RB_DEVIATION_PJ-W3_ascm_5186*/

namespace prd
{

namespace utils
{

class Time
{
public:
    Time();
    ~Time() = default;

    Time(const Time&) = delete;
    Time(Time&&) = delete;
    Time& operator=(Time&&) = delete;
    
    Time& operator=(const Time& other);

    explicit Time(const uint32_t ms_time);

    bool now();

    bool relative_sleep() const;
    bool accumulate(const uint64_t other_ms_time);
    bool accumulate(const Time& other);

    bool set(const uint64_t new_ms_time);

    bool greater_or_equal_than(const Time& other) const;

    void get_timespec(struct timespec& spec) const;

    uint64_t get_ms() const;

    static void min(Time& that, const Time& other);

    // This over 500000 years
    static constexpr uint64_t MSEC_MAX = UINT64_MAX / 1000U;
    static constexpr uint64_t USEC_MAX = MSEC_MAX * 1000U;

private:
    bool accumulate_us(const uint64_t other_us_time);
    uint64_t usec;
};
}
}
#endif
