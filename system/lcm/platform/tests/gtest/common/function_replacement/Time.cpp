#include "function_replacement/Time.hpp"
#include "FunctionReplacement.hpp"
#include <ctime>

namespace stm
{
namespace testing
{

extern "C"
{
    FunctionReplacement clock_gettime_data;
    int clock_gettime(clockid_t clock_id, struct timespec* tp)
    {
        if (auto fn = clock_gettime_data.GetFn<decltype(clock_gettime)>("clock_gettime"))
        {
            return fn(clock_id, tp);
        }
        return -1;
    }

    FunctionReplacement nanosleep_data;
    int nanosleep(const struct timespec* requested_time, struct timespec* remaining)
    {
        if (auto fn = nanosleep_data.GetFn<decltype(nanosleep)>("nanosleep"))
        {
            return fn(requested_time, remaining);
        }
        return -1;
    }
}

void FailGetTimeIn(int callCount) { clock_gettime_data.FailsIn(callCount); }
void FailNanosleepIn(int callCount) { nanosleep_data.FailsIn(callCount); }

} // namespace testing
} // namespace stm