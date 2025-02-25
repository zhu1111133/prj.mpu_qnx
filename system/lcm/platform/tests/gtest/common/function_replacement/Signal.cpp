#include "Signal.hpp"
#include "FunctionReplacement.hpp"
#include <csignal>

namespace stm
{
namespace testing
{

int g_killResult = -1;

extern "C"
{
    FunctionReplacement kill_data;

    int kill(pid_t __pid, int __signum)
    {
        if (auto fn = kill_data.GetFn<decltype(kill)>(
                "kill"))
        {
            return fn(__pid, __signum);
        }
        return g_killResult;
    }
}

void FailKillIn(int callCount)
{
    g_killResult = -1;
    kill_data.FailsIn(callCount);
}

void SuccessKillIn(int callCount)
{
    g_killResult = 0;
    kill_data.FailsIn(callCount);
}


} // namespace testing
} // namespace stm
